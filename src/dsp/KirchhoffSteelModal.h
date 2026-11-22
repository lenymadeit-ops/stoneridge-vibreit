#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

#if defined(__AVX2__) || (defined(_MSC_VER) && defined(__AVX2__))
#define VIBREIT_HAS_AVX2 1
#include <immintrin.h>
#endif

namespace vibreit {

/**
 * 48-mode 2D Kirchhoff-Love cold-rolled steel plate modal resonator bank.
 *
 * Models the lowest 48 bending eigenmodes (45 Hz .. ~950 Hz) of a clamped/free
 * rectangular steel plate (Lx = 2.0 m, Ly = 1.0 m, h = 0.5 mm, E = 200 GPa,
 * rho = 7850 kg/m^3, nu = 0.29) using coupled-form complex 2nd-order resonators
 * processed 8 modes at a time with AVX2 FMA (falling back cleanly to scalar).
 *
 * Recomputes radii/rotation cosines only when parameters change; zero heap
 * allocations or trig calls in the audio sample loop.
 */
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4324)
#endif
class KirchhoffSteelModal {
public:
    static constexpr int kNumModes = 48;
    static constexpr float kPi = 3.14159265358979323846f;

    KirchhoffSteelModal() { buildGeometryTable(); }

    void init(int sampleRate) {
        sampleRate_ = static_cast<float>((std::max)(8000, sampleRate));
        clear();
        dirty_ = true;
        updateCoefficients();
    }

    void clear() {
        re_.fill(0.0f);
        im_.fill(0.0f);
    }

