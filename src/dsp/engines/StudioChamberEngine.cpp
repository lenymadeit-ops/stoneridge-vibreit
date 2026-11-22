#if defined(VIBREIT_USE_FAUST_REF)

#include "../FaustBridge.h"
#include <mutex>

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4189 4244 4305 4458)
#endif
#include "StudioChamberDsp.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

namespace vibreit {
std::unique_ptr<IReverbEngine> createStudioChamberEngine() {
    return std::make_unique<FaustEngineWrapper<StudioChamberDsp>>();
}
} // namespace vibreit

#else

#include "SimdFdnCore.h"

namespace vibreit {
namespace {

class SimdStudioChamberEngine final : public IReverbEngine {
public:
    void init(int sampleRate, int /*maxBlockSize*/) override {
        sr_ = static_cast<float>((std::max)(8000, sampleRate));

        const float maxSize = 2.05f;
        apL_[0].init(static_cast<int>(std::ceil(0.00211f * maxSize * sr_)));
        apL_[1].init(static_cast<int>(std::ceil(0.00419f * maxSize * sr_)));
        apR_[0].init(static_cast<int>(std::ceil(0.00257f * maxSize * sr_)));
        apR_[1].init(static_cast<int>(std::ceil(0.00479f * maxSize * sr_)));

        static constexpr float kMainMs8[8]   = {14.9f, 17.3f, 20.1f, 23.3f, 26.9f, 30.7f, 34.9f, 39.7f};
        static constexpr float kAlcoveMs8[8] = {31.3f, 36.7f, 42.1f, 47.9f, 54.1f, 61.3f, 68.3f, 76.1f};
        static constexpr int kPrimes8[8] = {13, 23, 37, 53, 71, 97, 127, 163};
        static constexpr float kWA8[4] = {0.73f, 1.18f, 0.89f, 1.31f};
        static constexpr float kWB8[4] = {1.24f, 0.68f, 1.11f, 0.81f};

        chainA_.init(sampleRate, kMainMs8, kPrimes8, kWA8, kWB8);
        chainB_.init(sampleRate, kAlcoveMs8, kPrimes8, kWA8, kWB8);

        smSize_.prepare(sr_);
        smDiff_.prepare(sr_);
        smChar_.prepare(sr_);
        smModExcur_.prepare(sr_);
        smFreeze_.prepare(sr_);
        smOverdub_.prepare(sr_);

        hasParams_ = false;
        setParams(EngineParams{});
        clear();
    }

    void clear() override {
        for (int i = 0; i < 2; ++i) {
            apL_[i].clear();
            apR_[i].clear();
        }
        chainA_.clear();
        chainB_.clear();
    }

