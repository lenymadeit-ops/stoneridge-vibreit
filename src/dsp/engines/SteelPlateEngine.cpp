#include "../FaustBridge.h"
#include "../KirchhoffSteelModal.h"
#include "SimdFdnCore.h"
#include <algorithm>
#include <cmath>
#include <mutex>
#include <vector>

#if defined(VIBREIT_USE_FAUST_REF)
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4189 4244 4305 4458)
#endif
#include "SteelPlateDsp.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#endif
#endif

namespace vibreit {

namespace {

struct BiquadState {
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float z1 = 0.0f, z2 = 0.0f;

    void reset() { z1 = 0.0f; z2 = 0.0f; }

    inline float tick(float x) noexcept {
        const float y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }

    void setButterworthLp(float fc, float fs) {
        const float w0 = 2.0f * 3.14159265358979323846f * std::clamp(fc, 40.0f, 0.44f * fs) / fs;
        const float c = std::cos(w0);
        const float s = std::sin(w0);
        const float alpha = s * 0.7071067811865475f;
        const float invA0 = 1.0f / (1.0f + alpha);
        b0 = (1.0f - c) * 0.5f * invA0;
        b1 = (1.0f - c) * invA0;
        b2 = b0;
        a1 = (-2.0f * c) * invA0;
        a2 = (1.0f - alpha) * invA0;
    }

    void setButterworthHp(float fc, float fs) {
        const float w0 = 2.0f * 3.14159265358979323846f * std::clamp(fc, 40.0f, 0.44f * fs) / fs;
        const float c = std::cos(w0);
        const float s = std::sin(w0);
        const float alpha = s * 0.7071067811865475f;
        const float invA0 = 1.0f / (1.0f + alpha);
        b0 = (1.0f + c) * 0.5f * invA0;
        b1 = -(1.0f + c) * invA0;
        b2 = b0;
        a1 = (-2.0f * c) * invA0;
        a2 = (1.0f - alpha) * invA0;
    }
};

#if !defined(VIBREIT_USE_FAUST_REF)
class SimdSteelPlateHfTank {
public:
    void init(int sampleRate, int maxBlockSize) {
        sr_ = static_cast<float>((std::max)(8000, sampleRate));
        maxBlockSize_ = (std::max)(16, maxBlockSize);

        static constexpr float kFlexL[16] = {
            142.0f, 185.0f, 240.0f, 310.0f, 405.0f, 525.0f, 680.0f, 880.0f,
            1140.0f, 1480.0f, 1920.0f, 2490.0f, 3230.0f, 4190.0f, 5020.0f, 5760.0f
        };
        static constexpr float kFlexR[16] = {
            155.0f, 202.0f, 262.0f, 338.0f, 440.0f, 570.0f, 740.0f, 955.0f,
            1235.0f, 1600.0f, 2080.0f, 2690.0f, 3490.0f, 4510.0f, 5240.0f, 5940.0f
        };
        for (int k = 0; k < 16; ++k) {
            const float wL = 2.0f * simd_fdn::kPi * std::clamp(kFlexL[k], 40.0f, 0.44f * sr_) / sr_;
            const float wR = 2.0f * simd_fdn::kPi * std::clamp(kFlexR[k], 40.0f, 0.44f * sr_) / sr_;
            cosWL_[k] = std::cos(wL);
            cosWR_[k] = std::cos(wR);
        }

        const float maxSize = 2.05f;
        preApL_[0].init(static_cast<int>(std::ceil(0.00183f * maxSize * sr_)));
        preApL_[1].init(static_cast<int>(std::ceil(0.00411f * maxSize * sr_)));
        preApR_[0].init(static_cast<int>(std::ceil(0.00219f * maxSize * sr_)));
        preApR_[1].init(static_cast<int>(std::ceil(0.00463f * maxSize * sr_)));

        static constexpr float kInnerApMs8[8] = {4.7f, 5.9f, 7.1f, 8.3f, 9.7f, 11.3f, 12.7f, 14.3f};
        for (int k = 0; k < 8; ++k) {
            innerApMs_[k] = kInnerApMs8[k];
            innerAp_[k].init(static_cast<int>(std::ceil(kInnerApMs8[k] * 0.001f * maxSize * sr_)));
        }

        static constexpr float kPlateMs8[8] = {19.3f, 22.7f, 26.3f, 29.9f, 34.7f, 38.9f, 43.1f, 47.9f};
        static constexpr int kPrimes8[8] = {13, 23, 37, 53, 71, 97, 127, 163};
        static constexpr float kWA8[4] = {0.73f, 1.18f, 0.89f, 1.31f};
        static constexpr float kWB8[4] = {1.24f, 0.68f, 1.11f, 0.81f};
        fdn_.init(sampleRate, kPlateMs8, kPrimes8, kWA8, kWB8);

        dispL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        dispR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);