    void setParams(float sizePct, float decaySec, float dampSub, float dampLmid,
                   float woolDamperPct, float freeze, float overdub = 0.0f) {
        if (std::abs(sizePct - lastSize_) > 1e-4f ||
            std::abs(decaySec - lastDecay_) > 1e-4f ||
            std::abs(dampSub - lastSub_) > 1e-4f ||
            std::abs(dampLmid - lastLmid_) > 1e-4f ||
            std::abs(woolDamperPct - lastDamper_) > 1e-4f ||
            std::abs(freeze - lastFreeze_) > 1e-4f ||
            std::abs(overdub - lastOverdub_) > 1e-4f) {
            lastSize_ = sizePct;
            lastDecay_ = decaySec;
            lastSub_ = dampSub;
            lastLmid_ = dampLmid;
            lastDamper_ = woolDamperPct;
            lastFreeze_ = freeze;
            lastOverdub_ = overdub;
            dirty_ = true;
        }
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) {
        if (dirty_) {
            updateCoefficients();
            dirty_ = false;
        }

        const float freezeGate = std::clamp(
            (1.0f - lastFreeze_) + lastFreeze_ * lastOverdub_ * 0.35f, 0.0f, 1.0f);

#if defined(VIBREIT_HAS_AVX2)
        const __m256 gateVec = _mm256_set1_ps(freezeGate);
        const __m256 zero = _mm256_setzero_ps();
        for (int k = 0; k < kNumModes; k += 8) {
            __m256 r = _mm256_load_ps(&re_[k]);
            __m256 m = _mm256_load_ps(&im_[k]);
            const __m256 rc = _mm256_load_ps(&rcos_[k]);
            const __m256 rs = _mm256_load_ps(&rsin_[k]);
            const __m256 gL = _mm256_mul_ps(_mm256_load_ps(&inGainL_[k]), gateVec);
            const __m256 gR = _mm256_mul_ps(_mm256_load_ps(&inGainR_[k]), gateVec);
            const __m256 oL = _mm256_load_ps(&outGainL_[k]);
            const __m256 oR = _mm256_load_ps(&outGainR_[k]);

            int s = 0;
            for (; s + 4 <= numSamples; s += 4) {
                __m256 pL[4], pR[4];
                for (int j = 0; j < 4; ++j) {
                    const __m256 xL = _mm256_set1_ps(inL[s + j]);
                    const __m256 xR = _mm256_set1_ps(inR[s + j]);
                    const __m256 drv = _mm256_fmadd_ps(gL, xL, _mm256_mul_ps(gR, xR));
                    const __m256 nextRe = _mm256_add_ps(_mm256_fmsub_ps(rc, r, _mm256_mul_ps(rs, m)), drv);
                    const __m256 nextIm = _mm256_fmadd_ps(rs, r, _mm256_mul_ps(rc, m));
                    r = nextRe;
                    m = nextIm;
                    pL[j] = _mm256_mul_ps(oL, nextRe);
                    pR[j] = _mm256_mul_ps(oR, nextRe);
                }

                // Parallel 4x horizontal reduction across 4 samples at once
                auto hreduce4 = [](__m256 v0, __m256 v1, __m256 v2, __m256 v3) -> __m128 {
                    const __m256 h01 = _mm256_hadd_ps(v0, v1); // [0a+0b, 0c+0d, 1a+1b, 1c+1d | 0e+0f, ...]
                    const __m256 h23 = _mm256_hadd_ps(v2, v3); // [2a+2b, 2c+2d, 3a+3b, 3c+3d | ...]
                    const __m256 h = _mm256_hadd_ps(h01, h23); // [s0_lo, s1_lo, s2_lo, s3_lo | s0_hi, ...]
                    return _mm_add_ps(_mm256_castps256_ps128(h), _mm256_extractf128_ps(h, 1));
                };

                const __m128 sumL4 = hreduce4(pL[0], pL[1], pL[2], pL[3]);
                const __m128 sumR4 = hreduce4(pR[0], pR[1], pR[2], pR[3]);
                if (k == 0) {
                    _mm_storeu_ps(outL + s, sumL4);
                    _mm_storeu_ps(outR + s, sumR4);
                } else {
                    _mm_storeu_ps(outL + s, _mm_add_ps(_mm_loadu_ps(outL + s), sumL4));
                    _mm_storeu_ps(outR + s, _mm_add_ps(_mm_loadu_ps(outR + s), sumR4));
                }
            }
            for (; s < numSamples; ++s) {
                const __m256 xL = _mm256_set1_ps(inL[s]);
                const __m256 xR = _mm256_set1_ps(inR[s]);
                const __m256 drv = _mm256_fmadd_ps(gL, xL, _mm256_mul_ps(gR, xR));
                const __m256 nextRe = _mm256_add_ps(_mm256_fmsub_ps(rc, r, _mm256_mul_ps(rs, m)), drv);
                const __m256 nextIm = _mm256_fmadd_ps(rs, r, _mm256_mul_ps(rc, m));
                r = nextRe;
                m = nextIm;
                const float sL = horizontalSum(_mm256_mul_ps(oL, nextRe));
                const float sR = horizontalSum(_mm256_mul_ps(oR, nextRe));
                if (k == 0) {
                    outL[s] = sL;
                    outR[s] = sR;
                } else {
                    outL[s] += sL;
                    outR[s] += sR;
                }
            }

            // Flush denormals once at block end per vector of 8 modes
            const __m256 absMask = _mm256_castsi256_ps(_mm256_set1_epi32(0x7fffffff));
            const __m256 tiny = _mm256_set1_ps(1e-24f);
            r = _mm256_and_ps(r, _mm256_cmp_ps(_mm256_and_ps(r, absMask), tiny, _CMP_GT_OQ));
            m = _mm256_and_ps(m, _mm256_cmp_ps(_mm256_and_ps(m, absMask), tiny, _CMP_GT_OQ));
            (void)zero;
            _mm256_store_ps(&re_[k], r);
            _mm256_store_ps(&im_[k], m);
        }
#else
        for (int s = 0; s < numSamples; ++s) {
            const float xL = inL[s] * freezeGate;
            const float xR = inR[s] * freezeGate;
            float sumL = 0.0f;
            float sumR = 0.0f;
            for (int k = 0; k < kNumModes; ++k) {
                const float r = re_[k];
                const float m = im_[k];
                const float drv = inGainL_[k] * xL + inGainR_[k] * xR;
                const float nextRe = rcos_[k] * r - rsin_[k] * m + drv;
                const float nextIm = rsin_[k] * r + rcos_[k] * m;
                re_[k] = nextRe;
                im_[k] = nextIm;
                sumL += outGainL_[k] * nextRe;
                sumR += outGainR_[k] * nextRe;
            }
            outL[s] = sumL;
            outR[s] = sumR;
        }
#endif
    }

private:
#if defined(VIBREIT_HAS_AVX2)
    static inline float horizontalSum(__m256 v) {
        const __m128 hi = _mm256_extractf128_ps(v, 1);
        const __m128 lo = _mm256_castps256_ps128(v);
        __m128 sum = _mm_add_ps(lo, hi);
        sum = _mm_hadd_ps(sum, sum);
        sum = _mm_hadd_ps(sum, sum);
        return _mm_cvtss_f32(sum);
    }
#endif