    void setParams(const EngineParams& params) override {
        if (hasParams_ && simd_fdn::paramsNearlyEqual(params, params_)) {
            return;
        }
        hasParams_ = true;
        params_ = params;

        const float sizeNorm = std::clamp(params.size * 0.01f, 0.25f, 2.0f);
        const float diffNorm = std::clamp(params.diffusion * 0.01f, 0.0f, 1.0f);
        const float charNorm = std::clamp(params.character * 0.01f, 0.0f, 1.0f);
        const float modExcurSamps = std::clamp(params.modDepth * 0.01f, 0.0f, 1.0f) * (0.00045f * sr_);
        const float frz = std::clamp(params.freeze, 0.0f, 1.0f);
        const float ovd = std::clamp(params.overdub, 0.0f, 1.0f);

        smSize_.setTarget(sizeNorm);
        smDiff_.setTarget(diffNorm);
        smChar_.setTarget(charNorm);
        smModExcur_.setTarget(modExcurSamps);
        smFreeze_.setTarget(frz);
        smOverdub_.setTarget(ovd);

        const float decayA = params.decay * (0.72f + 0.18f * charNorm);
        const float decayB = params.decay * (1.0f + 0.35f * (1.0f - 0.4f * charNorm));
        const float scatter = 0.4f + 0.6f * diffNorm;

        chainA_.updateCoeffs(sizeNorm, decayA, params.dampSub, params.dampLmid,
                             params.dampHmid, params.dampAir, scatter, params.modRate);
        chainB_.updateCoeffs(sizeNorm, decayB, params.dampSub * 1.12f, params.dampLmid * 1.08f,
                             params.dampHmid * 0.88f, params.dampAir * 0.85f, scatter, params.modRate);

        const float apTheta = 0.05f + 0.72f * charNorm;
        cosAp_ = std::cos(apTheta);
        sinAp_ = std::sin(apTheta);
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) override {
        if (numSamples <= 0) return;
        sonore::ScopedNoDenormals noDenormals;

        static constexpr float kGLMain[8] = {0.38f, 0.10f, -0.36f, -0.09f, 0.35f, 0.11f, -0.34f, -0.08f};
        static constexpr float kGRMain[8] = {0.10f, 0.38f, -0.09f, -0.36f, 0.11f, 0.35f, -0.08f, -0.34f};
        const float msToSamps = 0.001f * sr_;

        alignas(32) float dL[simd_fdn::kChunk], dR[simd_fdn::kChunk];
        alignas(32) float injA[8][simd_fdn::kChunk], injB[8][simd_fdn::kChunk];
        alignas(32) float busA[8][simd_fdn::kChunk], busB[8][simd_fdn::kChunk];

        int done = 0;
        while (done < numSamples) {
            const float minSz = (std::min)(smSize_.cur, smSize_.target);
            const int c = (std::min)(numSamples - done, chainA_.maxSafeChunk(minSz));

            const float sizeScale = smSize_.advance(c);
            const float diffNorm = smDiff_.advance(c);
            const float charNorm = smChar_.advance(c);
            const float modExcur = smModExcur_.advance(c);
            const float freezeSm = smFreeze_.advance(c);
            const float overdubSm = smOverdub_.advance(c);

            const float inGate = std::clamp((1.0f - freezeSm) + freezeSm * overdubSm * 0.35f, 0.0f, 1.0f);
            const float loopFreeze = freezeSm * (1.0f - 0.025f * overdubSm);
            const float apG = 0.28f + 0.44f * diffNorm;
            const float af = 0.06f + 0.24f * charNorm;

            for (int i = 0; i < c; ++i) {
                dL[i] = inL[done + i] * inGate;
                dR[i] = inR[done + i] * inGate;
            }
            apL_[0].processBlock(c, dL, dL, 2.11f * sizeScale * msToSamps, apG);
            apL_[1].processBlock(c, dL, dL, 4.19f * sizeScale * msToSamps, apG * 0.90f);
            apR_[0].processBlock(c, dR, dR, 2.57f * sizeScale * msToSamps, apG);
            apR_[1].processBlock(c, dR, dR, 4.79f * sizeScale * msToSamps, apG * 0.90f);

            for (int k = 0; k < 8; ++k) {
                const float gL = kGLMain[k], gR = kGRMain[k];
                const float bSign = ((k >> 1) & 1) ? -af : af;
                const bool isOdd = (k & 1) != 0;
                const float* bSrc = isOdd ? dR : dL;
#if defined(VIBREIT_HAS_AVX2)
                const __m256 vGL = _mm256_set1_ps(gL), vGR = _mm256_set1_ps(gR), vB = _mm256_set1_ps(bSign);
                for (int i = 0; i < c; i += 8) {
                    const __m256 vl = _mm256_load_ps(dL + i);
                    const __m256 vr = _mm256_load_ps(dR + i);
                    _mm256_store_ps(&injA[k][i], _mm256_fmadd_ps(vGL, vl, _mm256_mul_ps(vGR, vr)));
                    _mm256_store_ps(&injB[k][i], _mm256_mul_ps(vB, _mm256_load_ps(bSrc + i)));
                }
#else
                for (int i = 0; i < c; ++i) {
                    injA[k][i] = dL[i] * gL + dR[i] * gR;
                    injB[k][i] = bSign * bSrc[i];
                }
#endif
            }

            chainA_.computeFeedback<true>(c, sizeScale, modExcur, loopFreeze);
            chainB_.computeFeedback<true>(c, sizeScale, -modExcur, loopFreeze);

            // Orthogonal aperture coupling (givens2 across planar [8][c])
            for (int k = 0; k < 8; ++k) {
#if defined(VIBREIT_HAS_AVX2)
                const __m256 vc = _mm256_set1_ps(cosAp_), vs = _mm256_set1_ps(sinAp_);
                for (int i = 0; i < c; i += 8) {
                    const __m256 a = _mm256_load_ps(&chainA_.fbPlanar_[k][i]);
                    const __m256 b = _mm256_load_ps(&chainB_.fbPlanar_[k][i]);
                    _mm256_store_ps(&chainA_.fbPlanar_[k][i], _mm256_fmsub_ps(vc, a, _mm256_mul_ps(vs, b)));
                    _mm256_store_ps(&chainB_.fbPlanar_[k][i], _mm256_fmadd_ps(vs, a, _mm256_mul_ps(vc, b)));
                }
#else
                for (int i = 0; i < c; ++i) {
                    const float a = chainA_.fbPlanar_[k][i];
                    const float b = chainB_.fbPlanar_[k][i];
                    chainA_.fbPlanar_[k][i] = cosAp_ * a - sinAp_ * b;
                    chainB_.fbPlanar_[k][i] = sinAp_ * a + cosAp_ * b;
                }
#endif
            }

            chainA_.commitBus(c, injA, busA);
            chainB_.commitBus(c, injB, busB);

            const float alcW = (0.30f + 0.55f * charNorm) * 0.30f;
            int i = 0;
#if defined(VIBREIT_HAS_AVX2)
            const __m256 vMainW = _mm256_set1_ps(0.34f * 0.72f);
            const __m256 vAlcW = _mm256_set1_ps(alcW * 0.72f);
            for (; i + 8 <= c; i += 8) {
                const __m256 mL = _mm256_add_ps(_mm256_sub_ps(_mm256_load_ps(&busA[0][i]), _mm256_load_ps(&busA[2][i])),
                                                _mm256_sub_ps(_mm256_load_ps(&busA[4][i]), _mm256_load_ps(&busA[6][i])));
                const __m256 aL = _mm256_add_ps(_mm256_sub_ps(_mm256_load_ps(&busB[0][i]), _mm256_load_ps(&busB[2][i])),
                                                _mm256_sub_ps(_mm256_load_ps(&busB[4][i]), _mm256_load_ps(&busB[6][i])));
                _mm256_storeu_ps(outL + done + i, _mm256_fmadd_ps(vMainW, mL, _mm256_mul_ps(vAlcW, aL)));

                const __m256 mR = _mm256_add_ps(_mm256_sub_ps(_mm256_load_ps(&busA[1][i]), _mm256_load_ps(&busA[3][i])),
                                                _mm256_sub_ps(_mm256_load_ps(&busA[5][i]), _mm256_load_ps(&busA[7][i])));
                const __m256 aR = _mm256_add_ps(_mm256_sub_ps(_mm256_load_ps(&busB[1][i]), _mm256_load_ps(&busB[3][i])),
                                                _mm256_sub_ps(_mm256_load_ps(&busB[5][i]), _mm256_load_ps(&busB[7][i])));
                _mm256_storeu_ps(outR + done + i, _mm256_fmadd_ps(vMainW, mR, _mm256_mul_ps(vAlcW, aR)));
            }
#endif
            for (; i < c; ++i) {
                outL[done + i] = 0.72f * (0.34f * (busA[0][i] - busA[2][i] + busA[4][i] - busA[6][i]) +
                                          alcW  * (busB[0][i] - busB[2][i] + busB[4][i] - busB[6][i]));
                outR[done + i] = 0.72f * (0.34f * (busA[1][i] - busA[3][i] + busA[5][i] - busA[7][i]) +
                                          alcW  * (busB[1][i] - busB[3][i] + busB[5][i] - busB[7][i]));
            }

            done += c;
        }
    }

private:
    float sr_ = 48000.0f;
    EngineParams params_{};
    bool hasParams_ = false;
    float cosAp_ = 1.0f, sinAp_ = 0.0f;

    simd_fdn::ModAllpass apL_[2], apR_[2];
    simd_fdn::SimdParaunitaryFdn<8> chainA_, chainB_;
    simd_fdn::SmoothParam smSize_, smDiff_, smChar_, smModExcur_, smFreeze_, smOverdub_;
};

} // namespace

std::unique_ptr<IReverbEngine> createStudioChamberEngine() {
    return std::make_unique<SimdStudioChamberEngine>();
}

} // namespace vibreit

#endif
