#if defined(VIBREIT_USE_FAUST_REF)

#include "../FaustBridge.h"
#include <mutex>

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4189 4244 4305 4458)
#endif
#include "CathedralTankDsp.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

namespace vibreit {
std::unique_ptr<IReverbEngine> createCathedralTankEngine() {
    return std::make_unique<FaustEngineWrapper<CathedralTankDsp>>();
}
} // namespace vibreit

#else

#include "SimdFdnCore.h"

namespace vibreit {
namespace {

class SimdCathedralTankEngine final : public IReverbEngine {
public:
    void init(int sampleRate, int /*maxBlockSize*/) override {
        sr_ = static_cast<float>((std::max)(8000, sampleRate));

        const float maxSize = 2.05f;
        apL_[0].init(static_cast<int>(std::ceil(0.00433f * maxSize * sr_)));
        apL_[1].init(static_cast<int>(std::ceil(0.00787f * maxSize * sr_)));
        apL_[2].init(static_cast<int>(std::ceil(0.01361f * maxSize * sr_)));
        apL_[3].init(static_cast<int>(std::ceil(0.02111f * maxSize * sr_)));
        apR_[0].init(static_cast<int>(std::ceil(0.00491f * maxSize * sr_)));
        apR_[1].init(static_cast<int>(std::ceil(0.00863f * maxSize * sr_)));
        apR_[2].init(static_cast<int>(std::ceil(0.01487f * maxSize * sr_)));
        apR_[3].init(static_cast<int>(std::ceil(0.02269f * maxSize * sr_)));

        const int grainSamps = static_cast<int>(std::ceil(0.046f * sr_)) + 16;
        octDelayL_.init(grainSamps);
        octDelayR_.init(grainSamps);
        octPreLpL_.prepare(5500.0f, sr_);
        octPreLpR_.prepare(5500.0f, sr_);
        octPostLpL_.prepare(7800.0f, sr_);
        octPostLpR_.prepare(7800.0f, sr_);

        static constexpr float kCathMs16[16] = {
            47.1f, 52.3f, 58.7f, 64.1f, 70.9f, 77.3f, 83.9f, 90.7f,
            97.7f, 104.9f, 112.9f, 121.3f, 129.7f, 138.1f, 147.1f, 156.7f
        };
        static constexpr int kPrimes16[16] = {
            13, 19, 29, 37, 47, 59, 71, 83, 97, 113, 131, 149, 167, 181, 199, 223
        };
        static constexpr float kWA16[8] = {0.73f, 1.18f, 0.86f, 1.31f, 0.64f, 1.09f, 1.42f, 0.94f};
        static constexpr float kWB16[8] = {1.27f, 0.71f, 1.14f, 0.67f, 1.36f, 0.83f, 0.98f, 1.21f};
        fdn_.init(sampleRate, kCathMs16, kPrimes16, kWA16, kWB16);

        smSize_.prepare(sr_);
        smDiff_.prepare(sr_);
        smAir_.prepare(sr_);
        smModDepthNorm_.prepare(sr_);
        smFreeze_.prepare(sr_);
        smOverdub_.prepare(sr_);

        hasParams_ = false;
        setParams(EngineParams{});
        clear();
    }