        smSize_.prepare(sr_);
        smDiff_.prepare(sr_);
        smModExcur_.prepare(sr_);
        smFreeze_.prepare(sr_);
        smOverdub_.prepare(sr_);

        lastDiffFlex_ = -1.0f;
        hasParams_ = false;
        setParams(EngineParams{});
        clear();
    }

    void clear() {
        for (int k = 0; k < 16; ++k) {
            flexZ1L_[k] = flexZ2L_[k] = 0.0f;
            flexZ1R_[k] = flexZ2R_[k] = 0.0f;
        }
        preApL_[0].clear(); preApL_[1].clear();
        preApR_[0].clear(); preApR_[1].clear();
        for (int k = 0; k < 8; ++k) innerAp_[k].clear();
        fdn_.clear();
    }

    void setParams(const EngineParams& params) {
        if (hasParams_ && simd_fdn::paramsNearlyEqual(params, params_)) {
            return;
        }
        hasParams_ = true;
        params_ = params;

        const float sizeNorm = std::clamp(params.size * 0.01f, 0.25f, 2.0f);
        const float diffNorm = std::clamp(params.diffusion * 0.01f, 0.0f, 1.0f);
        const float damperNorm = std::clamp(params.character * 0.01f, 0.0f, 1.0f);
        const float modExcurSamps = std::clamp(params.modDepth * 0.01f, 0.0f, 1.0f) * (0.00055f * sr_);
        const float frz = std::clamp(params.freeze, 0.0f, 1.0f);
        const float ovd = std::clamp(params.overdub, 0.0f, 1.0f);

        smSize_.setTarget(sizeNorm);
        smDiff_.setTarget(diffNorm);
        smModExcur_.setTarget(modExcurSamps);
        smFreeze_.setTarget(frz);
        smOverdub_.setTarget(ovd);

        if (std::fabs(diffNorm - lastDiffFlex_) > 1e-4f) {
            lastDiffFlex_ = diffNorm;
            const float rc = std::clamp(0.52f + 0.24f * diffNorm, 0.05f, 0.92f);
            flexR2_ = rc * rc;
            const float neg2rc = -2.0f * rc;
            for (int k = 0; k < 16; ++k) {
                flexA1L_[k] = neg2rc * cosWL_[k];
                flexA1R_[k] = neg2rc * cosWR_[k];
            }
        }

        const float effDecay = params.decay * (1.16f - 0.36f * damperNorm);
        const float effAirHz = params.dampAir * (1.15f - 0.40f * damperNorm);
        const float effHmidR = params.dampHmid * (1.08f - 0.24f * damperNorm);

        fdn_.updateCoeffs(sizeNorm, effDecay, params.dampSub, params.dampLmid,
                          effHmidR, effAirHz, 0.55f + 0.45f * diffNorm, params.modRate);
    }

