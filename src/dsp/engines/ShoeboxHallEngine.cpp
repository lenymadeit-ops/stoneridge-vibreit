#if defined(VIBREIT_USE_FAUST_REF)

#include "../FaustBridge.h"
#include <mutex>

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4189 4244 4305 4458)
#endif
#include "ShoeboxHallDsp.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

namespace vibreit {
std::unique_ptr<IReverbEngine> createShoeboxHallEngine() {
    return std::make_unique<FaustEngineWrapper<ShoeboxHallDsp>>();
}
} // namespace vibreit

#else

#include "SimdFdnCore.h"

namespace vibreit {
namespace {

class SimdShoeboxHallEngine final : public IReverbEngine {
public:
    void init(int sampleRate, int /*maxBlockSize*/) override {
        sr_ = static_cast<float>((std::max)(8000, sampleRate));

        const float maxSize = 2.05f;
        apL_[0].init(static_cast<int>(std::ceil(0.00313f * maxSize * sr_)));
        apL_[1].init(static_cast<int>(std::ceil(0.00571f * maxSize * sr_)));
        apL_[2].init(static_cast<int>(std::ceil(0.00929f * maxSize * sr_)));
        apR_[0].init(static_cast<int>(std::ceil(0.00367f * maxSize * sr_)));
        apR_[1].init(static_cast<int>(std::ceil(0.00643f * maxSize * sr_)));
        apR_[2].init(static_cast<int>(std::ceil(0.01013f * maxSize * sr_)));

        balcDelayL_.init(static_cast<int>(std::ceil(0.0173f * maxSize * sr_)));
        balcDelayR_.init(static_cast<int>(std::ceil(0.0209f * maxSize * sr_)));
        balcLpL_.prepare(2600.0f, sr_);
        balcLpR_.prepare(2600.0f, sr_);

        static constexpr float kBaseMs16[16] = {
            31.1f, 35.3f, 39.7f, 44.3f, 49.1f, 54.7f, 60.1f, 65.9f,
            71.9f, 78.7f, 85.3f, 91.9f, 98.3f, 105.1f, 112.3f, 119.3f
        };
        static constexpr int kPrimes16[16] = {
            13, 19, 29, 37, 47, 59, 71, 83, 97, 113, 131, 149, 167, 181, 199, 223
        };
        static constexpr float kWA16[8] = {0.73f, 1.18f, 0.86f, 1.31f, 0.64f, 1.09f, 1.42f, 0.94f};
        static constexpr float kWB16[8] = {1.27f, 0.71f, 1.14f, 0.67f, 1.36f, 0.83f, 0.98f, 1.21f};
        fdn_.init(sampleRate, kBaseMs16, kPrimes16, kWA16, kWB16);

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
        for (int i = 0; i < 3; ++i) {
            apL_[i].clear();
            apR_[i].clear();
        }
        balcDelayL_.clear();
        balcDelayR_.clear();
        balcLpL_.reset();
        balcLpR_.reset();
        fdn_.clear();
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
        const float modExcurSamps = std::clamp(params.modDepth * 0.01f, 0.0f, 1.0f) * (0.00075f * sr_);
        const float frz = std::clamp(params.freeze, 0.0f, 1.0f);
        const float ovd = std::clamp(params.overdub, 0.0f, 1.0f);

        smSize_.setTarget(sizeNorm);
        smDiff_.setTarget(diffNorm);
        smChar_.setTarget(charNorm);
        smModExcur_.setTarget(modExcurSamps);
        smFreeze_.setTarget(frz);
        smOverdub_.setTarget(ovd);

        fdn_.updateCoeffs(sizeNorm, params.decay, params.dampSub, params.dampLmid,
                          params.dampHmid, params.dampAir, 0.45f + 0.55f * diffNorm, params.modRate);
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) override {
        if (numSamples <= 0) return;
        sonore::ScopedNoDenormals noDenormals;

        static constexpr float kGEven[16] = {
            0.36f, 0.09f, -0.35f, -0.10f, 0.34f, 0.11f, -0.33f, -0.08f,
            0.35f, 0.10f, -0.34f, -0.09f, 0.33f, 0.08f, -0.32f, -0.11f
        };
        static constexpr float kGOdd[16] = {
            0.09f, 0.36f, -0.10f, -0.35f, 0.11f, 0.34f, -0.08f, -0.33f,
            0.10f, 0.35f, -0.09f, -0.34f, 0.08f, 0.33f, -0.11f, -0.32f
        };

        const float msToSamps = 0.001f * sr_;
        alignas(32) float dL[simd_fdn::kChunk], dR[simd_fdn::kChunk];
        alignas(32) float bL[simd_fdn::kChunk], bR[simd_fdn::kChunk];
        alignas(32) float crossL[simd_fdn::kChunk], crossR[simd_fdn::kChunk];
        alignas(32) float inj[16][simd_fdn::kChunk];
        alignas(32) float busOut[16][simd_fdn::kChunk];

        int done = 0;
        while (done < numSamples) {
            const float minSz = (std::min)(smSize_.cur, smSize_.target);
            const int maxSafe = fdn_.maxSafeChunk(minSz);
            const int c = (std::min)(numSamples - done, maxSafe);

            const float sizeScale = smSize_.advance(c);
            const float diffNorm = smDiff_.advance(c);
            const float charNorm = smChar_.advance(c);
            const float modExcur = smModExcur_.advance(c);
            const float freezeSm = smFreeze_.advance(c);
            const float overdubSm = smOverdub_.advance(c);

            const float inGate = std::clamp((1.0f - freezeSm) + freezeSm * overdubSm * 0.35f, 0.0f, 1.0f);
            const float loopFreeze = freezeSm * (1.0f - 0.025f * overdubSm);
            const float apG0 = 0.25f + 0.42f * diffNorm;
            const float balcW = charNorm * 0.28f;

            for (int i = 0; i < c; ++i) {
                dL[i] = inL[done + i] * inGate;
                dR[i] = inR[done + i] * inGate;
            }
            apL_[0].processBlock(c, dL, dL, 3.13f * sizeScale * msToSamps, apG0);
            apL_[1].processBlock(c, dL, dL, 5.71f * sizeScale * msToSamps, apG0 * 0.92f);
            apL_[2].processBlock(c, dL, dL, 9.29f * sizeScale * msToSamps, apG0 * 0.85f);

            apR_[0].processBlock(c, dR, dR, 3.67f * sizeScale * msToSamps, apG0);
            apR_[1].processBlock(c, dR, dR, 6.43f * sizeScale * msToSamps, apG0 * 0.92f);
            apR_[2].processBlock(c, dR, dR, 10.13f * sizeScale * msToSamps, apG0 * 0.85f);

            balcDelayL_.readBlockOffset(c, 17.3f * sizeScale * msToSamps, crossL);
            balcDelayR_.readBlockOffset(c, 20.9f * sizeScale * msToSamps, crossR);
            balcDelayL_.writeBlock(c, dR);
            balcDelayR_.writeBlock(c, dL);
            for (int i = 0; i < c; ++i) {
                bL[i] = dL[i] + balcW * balcLpL_.process(crossL[i]);
                bR[i] = dR[i] + balcW * balcLpR_.process(crossR[i]);
            }

            // Planar vectorized 16-ch injection
            for (int k = 0; k < 16; ++k) {
                const float gE = kGEven[k], gO = kGOdd[k];
#if defined(VIBREIT_HAS_AVX2)
                const __m256 vE = _mm256_set1_ps(gE);
                const __m256 vO = _mm256_set1_ps(gO);
                for (int i = 0; i < c; i += 8) {
                    const __m256 vL = _mm256_load_ps(bL + i);
                    const __m256 vR = _mm256_load_ps(bR + i);
                    _mm256_store_ps(&inj[k][i], _mm256_fmadd_ps(vE, vL, _mm256_mul_ps(vO, vR)));
                }
#else
                for (int i = 0; i < c; ++i) inj[k][i] = bL[i] * gE + bR[i] * gO;
#endif
            }

            fdn_.processChunk<true>(c, inj, busOut, sizeScale, modExcur, loopFreeze);

            // Planar vectorized stereo extraction
            int i = 0;
#if defined(VIBREIT_HAS_AVX2)
            const __m256 vScale = _mm256_set1_ps(0.252f);
            for (; i + 8 <= c; i += 8) {
                __m256 sumL = _mm256_sub_ps(_mm256_load_ps(&busOut[0][i]), _mm256_load_ps(&busOut[2][i]));
                sumL = _mm256_add_ps(sumL, _mm256_sub_ps(_mm256_load_ps(&busOut[4][i]), _mm256_load_ps(&busOut[6][i])));
                sumL = _mm256_add_ps(sumL, _mm256_sub_ps(_mm256_load_ps(&busOut[8][i]), _mm256_load_ps(&busOut[10][i])));
                sumL = _mm256_add_ps(sumL, _mm256_sub_ps(_mm256_load_ps(&busOut[12][i]), _mm256_load_ps(&busOut[14][i])));
                _mm256_storeu_ps(outL + done + i, _mm256_mul_ps(sumL, vScale));

                __m256 sumR = _mm256_sub_ps(_mm256_load_ps(&busOut[1][i]), _mm256_load_ps(&busOut[3][i]));
                sumR = _mm256_add_ps(sumR, _mm256_sub_ps(_mm256_load_ps(&busOut[5][i]), _mm256_load_ps(&busOut[7][i])));
                sumR = _mm256_add_ps(sumR, _mm256_sub_ps(_mm256_load_ps(&busOut[9][i]), _mm256_load_ps(&busOut[11][i])));
                sumR = _mm256_add_ps(sumR, _mm256_sub_ps(_mm256_load_ps(&busOut[13][i]), _mm256_load_ps(&busOut[15][i])));
                _mm256_storeu_ps(outR + done + i, _mm256_mul_ps(sumR, vScale));
            }
#endif
            for (; i < c; ++i) {
                outL[done + i] = 0.252f * (busOut[0][i] - busOut[2][i] + busOut[4][i] - busOut[6][i] +
                                           busOut[8][i] - busOut[10][i] + busOut[12][i] - busOut[14][i]);
                outR[done + i] = 0.252f * (busOut[1][i] - busOut[3][i] + busOut[5][i] - busOut[7][i] +
                                           busOut[9][i] - busOut[11][i] + busOut[13][i] - busOut[15][i]);
            }

            done += c;
        }
    }

private:
    float sr_ = 48000.0f;
    EngineParams params_{};
    bool hasParams_ = false;

    simd_fdn::ModAllpass apL_[3], apR_[3];
    simd_fdn::FracDelayLine balcDelayL_, balcDelayR_;
    simd_fdn::OnePoleLp balcLpL_, balcLpR_;
    simd_fdn::SimdParaunitaryFdn<16> fdn_;

    simd_fdn::SmoothParam smSize_, smDiff_, smChar_, smModExcur_, smFreeze_, smOverdub_;
};

} // namespace

std::unique_ptr<IReverbEngine> createShoeboxHallEngine() {
    return std::make_unique<SimdShoeboxHallEngine>();
}

} // namespace vibreit

#endif