    void clear() override {
        for (int i = 0; i < 4; ++i) {
            apL_[i].clear();
            apR_[i].clear();
        }
        octDelayL_.clear();
        octDelayR_.clear();
        octPreLpL_.reset(); octPreLpR_.reset();
        octPostLpL_.reset(); octPostLpR_.reset();
        octPhasor_ = 0.0f;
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
        const float airNorm = std::clamp(params.character * 0.01f, 0.0f, 1.0f);
        const float modNorm = std::clamp(params.modDepth * 0.01f, 0.0f, 1.0f);
        const float frz = std::clamp(params.freeze, 0.0f, 1.0f);
        const float ovd = std::clamp(params.overdub, 0.0f, 1.0f);

        smSize_.setTarget(sizeNorm);
        smDiff_.setTarget(diffNorm);
        smAir_.setTarget(airNorm);
        smModDepthNorm_.setTarget(modNorm);
        smFreeze_.setTarget(frz);
        smOverdub_.setTarget(ovd);

        const float effModRate = params.modRate * (0.85f + 0.30f * airNorm);
        fdn_.updateCoeffs(sizeNorm, params.decay, params.dampSub, params.dampLmid,
                          params.dampHmid, params.dampAir, 0.55f + 0.45f * diffNorm, effModRate);
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) override {
        if (numSamples <= 0) return;
        sonore::ScopedNoDenormals noDenormals;

        static constexpr float kGEven[16] = {
            0.35f, 0.11f, -0.34f, -0.10f, 0.33f, 0.12f, -0.32f, -0.09f,
            0.34f, 0.10f, -0.33f, -0.11f, 0.32f, 0.09f, -0.31f, -0.12f
        };
        static constexpr float kGOdd[16] = {
            0.11f, 0.35f, -0.10f, -0.34f, 0.12f, 0.33f, -0.09f, -0.32f,
            0.10f, 0.34f, -0.11f, -0.33f, 0.09f, 0.32f, -0.12f, -0.31f
        };

        const float msToSamps = 0.001f * sr_;
        const float grainSamps = 0.044f * sr_;
        const float grainInc = 1000.0f / (44.0f * sr_);
        const float modMaxSamps = 0.00135f * sr_;

        alignas(32) float dL[simd_fdn::kChunk], dR[simd_fdn::kChunk];
        alignas(32) float inj[16][simd_fdn::kChunk];
        alignas(32) float busOut[16][simd_fdn::kChunk];

        int done = 0;
        while (done < numSamples) {
            const float minSz = (std::min)(smSize_.cur, smSize_.target);
            const int c = (std::min)(numSamples - done, fdn_.maxSafeChunk(minSz));

            const float sizeScale = smSize_.advance(c);
            const float diffNorm = smDiff_.advance(c);
            const float airNorm = smAir_.advance(c);
            const float modNorm = smModDepthNorm_.advance(c);
            const float freezeSm = smFreeze_.advance(c);
            const float overdubSm = smOverdub_.advance(c);

            const float inGate = std::clamp((1.0f - freezeSm) + freezeSm * overdubSm * 0.35f, 0.0f, 1.0f);
            const float loopFreeze = freezeSm * (1.0f - 0.025f * overdubSm);
            const float apG = 0.30f + 0.44f * diffNorm;
            const float modExcur = modNorm * (1.0f + 0.75f * airNorm) * modMaxSamps;

            for (int i = 0; i < c; ++i) {
                dL[i] = inL[done + i] * inGate;
                dR[i] = inR[done + i] * inGate;
            }
            apL_[0].processBlock(c, dL, dL,  4.33f * sizeScale * msToSamps, apG);
            apL_[1].processBlock(c, dL, dL,  7.87f * sizeScale * msToSamps, apG * 0.94f);
            apL_[2].processBlock(c, dL, dL, 13.61f * sizeScale * msToSamps, apG * 0.88f);
            apL_[3].processBlock(c, dL, dL, 21.11f * sizeScale * msToSamps, apG * 0.82f);

            apR_[0].processBlock(c, dR, dR,  4.91f * sizeScale * msToSamps, apG);
            apR_[1].processBlock(c, dR, dR,  8.63f * sizeScale * msToSamps, apG * 0.94f);
            apR_[2].processBlock(c, dR, dR, 14.87f * sizeScale * msToSamps, apG * 0.88f);
            apR_[3].processBlock(c, dR, dR, 22.69f * sizeScale * msToSamps, apG * 0.82f);

            const float shimAmt = (std::max)(0.0f, (airNorm - 0.30f) / 0.70f) * 0.16f;
            if (shimAmt > 1e-4f) {
                for (int i = 0; i < c; ++i) {
                    octPhasor_ += grainInc;
                    if (octPhasor_ >= 1.0f) octPhasor_ -= 1.0f;
                    const float phB = (octPhasor_ + 0.5f >= 1.0f) ? (octPhasor_ - 0.5f) : (octPhasor_ + 0.5f);
                    const float dA = (1.0f - octPhasor_) * grainSamps + 2.0f;
                    const float dB = (1.0f - phB) * grainSamps + 2.0f;
                    const float tA = 4.0f * octPhasor_ * (1.0f - octPhasor_);
                    const float winA = tA * (0.775f + 0.225f * tA);
                    const float winB = 1.0f - winA;

                    const float preL = octPreLpL_.process(dL[i]);
                    const float preR = octPreLpR_.process(dR[i]);
                    const float oL = octDelayL_.read(dA) * winA + octDelayL_.read(dB) * winB;
                    const float oR = octDelayR_.read(dA) * winA + octDelayR_.read(dB) * winB;
                    octDelayL_.write(preL);
                    octDelayR_.write(preR);
                    dL[i] += shimAmt * octPostLpL_.process(oL);
                    dR[i] += shimAmt * octPostLpR_.process(oR);
                }
            }

            for (int k = 0; k < 16; ++k) {
                const float gE = kGEven[k], gO = kGOdd[k];
#if defined(VIBREIT_HAS_AVX2)
                const __m256 vE = _mm256_set1_ps(gE), vO = _mm256_set1_ps(gO);
                for (int i = 0; i < c; i += 8) {
                    _mm256_store_ps(&inj[k][i], _mm256_fmadd_ps(vE, _mm256_load_ps(dL + i),
                                                _mm256_mul_ps(vO, _mm256_load_ps(dR + i))));
                }
#else
                for (int i = 0; i < c; ++i) inj[k][i] = dL[i] * gE + dR[i] * gO;
#endif
            }

            fdn_.processChunk<true>(c, inj, busOut, sizeScale, modExcur, loopFreeze);

            int i = 0;
#if defined(VIBREIT_HAS_AVX2)
            const __m256 vScale = _mm256_set1_ps(0.259f);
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
                outL[done + i] = 0.259f * (busOut[0][i] - busOut[2][i] + busOut[4][i] - busOut[6][i] +
                                           busOut[8][i] - busOut[10][i] + busOut[12][i] - busOut[14][i]);
                outR[done + i] = 0.259f * (busOut[1][i] - busOut[3][i] + busOut[5][i] - busOut[7][i] +
                                           busOut[9][i] - busOut[11][i] + busOut[13][i] - busOut[15][i]);
            }

            done += c;
        }
    }

private:
    float sr_ = 48000.0f;
    EngineParams params_{};
    bool hasParams_ = false;

    simd_fdn::ModAllpass apL_[4], apR_[4];
    simd_fdn::FracDelayLine octDelayL_, octDelayR_;
    simd_fdn::OnePoleLp octPreLpL_, octPreLpR_, octPostLpL_, octPostLpR_;
    float octPhasor_ = 0.0f;
    simd_fdn::SimdParaunitaryFdn<16> fdn_;

    simd_fdn::SmoothParam smSize_, smDiff_, smAir_, smModDepthNorm_, smFreeze_, smOverdub_;
};

} // namespace

std::unique_ptr<IReverbEngine> createCathedralTankEngine() {
    return std::make_unique<SimdCathedralTankEngine>();
}

} // namespace vibreit

#endif