    void process(int n, const float* inL, const float* inR, float* outL, float* outR) {
        if (n <= 0) return;
        const bool settled = smSize_.isSettled() && smDiff_.isSettled() && smModExcur_.isSettled() &&
                             smFreeze_.isSettled() && smOverdub_.isSettled();

        if (static_cast<int>(dispL_.size()) < n) {
            dispL_.resize(static_cast<size_t>(n));
            dispR_.resize(static_cast<size_t>(n));
        }

        const float gateFixed = std::clamp((1.0f - smFreeze_.cur) + smFreeze_.cur * smOverdub_.cur * 0.35f, 0.0f, 1.0f);
        if (settled) {
            for (int i = 0; i < n; ++i) {
                dispL_[i] = inL[i] * gateFixed;
                dispR_[i] = inR[i] * gateFixed;
            }
        } else {
            float tempF = smFreeze_.cur, tempO = smOverdub_.cur;
            const float p = smFreeze_.p;
            for (int i = 0; i < n; ++i) {
                tempF += (1.0f - p) * (smFreeze_.target - tempF);
                tempO += (1.0f - p) * (smOverdub_.target - tempO);
                const float g = std::clamp((1.0f - tempF) + tempF * tempO * 0.35f, 0.0f, 1.0f);
                dispL_[i] = inL[i] * g;
                dispR_[i] = inR[i] * g;
            }
        }

        const float r2 = flexR2_;
        float* dLPtr = dispL_.data();
        float* dRPtr = dispR_.data();
#if defined(__SSE2__) || defined(_M_X64)
        // Pair [L, R] flexural dispersion allpasses: pipeline 4 stages in XMM registers!
        const __m128 vR2 = _mm_set1_ps(r2);
        for (int k = 0; k < 16; k += 4) {
            const __m128 a0 = _mm_set_ps(0.0f, 0.0f, flexA1R_[k + 0], flexA1L_[k + 0]);
            const __m128 a1 = _mm_set_ps(0.0f, 0.0f, flexA1R_[k + 1], flexA1L_[k + 1]);
            const __m128 a2 = _mm_set_ps(0.0f, 0.0f, flexA1R_[k + 2], flexA1L_[k + 2]);
            const __m128 a3 = _mm_set_ps(0.0f, 0.0f, flexA1R_[k + 3], flexA1L_[k + 3]);
            __m128 z1_0 = _mm_set_ps(0.0f, 0.0f, flexZ1R_[k + 0], flexZ1L_[k + 0]);
            __m128 z2_0 = _mm_set_ps(0.0f, 0.0f, flexZ2R_[k + 0], flexZ2L_[k + 0]);
            __m128 z1_1 = _mm_set_ps(0.0f, 0.0f, flexZ1R_[k + 1], flexZ1L_[k + 1]);
            __m128 z2_1 = _mm_set_ps(0.0f, 0.0f, flexZ2R_[k + 1], flexZ2L_[k + 1]);
            __m128 z1_2 = _mm_set_ps(0.0f, 0.0f, flexZ1R_[k + 2], flexZ1L_[k + 2]);
            __m128 z2_2 = _mm_set_ps(0.0f, 0.0f, flexZ2R_[k + 2], flexZ2L_[k + 2]);
            __m128 z1_3 = _mm_set_ps(0.0f, 0.0f, flexZ1R_[k + 3], flexZ1L_[k + 3]);
            __m128 z2_3 = _mm_set_ps(0.0f, 0.0f, flexZ2R_[k + 3], flexZ2L_[k + 3]);

            for (int i = 0; i < n; ++i) {
                __m128 x = _mm_set_ps(0.0f, 0.0f, dRPtr[i], dLPtr[i]);
                { const __m128 y = _mm_add_ps(_mm_mul_ps(vR2, x), z1_0); z1_0 = _mm_add_ps(_mm_mul_ps(a0, _mm_sub_ps(x, y)), z2_0); z2_0 = _mm_sub_ps(x, _mm_mul_ps(vR2, y)); x = y; }
                { const __m128 y = _mm_add_ps(_mm_mul_ps(vR2, x), z1_1); z1_1 = _mm_add_ps(_mm_mul_ps(a1, _mm_sub_ps(x, y)), z2_1); z2_1 = _mm_sub_ps(x, _mm_mul_ps(vR2, y)); x = y; }
                { const __m128 y = _mm_add_ps(_mm_mul_ps(vR2, x), z1_2); z1_2 = _mm_add_ps(_mm_mul_ps(a2, _mm_sub_ps(x, y)), z2_2); z2_2 = _mm_sub_ps(x, _mm_mul_ps(vR2, y)); x = y; }
                { const __m128 y = _mm_add_ps(_mm_mul_ps(vR2, x), z1_3); z1_3 = _mm_add_ps(_mm_mul_ps(a3, _mm_sub_ps(x, y)), z2_3); z2_3 = _mm_sub_ps(x, _mm_mul_ps(vR2, y)); x = y; }
                dLPtr[i] = _mm_cvtss_f32(x);
                dRPtr[i] = _mm_cvtss_f32(_mm_shuffle_ps(x, x, 1));
            }
            auto storePair = [&](int idx, __m128 s1, __m128 s2) {
                alignas(16) float p1[4], p2[4];
                _mm_store_ps(p1, s1); _mm_store_ps(p2, s2);
                flexZ1L_[idx] = p1[0]; flexZ1R_[idx] = p1[1];
                flexZ2L_[idx] = p2[0]; flexZ2R_[idx] = p2[1];
            };
            storePair(k + 0, z1_0, z2_0); storePair(k + 1, z1_1, z2_1);
            storePair(k + 2, z1_2, z2_2); storePair(k + 3, z1_3, z2_3);
        }
#else
        for (int k = 0; k < 16; ++k) {
            const float aL = flexA1L_[k];
            const float aR = flexA1R_[k];
            float z1L = flexZ1L_[k], z2L = flexZ2L_[k];
            float z1R = flexZ1R_[k], z2R = flexZ2R_[k];
            for (int i = 0; i < n; ++i) {
                const float xL = dLPtr[i];
                const float yL = r2 * xL + z1L;
                z1L = aL * (xL - yL) + z2L;
                z2L = xL - r2 * yL;
                dLPtr[i] = yL;

                const float xR = dRPtr[i];
                const float yR = r2 * xR + z1R;
                z1R = aR * (xR - yR) + z2R;
                z2R = xR - r2 * yR;
                dRPtr[i] = yR;
            }
            flexZ1L_[k] = z1L; flexZ2L_[k] = z2L;
            flexZ1R_[k] = z1R; flexZ2R_[k] = z2R;
        }
#endif

        static constexpr float kGL8[8] = {0.45f, 0.14f, -0.43f, -0.12f, 0.42f, 0.15f, -0.40f, -0.13f};
        static constexpr float kGR8[8] = {0.14f, 0.45f, -0.12f, -0.43f, 0.15f, 0.42f, -0.13f, -0.40f};
        const float msToSamps = 0.001f * sr_;
        alignas(32) float pL[simd_fdn::kChunk], pR[simd_fdn::kChunk];
        alignas(32) float inj[8][simd_fdn::kChunk], busOut[8][simd_fdn::kChunk];
        float innerApSamps[8];

        int done = 0;
        while (done < n) {
            const float minSz = (std::min)(smSize_.cur, smSize_.target);
            const int c = (std::min)(n - done, fdn_.maxSafeChunk(minSz));

            const float sizeScale = smSize_.advance(c);
            const float diffNorm = smDiff_.advance(c);
            const float modExcur = smModExcur_.advance(c);
            const float freezeSm = smFreeze_.advance(c);
            const float overdubSm = smOverdub_.advance(c);
            const float loopFreeze = freezeSm * (1.0f - 0.025f * overdubSm);
            const float apG = 0.35f + 0.38f * diffNorm;
            const float inApG = 0.38f + 0.28f * diffNorm;

            preApL_[0].processBlock(c, dLPtr + done, pL, 1.83f * sizeScale * msToSamps, apG);
            preApL_[1].processBlock(c, pL, pL, 4.11f * sizeScale * msToSamps, apG * 0.88f);
            preApR_[0].processBlock(c, dRPtr + done, pR, 2.19f * sizeScale * msToSamps, apG);
            preApR_[1].processBlock(c, pR, pR, 4.63f * sizeScale * msToSamps, apG * 0.88f);

            for (int k = 0; k < 8; ++k) {
                innerApSamps[k] = innerApMs_[k] * sizeScale * msToSamps;
                const float gL = kGL8[k], gR = kGR8[k];
#if defined(VIBREIT_HAS_AVX2)
                const __m256 vGL = _mm256_set1_ps(gL), vGR = _mm256_set1_ps(gR);
                for (int i = 0; i < c; i += 8) {
                    _mm256_store_ps(&inj[k][i], _mm256_fmadd_ps(vGL, _mm256_load_ps(pL + i),
                                                _mm256_mul_ps(vGR, _mm256_load_ps(pR + i))));
                }
#else
                for (int i = 0; i < c; ++i) inj[k][i] = pL[i] * gL + pR[i] * gR;
#endif
            }

            fdn_.processChunk<true>(c, inj, busOut, sizeScale, modExcur, loopFreeze,
                                    innerAp_, innerApSamps, inApG);

            int i = 0;
#if defined(VIBREIT_HAS_AVX2)
            const __m256 w0 = _mm256_set1_ps(0.78f * 0.44f);
            const __m256 w2 = _mm256_set1_ps(0.78f * 0.42f);
            const __m256 w4 = _mm256_set1_ps(0.78f * 0.40f);
            const __m256 w6 = _mm256_set1_ps(0.78f * 0.38f);
            for (; i + 8 <= c; i += 8) {
                __m256 yL = _mm256_fmsub_ps(w0, _mm256_load_ps(&busOut[0][i]), _mm256_mul_ps(w2, _mm256_load_ps(&busOut[2][i])));
                yL = _mm256_add_ps(yL, _mm256_fmsub_ps(w4, _mm256_load_ps(&busOut[4][i]), _mm256_mul_ps(w6, _mm256_load_ps(&busOut[6][i]))));
                _mm256_storeu_ps(outL + done + i, yL);

                __m256 yR = _mm256_fmsub_ps(w0, _mm256_load_ps(&busOut[1][i]), _mm256_mul_ps(w2, _mm256_load_ps(&busOut[3][i])));
                yR = _mm256_add_ps(yR, _mm256_fmsub_ps(w4, _mm256_load_ps(&busOut[5][i]), _mm256_mul_ps(w6, _mm256_load_ps(&busOut[7][i]))));
                _mm256_storeu_ps(outR + done + i, yR);
            }
#endif
            for (; i < c; ++i) {
                outL[done + i] = 0.78f * (0.44f * busOut[0][i] - 0.42f * busOut[2][i] + 0.40f * busOut[4][i] - 0.38f * busOut[6][i]);
                outR[done + i] = 0.78f * (0.44f * busOut[1][i] - 0.42f * busOut[3][i] + 0.40f * busOut[5][i] - 0.38f * busOut[7][i]);
            }

            done += c;
        }
    }

private:
    float sr_ = 48000.0f;
    int maxBlockSize_ = 512;
    EngineParams params_{};
    bool hasParams_ = false;
    float lastDiffFlex_ = -1.0f;
    float flexR2_ = 0.5f;
    float cosWL_[16]{}, cosWR_[16]{};
    float flexA1L_[16]{}, flexA1R_[16]{};
    float flexZ1L_[16]{}, flexZ2L_[16]{}, flexZ1R_[16]{}, flexZ2R_[16]{};

