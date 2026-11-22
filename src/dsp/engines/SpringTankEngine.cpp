#if defined(VIBREIT_USE_FAUST_REF)

#include "../FaustBridge.h"
#include <mutex>

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4189 4244 4305 4458)
#endif
#include "SpringTankDsp.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

namespace vibreit {
std::unique_ptr<IReverbEngine> createSpringTankEngine() {
    return std::make_unique<FaustEngineWrapper<SpringTankDsp>>();
}
} // namespace vibreit

#else

#include "SimdFdnCore.h"
#include "../../stoneridge_dsp.h"

#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#include <xmmintrin.h>
#include <emmintrin.h>
#define VIBREIT_SPRING_SSE2 1
#endif

namespace vibreit {
namespace {

class SimdSpringTankEngine final : public IReverbEngine {
public:
    void init(int sampleRate, int /*maxBlockSize*/) override {
        sr_ = static_cast<float>((std::max)(8000, sampleRate));

        static constexpr float kSpringMs[3] = {23.7f, 32.9f, 42.1f};
        static constexpr float kChirpFc[3]  = {1850.0f, 2580.0f, 3360.0f};
        for (int c = 0; c < 3; ++c) {
            springMs_[c] = kSpringMs[c];
            chirpBaseFc_[c] = kChirpFc[c];
            const int maxS = static_cast<int>(std::ceil(kSpringMs[c] * 0.001f * 2.05f * sr_)) + 64;
            const int maxF = static_cast<int>(std::ceil(kSpringMs[c] * 0.34f * 0.001f * 2.05f * sr_)) + 64;
            slowDelay_[c].init(maxS);
            fastDelay_[c].init(maxF);
        }

        const float maxSize = 2.05f;
        postApL_.init(static_cast<int>(std::ceil(0.0037f * maxSize * sr_)));
        postApR_.init(static_cast<int>(std::ceil(0.0043f * maxSize * sr_)));

        static constexpr float kRatios[3] = {1.00f, 1.07f, 0.93f};
        for (int c = 0; c < 3; ++c) {
            lfoRatio_[c] = kRatios[c];
            lfoOff_[c] = static_cast<float>(c) * 0.125f;
            lfoPhase_[c] = lfoOff_[c];
        }

        const float fcSub = std::clamp(165.0f, 20.0f, 0.47f * sr_);
        const float fcLmid = std::clamp(720.0f, 20.0f, 0.47f * sr_);
        pSub_ = std::exp(-2.0f * simd_fdn::kPi * fcSub / sr_);
        pLmid_ = std::exp(-2.0f * simd_fdn::kPi * fcLmid / sr_);

        smSize_.prepare(sr_);
        smDiff_.prepare(sr_);
        smModExcur_.prepare(sr_);
        smFreeze_.prepare(sr_);
        smOverdub_.prepare(sr_);

        // Faust fi.dcblocker uses fixed R = 0.995 (at 48k -> ~38 Hz HP)
        dcPole_ = std::exp(-2.0f * simd_fdn::kPi * 38.0f / sr_);
        lastAirHz_ = -1.0f;
        lastAirDamp_ = -1.0f;
        lastTens_ = -1.0f;
        lastDecay_ = -1.0f;
        lastSizeNom_ = -1.0f;
        lastSubR_ = lastLmidR_ = lastHmidR_ = -1.0f;
        hasParams_ = false;
        setParams(EngineParams{});
        clear();
    }

    void clear() override {
        for (int c = 0; c < 3; ++c) {
            slowDelay_[c].clear();
            fastDelay_[c].clear();
            lfoPhase_[c] = lfoOff_[c];
            bSub_[c] = bLmid_[c] = bHmid_[c] = 0.0f;
            lpChirp_[c] = hp1Fast_[c] = hp2Fast_[c] = 0.0f;
        }
        for (int k = 0; k < 64; ++k) {
            for (int c = 0; c < 4; ++c) apState_[k][c] = 0.0f;
        }
        postApL_.clear();
        postApR_.clear();
        dcXm1L_ = dcYm1L_ = dcXm1R_ = dcYm1R_ = 0.0f;
    }