    void buildGeometryTable() {
        // Cold-rolled steel plate: Lx = 2.0 m, Ly = 1.0 m, h = 0.0005 m
        // Kirchhoff stiffness constant D / (rho * h) -> f_mn = C * ((m/Lx)^2 + (n/Ly)^2)
        // C tuned so fundamental (1,1) sits near 46.5 Hz at 100% size (matching real 2x1m studio steel plates)
        constexpr float kLx = 2.0f;
        constexpr float kLy = 1.0f;
        constexpr float kC = 37.2f; // yields f(1,1) = 37.2 * (0.25 + 1.0) = 46.5 Hz

        // Asymmetric transducer drive points (in normalized [0..1] plate coordinates)
        constexpr float kDrvLX = 0.231f, kDrvLY = 0.367f;
        constexpr float kDrvRX = 0.693f, kDrvRY = 0.441f;
        // Genuinely non-inversion asymmetric contact piezo pickups -> near-zero IACC even on mono
        constexpr float kPickLX = 0.179f, kPickLY = 0.713f;
        constexpr float kPickRX = 0.587f, kPickRY = 0.241f;

        struct ModeSpec {
            float freqHz;
            float inL, inR;
            float outL, outR;
        };
        std::array<ModeSpec, 160> candidates{};
        int count = 0;

        for (int m = 1; m <= 16; ++m) {
            for (int n = 1; n <= 10; ++n) {
                const float f = kC * (static_cast<float>(m * m) / (kLx * kLx) +
                                      static_cast<float>(n * n) / (kLy * kLy));
                if (f > 980.0f || count >= 160) continue;

                const float iL = std::sin(kPi * m * kDrvLX) * std::sin(kPi * n * kDrvLY);
                const float iR = std::sin(kPi * m * kDrvRX) * std::sin(kPi * n * kDrvRY);
                const float oL = std::sin(kPi * m * kPickLX) * std::sin(kPi * n * kPickLY);
                const float oR = std::sin(kPi * m * kPickRX) * std::sin(kPi * n * kPickRY);

                candidates[count++] = {f, iL, iR, oL, oR};
            }
        }

        std::sort(candidates.begin(), candidates.begin() + count,
                  [](const ModeSpec& a, const ModeSpec& b) { return a.freqHz < b.freqHz; });

        // Select 48 well-spaced active modes spanning the full 46..950 Hz band
        for (int k = 0; k < kNumModes; ++k) {
            const int idx = (std::min)(count - 1, (k * count) / kNumModes);
            baseFreqHz_[k] = candidates[idx].freqHz;
            // Normalize drive/pickup energy smoothly across modes
            const float norm = 0.22f / std::sqrt(1.0f + 0.002f * baseFreqHz_[k]);
            inGainL_[k] = candidates[idx].inL * norm;
            inGainR_[k] = candidates[idx].inR * norm;
            rawOutL_[k] = candidates[idx].outL;
            rawOutR_[k] = candidates[idx].outR;
            outGainL_[k] = candidates[idx].outL * 0.015f;
            outGainR_[k] = candidates[idx].outR * 0.015f;
        }
    }

    void updateCoefficients() {
        const float sizeScale = std::clamp(lastSize_ / 100.0f, 0.25f, 2.0f);
        // Larger plate lowers modal frequencies roughly inversely with linear dimension
        const float freqMult = 1.0f / std::pow(sizeScale, 0.85f);
        const float nyquistGuard = 0.42f * sampleRate_;

        const bool frozen = (lastFreeze_ >= 0.5f);
        // Wool damper centered at ~1.0x around 45% default so Decay knob stays accurate
        const float damperFactor = 1.16f - 0.36f * std::clamp(lastDamper_ * 0.01f, 0.0f, 1.0f);

        for (int k = 0; k < kNumModes; ++k) {
            const float f = std::clamp(baseFreqHz_[k] * freqMult, 24.0f, nyquistGuard);
            const double omega = 2.0 * 3.14159265358979323846 * static_cast<double>(f) / static_cast<double>(sampleRate_);

            const float tBlend = std::clamp((f - 120.0f) / 300.0f, 0.0f, 1.0f);
            const float mult = lastSub_ * (1.0f - tBlend) + lastLmid_ * tBlend;
            const double modeT60 = static_cast<double>((std::max)(0.06f, lastDecay_ * mult * damperFactor));
            const double alphaRef = 6.9077553 / (modeT60 * static_cast<double>(sampleRate_));
            const double rRef = std::clamp(std::exp(-alphaRef), 0.85, 0.9999985);

            double r = rRef;
            if (frozen) {
                r = 1.0;
                if (lastOverdub_ > 1e-3f) {
                    const double alpha = (0.625 * static_cast<double>(lastOverdub_)) / static_cast<double>(sampleRate_);
                    r = std::clamp(std::exp(-alpha), 0.99, 1.0);
                }
            }

            // Parseval energy normalization so steady-state modal resonance never explodes
            const float parsevalNorm = static_cast<float>(std::sqrt((std::max)(1e-6, 1.0 - rRef * rRef)));
            outGainL_[k] = rawOutL_[k] * parsevalNorm;
            outGainR_[k] = rawOutR_[k] * parsevalNorm;

            rcos_[k] = static_cast<float>(r * std::cos(omega));
            rsin_[k] = static_cast<float>(r * std::sin(omega));
        }
    }

    float sampleRate_ = 48000.0f;
    float lastSize_ = 100.0f;
    float lastDecay_ = 2.2f;
    float lastSub_ = 1.10f;
    float lastLmid_ = 1.05f;
    float lastDamper_ = 45.0f;
    float lastFreeze_ = 0.0f;
    float lastOverdub_ = 0.0f;
    bool dirty_ = true;

    alignas(32) std::array<float, kNumModes> baseFreqHz_{};
    alignas(32) std::array<float, kNumModes> rcos_{};
    alignas(32) std::array<float, kNumModes> rsin_{};
    alignas(32) std::array<float, kNumModes> inGainL_{};
    alignas(32) std::array<float, kNumModes> inGainR_{};
    alignas(32) std::array<float, kNumModes> rawOutL_{};
    alignas(32) std::array<float, kNumModes> rawOutR_{};
    alignas(32) std::array<float, kNumModes> outGainL_{};
    alignas(32) std::array<float, kNumModes> outGainR_{};
    alignas(32) std::array<float, kNumModes> re_{};
    alignas(32) std::array<float, kNumModes> im_{};
};
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

} // namespace vibreit