    simd_fdn::ModAllpass preApL_[2], preApR_[2];
    simd_fdn::ModAllpass innerAp_[8];
    float innerApMs_[8]{};
    simd_fdn::SimdParaunitaryFdn<8> fdn_;

    simd_fdn::SmoothParam smSize_, smDiff_, smModExcur_, smFreeze_, smOverdub_;
    std::vector<float> dispL_, dispR_;
};
#endif

/**
 * Hybrid Flagship Steel Plate Engine:
 *  - Below ~820 Hz (LR4 crossover): 48-mode AVX2 Kirchhoff-Love rectangular steel eigenmodes
 *  - Above ~820 Hz: 16-stage Kirchhoff flexural dispersion cascade + Figure-8 allpass tank.
 */
class HybridSteelPlateEngine final : public IReverbEngine {
public:
    void init(int sampleRate, int maxBlockSize) override {
        sampleRate_ = (std::max)(8000, sampleRate);
        maxBlockSize_ = (std::max)(16, maxBlockSize);

        modalBank_.init(sampleRate_);
        hfTank_.init(sampleRate_, maxBlockSize_);

        const float fc = 820.0f;
        const float fs = static_cast<float>(sampleRate_);
        for (int ch = 0; ch < 2; ++ch) {
            lp1_[ch].setButterworthLp(fc, fs);
            lp2_[ch].setButterworthLp(fc, fs);
            hp1_[ch].setButterworthHp(fc, fs);
            hp2_[ch].setButterworthHp(fc, fs);
        }

        lfL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        lfR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankInL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankInR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        modOutL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        modOutR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankOutL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankOutR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        clear();
    }