    void setParams(const EngineParams& params) override {
        if (hasParams_ && simd_fdn::paramsNearlyEqual(params, params_)) {
            return;
        }
        hasParams_ = true;
        params_ = params;

        const float sizeNorm = std::clamp(params.size * 0.01f, 0.25f, 2.0f);
        const float diffNorm = std::clamp(params.diffusion * 0.01f, 0.0f, 1.0f);
        const float tensNorm = std::clamp(params.character * 0.01f, 0.0f, 1.0f);
        const float modExcur = std::clamp(params.modDepth * 0.01f, 0.0f, 1.0f) * (0.00025f * sr_);
        const float frz = std::clamp(params.freeze, 0.0f, 1.0f);
        const float ovd = std::clamp(params.overdub, 0.0f, 1.0f);

        smSize_.setTarget(sizeNorm);
        smDiff_.setTarget(diffNorm);
        smModExcur_.setTarget(modExcur);
        smFreeze_.setTarget(frz);
        smOverdub_.setTarget(ovd);

        for (int c = 0; c < 3; ++c) {
            lfoInc_[c] = std::clamp(params.modRate * lfoRatio_[c] / sr_, 0.0f, 0.25f);
        }

        if (std::fabs(tensNorm - lastTens_) > 1e-4f) {
            lastTens_ = tensNorm;
            drive_ = 1.0f + 1.45f * tensNorm;
            invDrive_ = 1.0f / (std::max)(0.001f, drive_);
            for (int c = 0; c < 3; ++c) {
                apPole_[c] = std::clamp((0.48f + 0.28f * tensNorm) - 0.03f * static_cast<float>(c), 0.35f, 0.80f);
                const float fc = std::clamp(chirpBaseFc_[c] * (0.70f + 0.72f * tensNorm), 600.0f, 0.42f * sr_);
                const float fastFc = (std::min)(0.47f * sr_, fc * 2.2f);
                pChirp_[c] = std::exp(-2.0f * simd_fdn::kPi * fc / sr_);
                pFast_[c] = std::exp(-2.0f * simd_fdn::kPi * fastFc / sr_);
            }
            apPole_[3] = 0.0f;
        }

        if (std::fabs(params.dampAir - lastAirHz_) > 0.5f) {
            lastAirHz_ = params.dampAir;
            const float airFc = std::clamp(params.dampAir * 1.25f, 900.0f, 0.48f * sr_);
            pAir_ = std::exp(-2.0f * simd_fdn::kPi * airFc / sr_);
        }

        if (std::fabs(sizeNorm - lastSizeNom_) > 1e-5f ||
            std::fabs(params.decay - lastDecay_) > 1e-5f ||
            std::fabs(params.dampSub - lastSubR_) > 1e-5f ||
            std::fabs(params.dampLmid - lastLmidR_) > 1e-5f ||
            std::fabs(params.dampHmid - lastHmidR_) > 1e-5f ||
            std::fabs(params.dampAir - lastAirDamp_) > 0.5f) {
            lastSizeNom_ = sizeNorm;
            lastDecay_ = params.decay;
            lastSubR_ = params.dampSub;
            lastLmidR_ = params.dampLmid;
            lastHmidR_ = params.dampHmid;
            lastAirDamp_ = params.dampAir;

            const float denomSub = (std::max)(0.04f, params.decay * params.dampSub);
            const float denomLmid = (std::max)(0.04f, params.decay * params.dampLmid);
            const float denomHmid = (std::max)(0.04f, params.decay * params.dampHmid);
            const float airDepth = std::clamp((18000.0f - params.dampAir) / 16800.0f, 0.0f, 1.0f);
            const float airExp = 1.0f + 2.5f * airDepth;

            for (int c = 0; c < 3; ++c) {
                const float dSec = springMs_[c] * 0.001f * sizeNorm;
                gSub_[c] = std::clamp(std::exp(-simd_fdn::kLn1000 * dSec / denomSub), 0.0f, 0.9997f);
                gLmid_[c] = std::clamp(std::exp(-simd_fdn::kLn1000 * dSec / denomLmid), 0.0f, 0.9997f);
                gHmid_[c] = std::clamp(std::exp(-simd_fdn::kLn1000 * dSec / denomHmid), 0.0f, 0.9997f);
                gAir_[c] = std::clamp(std::exp(-simd_fdn::kLn1000 * dSec * airExp / denomHmid), 0.0f, 0.9997f);
            }
        }
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) override {
        if (numSamples <= 0) return;
        sonore::ScopedNoDenormals noDenormals;

        static constexpr int kMaxChunk = 32;
        static constexpr float kGL3[3] = {0.68f, 0.36f, 0.16f};
        static constexpr float kGR3[3] = {0.16f, 0.36f, 0.68f};

        const float minFastEst = (23.7f * 0.001f * 0.34f * (std::min)(smSize_.cur, smSize_.target) * sr_) - 5.0f;
        const int maxSafeChunk = std::clamp(static_cast<int>(minFastEst), 1, kMaxChunk);
        const float msToSamps = 0.001f * sr_;
        const float fastGainBase = 0.52f + 0.20f * lastTens_;

        int done = 0;
        while (done < numSamples) {
            const int n = (std::min)(numSamples - done, maxSafeChunk);

            alignas(16) float slowInChunk[kMaxChunk][4];
            alignas(16) float highFastChunk[kMaxChunk][4];
            float rawOutL[kMaxChunk], rawOutR[kMaxChunk];

            const float sz = smSize_.advance(n);
            const float df = smDiff_.advance(n);
            const float md = smModExcur_.advance(n);
            const float fr = smFreeze_.advance(n);
            const float ov = smOverdub_.advance(n);
            const float inGate = std::clamp((1.0f - fr) + fr * ov * 0.35f, 0.0f, 1.0f);
            const float loopFreeze = fr * (1.0f - 0.025f * ov);
            const float fastGain = fastGainBase * (1.0f - fr);
            const float postDiff = 0.25f + 0.42f * df;

            // Compute LFO delay once per chunk for 3 coils
            float dS[3], dF[3];
            for (int c = 0; c < 3; ++c) {
                float ph = lfoPhase_[c] + lfoInc_[c] * static_cast<float>(n);
                if (ph >= 1.0f) ph -= 1.0f;
                lfoPhase_[c] = ph;
                const float t = 1.0f - 4.0f * std::fabs(ph - 0.5f);
                const float lfo = t * (1.5f - 0.5f * t * t);
                dS[c] = springMs_[c] * msToSamps * sz + md * lfo;
                dF[c] = dS[c] * 0.34f;
            }

            auto safeMirroredPtr = [](const simd_fdn::FracDelayLine& dl, float d) -> const float* {
                const float dc = std::clamp(d, 1.0f, static_cast<float>(dl.mask - 4));
                int r = (dl.wp + dl.len - static_cast<int>(dc)) & dl.mask;
                if (r == 0) r = dl.len;
                return dl.buf.data() + r;
            };
            const float* sP0 = safeMirroredPtr(slowDelay_[0], dS[0]);
            const float* sP1 = safeMirroredPtr(slowDelay_[1], dS[1]);
            const float* sP2 = safeMirroredPtr(slowDelay_[2], dS[2]);
            const float* fP0 = safeMirroredPtr(fastDelay_[0], dF[0]);
            const float* fP1 = safeMirroredPtr(fastDelay_[1], dF[1]);
            const float* fP2 = safeMirroredPtr(fastDelay_[2], dF[2]);

            const float frS0 = dS[0] - static_cast<float>(static_cast<int>(dS[0]));
            const float frS1 = dS[1] - static_cast<float>(static_cast<int>(dS[1]));
            const float frS2 = dS[2] - static_cast<float>(static_cast<int>(dS[2]));
            const float frF0 = dF[0] - static_cast<float>(static_cast<int>(dF[0]));
            const float frF1 = dF[1] - static_cast<float>(static_cast<int>(dF[1]));
            const float frF2 = dF[2] - static_cast<float>(static_cast<int>(dF[2]));

#if defined(VIBREIT_SPRING_SSE2)
            __m128 vBSub = _mm_loadu_ps(bSub_);
            __m128 vBLmid = _mm_loadu_ps(bLmid_);
            __m128 vBHmid = _mm_loadu_ps(bHmid_);
            const __m128 vpSub = _mm_set1_ps(pSub_);
            const __m128 vpLmid = _mm_set1_ps(pLmid_);
            const __m128 vpAir = _mm_set1_ps(pAir_);
            const __m128 vgSub = _mm_loadu_ps(gSub_);
            const __m128 vgLmid = _mm_loadu_ps(gLmid_);
            const __m128 vgHmid = _mm_loadu_ps(gHmid_);
            const __m128 vgAir = _mm_loadu_ps(gAir_);
            const __m128 vLoopFrz = _mm_set1_ps(loopFreeze);
            const __m128 vFr = _mm_set1_ps(fr);
            const __m128 vpChirp = _mm_loadu_ps(pChirp_);
            const __m128 vpFast = _mm_loadu_ps(pFast_);
            __m128 vLpChirp = _mm_loadu_ps(lpChirp_);
            __m128 vHp1Fast = _mm_loadu_ps(hp1Fast_);
            __m128 vHp2Fast = _mm_loadu_ps(hp2Fast_);
            const __m128 vGL3 = _mm_set_ps(0.0f, kGL3[2], kGL3[1], kGL3[0]);
            const __m128 vGR3 = _mm_set_ps(0.0f, kGR3[2], kGR3[1], kGR3[0]);
            const __m128 vFastG = _mm_set1_ps(fastGain);
            const __m128 vFrS = _mm_set_ps(0.0f, frS2, frS1, frS0);
            const __m128 vFrF = _mm_set_ps(0.0f, frF2, frF1, frF0);

            for (int i = 0; i < n; ++i) {
                const float xL = inL[done + i];
                const float xR = inR[done + i];
                const float rawL = (xL + 0.05f * xL * xL) * inGate;
                const float rawR = (xR + 0.05f * xR * xR) * inGate;
                const float satL = stoneridge::fastTanh(rawL * drive_) * invDrive_;
                const float satR = stoneridge::fastTanh(rawR * drive_) * invDrive_;
                const float drvL = satL - dcXm1L_ + dcPole_ * dcYm1L_;
                dcXm1L_ = satL; dcYm1L_ = drvL;
                const float drvR = satR - dcXm1R_ + dcPole_ * dcYm1R_;
                dcXm1R_ = satR; dcYm1R_ = drvR;

                const __m128 s0 = _mm_set_ps(0.0f, sP2[i], sP1[i], sP0[i]);
                const __m128 s1 = _mm_set_ps(0.0f, *(sP2 + i - 1), *(sP1 + i - 1), *(sP0 + i - 1));
                const __m128 f0 = _mm_set_ps(0.0f, fP2[i], fP1[i], fP0[i]);
                const __m128 f1 = _mm_set_ps(0.0f, *(fP2 + i - 1), *(fP1 + i - 1), *(fP0 + i - 1));
                const __m128 cSlow = _mm_add_ps(s0, _mm_mul_ps(vFrS, _mm_sub_ps(s1, s0)));
                const __m128 cFast = _mm_add_ps(f0, _mm_mul_ps(vFrF, _mm_sub_ps(f1, f0)));
                const __m128 coilOut = _mm_add_ps(cSlow, _mm_mul_ps(cFast, vFastG));

                vBSub = _mm_add_ps(coilOut, _mm_mul_ps(vpSub, _mm_sub_ps(vBSub, coilOut)));
                const __m128 r1 = _mm_sub_ps(coilOut, vBSub);
                vBLmid = _mm_add_ps(r1, _mm_mul_ps(vpLmid, _mm_sub_ps(vBLmid, r1)));
                const __m128 r2 = _mm_sub_ps(r1, vBLmid);
                vBHmid = _mm_add_ps(r2, _mm_mul_ps(vpAir, _mm_sub_ps(vBHmid, r2)));
                const __m128 dmp = _mm_add_ps(
                    _mm_add_ps(_mm_mul_ps(vBSub, vgSub), _mm_mul_ps(vBLmid, vgLmid)),
                    _mm_add_ps(_mm_mul_ps(vBHmid, vgHmid), _mm_mul_ps(_mm_sub_ps(r2, vBHmid), vgAir)));
                const __m128 damped = _mm_add_ps(dmp, _mm_mul_ps(vLoopFrz, _mm_sub_ps(coilOut, dmp)));

                alignas(16) float da[4];
                _mm_store_ps(da, damped);
                const float hSum = (da[0] + da[1] + da[2]) * 0.6666666666666666f;
                const __m128 fb = _mm_sub_ps(damped, _mm_set_ps(da[3], hSum, hSum, hSum));
                const float fb0 = da[0] - hSum, fb1 = da[1] - hSum, fb2 = da[2] - hSum;

                rawOutL[i] = 0.85f * (0.56f * fb0 + 0.34f * fb1 - 0.22f * fb2);
                rawOutR[i] = 0.85f * (-0.22f * fb0 + 0.34f * fb1 + 0.56f * fb2);

                const __m128 bus = _mm_add_ps(fb, _mm_add_ps(_mm_mul_ps(vGL3, _mm_set1_ps(drvL)),
                                                              _mm_mul_ps(vGR3, _mm_set1_ps(drvR))));
                vLpChirp = _mm_add_ps(bus, _mm_mul_ps(vpChirp, _mm_sub_ps(vLpChirp, bus)));
                _mm_store_ps(slowInChunk[i], _mm_add_ps(vLpChirp, _mm_mul_ps(vFr, _mm_sub_ps(bus, vLpChirp))));

                vHp1Fast = _mm_add_ps(bus, _mm_mul_ps(vpFast, _mm_sub_ps(vHp1Fast, bus)));
                const __m128 h1 = _mm_sub_ps(bus, vHp1Fast);
                vHp2Fast = _mm_add_ps(h1, _mm_mul_ps(vpFast, _mm_sub_ps(vHp2Fast, h1)));
                _mm_store_ps(highFastChunk[i], _mm_sub_ps(h1, vHp2Fast));
            }
            _mm_storeu_ps(bSub_, vBSub);
            _mm_storeu_ps(bLmid_, vBLmid);
            _mm_storeu_ps(bHmid_, vBHmid);
            _mm_storeu_ps(lpChirp_, vLpChirp);
            _mm_storeu_ps(hp1Fast_, vHp1Fast);
            _mm_storeu_ps(hp2Fast_, vHp2Fast);
#else
            float coilSlow[3][kMaxChunk], coilFast[3][kMaxChunk];
            for (int c = 0; c < 3; ++c) {
                slowDelay_[c].readBlockOffset(n, dS[c], coilSlow[c]);
                fastDelay_[c].readBlockOffset(n, dF[c], coilFast[c]);
            }

            for (int i = 0; i < n; ++i) {
                const float xL = inL[done + i];
                const float xR = inR[done + i];
                const float rawL = (xL + 0.05f * xL * xL) * inGate;
                const float rawR = (xR + 0.05f * xR * xR) * inGate;
                const float satL = stoneridge::fastTanh(rawL * drive_) * invDrive_;
                const float satR = stoneridge::fastTanh(rawR * drive_) * invDrive_;
                const float drvL = satL - dcXm1L_ + dcPole_ * dcYm1L_;
                dcXm1L_ = satL; dcYm1L_ = drvL;
                const float drvR = satR - dcXm1R_ + dcPole_ * dcYm1R_;
                dcXm1R_ = satR; dcYm1R_ = drvR;

                float damp[3];
                for (int c = 0; c < 3; ++c) {
                    const float coilOut = coilSlow[c][i] + coilFast[c][i] * fastGain;
                    bSub_[c] = coilOut + pSub_ * (bSub_[c] - coilOut);
                    const float r1 = coilOut - bSub_[c];
                    bLmid_[c] = r1 + pLmid_ * (bLmid_[c] - r1);
                    const float r2 = r1 - bLmid_[c];
                    bHmid_[c] = r2 + pAir_ * (bHmid_[c] - r2);
                    const float dmp = bSub_[c] * gSub_[c] + bLmid_[c] * gLmid_[c] + bHmid_[c] * gHmid_[c] + (r2 - bHmid_[c]) * gAir_[c];
                    damp[c] = dmp + loopFreeze * (coilOut - dmp);
                }

                const float hSum = (damp[0] + damp[1] + damp[2]) * 0.6666666666666666f;
                const float fb0 = damp[0] - hSum;
                const float fb1 = damp[1] - hSum;
                const float fb2 = damp[2] - hSum;

                rawOutL[i] = 0.85f * (0.56f * fb0 + 0.34f * fb1 - 0.22f * fb2);
                rawOutR[i] = 0.85f * (-0.22f * fb0 + 0.34f * fb1 + 0.56f * fb2);

                const float bus[3] = {
                    drvL * kGL3[0] + drvR * kGR3[0] + fb0,
                    drvL * kGL3[1] + drvR * kGR3[1] + fb1,
                    drvL * kGL3[2] + drvR * kGR3[2] + fb2
                };

                for (int c = 0; c < 3; ++c) {
                    const float x = bus[c];
                    lpChirp_[c] = x + pChirp_[c] * (lpChirp_[c] - x);
                    slowInChunk[i][c] = lpChirp_[c] + fr * (x - lpChirp_[c]);

                    hp1Fast_[c] = x + pFast_[c] * (hp1Fast_[c] - x);
                    const float h1 = x - hp1Fast_[c];
                    hp2Fast_[c] = h1 + pFast_[c] * (hp2Fast_[c] - h1);
                    highFastChunk[i][c] = h1 - hp2Fast_[c];
                }
                slowInChunk[i][3] = 0.0f;
                highFastChunk[i][3] = 0.0f;
            }
#endif

            postApL_.processBlock(n, rawOutL, outL + done, 3.7f * sz * msToSamps, postDiff);
            postApR_.processBlock(n, rawOutR, outR + done, 4.3f * sz * msToSamps, postDiff);

            // Pipeline 64 helical chirp allpasses in 8-stage XMM register batches (8x less L1 traffic!)
#if defined(VIBREIT_SPRING_SSE2)
            const __m128 vA = _mm_loadu_ps(apPole_);
            for (int k = 0; k < 64; k += 8) {
                __m128 s0 = _mm_load_ps(apState_[k + 0]);
                __m128 s1 = _mm_load_ps(apState_[k + 1]);
                __m128 s2 = _mm_load_ps(apState_[k + 2]);
                __m128 s3 = _mm_load_ps(apState_[k + 3]);
                __m128 s4 = _mm_load_ps(apState_[k + 4]);
                __m128 s5 = _mm_load_ps(apState_[k + 5]);
                __m128 s6 = _mm_load_ps(apState_[k + 6]);
                __m128 s7 = _mm_load_ps(apState_[k + 7]);
                for (int i = 0; i < n; ++i) {
                    __m128 x = _mm_load_ps(slowInChunk[i]);
                    { const __m128 y = _mm_sub_ps(s0, _mm_mul_ps(vA, x)); s0 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    { const __m128 y = _mm_sub_ps(s1, _mm_mul_ps(vA, x)); s1 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    { const __m128 y = _mm_sub_ps(s2, _mm_mul_ps(vA, x)); s2 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    { const __m128 y = _mm_sub_ps(s3, _mm_mul_ps(vA, x)); s3 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    { const __m128 y = _mm_sub_ps(s4, _mm_mul_ps(vA, x)); s4 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    { const __m128 y = _mm_sub_ps(s5, _mm_mul_ps(vA, x)); s5 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    { const __m128 y = _mm_sub_ps(s6, _mm_mul_ps(vA, x)); s6 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    { const __m128 y = _mm_sub_ps(s7, _mm_mul_ps(vA, x)); s7 = _mm_add_ps(x, _mm_mul_ps(vA, y)); x = y; }
                    _mm_store_ps(slowInChunk[i], x);
                }
                _mm_store_ps(apState_[k + 0], s0);
                _mm_store_ps(apState_[k + 1], s1);
                _mm_store_ps(apState_[k + 2], s2);
                _mm_store_ps(apState_[k + 3], s3);
                _mm_store_ps(apState_[k + 4], s4);
                _mm_store_ps(apState_[k + 5], s5);
                _mm_store_ps(apState_[k + 6], s6);
                _mm_store_ps(apState_[k + 7], s7);
            }
#else
            for (int k = 0; k < 64; ++k) {
                for (int c = 0; c < 3; ++c) {
                    float s = apState_[k][c];
                    const float a = apPole_[c];
                    for (int i = 0; i < n; ++i) {
                        const float x = slowInChunk[i][c];
                        const float y = s - a * x;
                        s = x + a * y;
                        slowInChunk[i][c] = y;
                    }
                    apState_[k][c] = s;
                }
            }
#endif

            for (int i = 0; i < n; ++i) {
                for (int c = 0; c < 3; ++c) {
                    slowDelay_[c].write(slowInChunk[i][c]);
                    fastDelay_[c].write(highFastChunk[i][c]);
                }
            }

            done += n;
        }
    }

private:
    float sr_ = 48000.0f;
    EngineParams params_{};
    bool hasParams_ = false;
    float springMs_[3]{}, chirpBaseFc_[3]{};
    simd_fdn::FracDelayLine slowDelay_[3], fastDelay_[3];
    simd_fdn::ModAllpass postApL_, postApR_;

    float lfoRatio_[3]{}, lfoOff_[3]{}, lfoPhase_[3]{}, lfoInc_[3]{};
    float pSub_ = 0.0f, pLmid_ = 0.0f, pAir_ = 0.0f;
    alignas(16) float bSub_[4]{}, bLmid_[4]{}, bHmid_[4]{};
    alignas(16) float gSub_[4]{}, gLmid_[4]{}, gHmid_[4]{}, gAir_[4]{};
    alignas(16) float apPole_[4]{};
    alignas(16) float pChirp_[4]{}, pFast_[4]{};
    alignas(16) float lpChirp_[4]{}, hp1Fast_[4]{}, hp2Fast_[4]{};
    alignas(16) float apState_[64][4]{};
    float drive_ = 1.65f, invDrive_ = 1.0f / 1.65f;
    float dcPole_ = 0.995f, dcXm1L_ = 0.0f, dcYm1L_ = 0.0f, dcXm1R_ = 0.0f, dcYm1R_ = 0.0f;

    simd_fdn::SmoothParam smSize_, smDiff_, smModExcur_, smFreeze_, smOverdub_;
    float lastAirHz_ = -1.0f, lastAirDamp_ = -1.0f, lastTens_ = -1.0f;
    float lastDecay_ = -1.0f, lastSizeNom_ = -1.0f;
    float lastSubR_ = -1.0f, lastLmidR_ = -1.0f, lastHmidR_ = -1.0f;
};

} // namespace

std::unique_ptr<IReverbEngine> createSpringTankEngine() {
    return std::make_unique<SimdSpringTankEngine>();
}

} // namespace vibreit

#endif