    void clear() override {
        modalBank_.clear();
        hfTank_.clear();
        for (int ch = 0; ch < 2; ++ch) {
            lp1_[ch].reset();
            lp2_[ch].reset();
            hp1_[ch].reset();
            hp2_[ch].reset();
        }
    }

    void setParams(const EngineParams& params) override {
        modalBank_.setParams(params.size, params.decay, params.dampSub,
                             params.dampLmid, params.character, params.freeze,
                             params.overdub);
        hfTank_.setParams(params);
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) override {
        if (numSamples <= 0) return;
        sonore::ScopedNoDenormals noDenormals;

        int done = 0;
        while (done < numSamples) {
            const int n = (std::min)(numSamples - done, maxBlockSize_);

            for (int i = 0; i < n; ++i) {
                const float xL = inL[done + i];
                const float xR = inR[done + i];
                const float lowL = lp2_[0].tick(lp1_[0].tick(xL));
                const float lowR = lp2_[1].tick(lp1_[1].tick(xR));
                const float hiL = hp2_[0].tick(hp1_[0].tick(xL));
                const float hiR = hp2_[1].tick(hp1_[1].tick(xR));

                lfL_[i] = lowL;
                lfR_[i] = lowR;
                tankInL_[i] = hiL + 0.45f * lowL;
                tankInR_[i] = hiR + 0.45f * lowR;
            }

            modalBank_.process(n, lfL_.data(), lfR_.data(), modOutL_.data(), modOutR_.data());
            hfTank_.process(n, tankInL_.data(), tankInR_.data(), tankOutL_.data(), tankOutR_.data());

            for (int i = 0; i < n; ++i) {
                outL[done + i] = tankOutL_[i] + 0.85f * modOutL_[i];
                outR[done + i] = tankOutR_[i] + 0.85f * modOutR_[i];
            }

            done += n;
        }
    }

private:
    int sampleRate_ = 48000;
    int maxBlockSize_ = 512;

    KirchhoffSteelModal modalBank_;
#if defined(VIBREIT_USE_FAUST_REF)
    FaustEngineWrapper<SteelPlateDsp> hfTank_;
#else
    SimdSteelPlateHfTank hfTank_;
#endif

    BiquadState lp1_[2], lp2_[2], hp1_[2], hp2_[2];
    std::vector<float> lfL_, lfR_, tankInL_, tankInR_, modOutL_, modOutR_, tankOutL_, tankOutR_;
};

} // namespace

std::unique_ptr<IReverbEngine> createSteelPlateEngine() {
    return std::make_unique<HybridSteelPlateEngine>();
}

} // namespace vibreit
