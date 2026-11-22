#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2) || defined(__AVX2__)
#define VIBREIT_HAS_SSE2 1
#include <xmmintrin.h>
#include <emmintrin.h>
#endif

#include <sonore/dsp.h>
#include <sonore/pitch.h>
#include <sonore/transport.h>
#include "../stoneridge_dsp.h"

namespace vibreit {

// =============================================================================
// Feature #2 Helper: ISO 9613-1 Atmospheric Acoustics Physics
// =============================================================================
class Iso9613Atmosphere {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    /** Speed of sound in dry/humid air in m/s: c(T) = 331.3 * sqrt(1 + T_C / 273.15). */
    static inline float speedOfSound(float tempC) {
        const float tc = std::clamp(tempC, -20.0f, 55.0f);
        return 331.3f * std::sqrt(1.0f + tc / 273.15f);
    }

    /**
     * Exact ISO 9613-1 (1993) atmospheric absorption attenuation coefficient alpha in dB/m
     * at frequency fHz, temperature tempC (Celsius), relative humidity humidityPct (%),
     * and standard sea-level pressure 101.325 kPa.
     */
    static inline float attenuationDbPerMeter(float fHz, float tempC, float humidityPct) {
        const double T = std::clamp(static_cast<double>(tempC), -20.0, 55.0) + 273.15;
        const double rh = std::clamp(static_cast<double>(humidityPct), 2.0, 100.0);
        const double f = std::clamp(static_cast<double>(fHz), 50.0, 22000.0);
        const double T0 = 293.15;
        const double T01 = 273.16;

        // Saturation vapor pressure ratio (psat / p0) at p = 101.325 kPa (ps/pr = 1.0)
        const double C = -6.8346 * std::pow(T01 / T, 1.261) + 4.6151;
        const double h = rh * std::pow(10.0, C); // molar concentration of water vapor (%)

        // Relaxation frequencies of O2 and N2 (Hz)
        const double frO = 24.0 + 4.04e4 * h * ((0.02 + h) / (0.391 + h));
        const double tRel = T / T0;
        const double frN = std::pow(tRel, -0.5) *
                           (9.0 + 280.0 * h * std::exp(-4.170 * (std::pow(tRel, -1.0 / 3.0) - 1.0)));

        const double f2 = f * f;
        const double alphaClassic = 1.84e-11 * std::sqrt(tRel);
        const double alphaO = 0.01275 * std::exp(-2239.1 / T) / (frO + f2 / frO);
        const double alphaN = 0.1068 * std::exp(-3352.0 / T) / (frN + f2 / frN);
        const double alphaNpPerM = 8.686 * f2 * (alphaClassic + std::pow(tRel, -2.5) * (alphaO + alphaN));
        return static_cast<float>(std::clamp(alphaNpPerM, 0.0, 2.5));
    }

    /**
     * Converts (tempC, humidityPct) into a normalized air cutoff multiplier [0.42 .. 1.18]
     * relative to standard 20 C / 50% RH room air (returns 1.0f at 20 C, 50% RH).
     */
    static inline float airCutoffScale(float tempC, float humidityPct) {
        const float refAlpha = (std::max)(0.005f, attenuationDbPerMeter(8000.0f, 20.0f, 50.0f));
        const float curAlpha = (std::max)(0.005f, attenuationDbPerMeter(8000.0f, tempC, humidityPct));
        const float ratio = refAlpha / curAlpha;
        // Dry desert air or freezing air absorbs highs sharply at 8 kHz (higher alpha -> lower cutoff);
        // warm moderately humid concert air preserves brilliance cleanly.
        return std::clamp(std::pow(ratio, 0.42f), 0.35f, 1.30f);
    }

    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        reset();
    }

    void reset() {
        lpL_ = 0.0f;
        lpR_ = 0.0f;
        coeff_ = 1.0f;
        cachedAirScale_ = 1.0f;
        lastTemp_ = -999.0f;
        lastHum_ = -999.0f;
        lastDist_ = -999.0f;
        lastBaseAirHz_ = -1.0f;
    }

    float airScale() const noexcept { return cachedAirScale_; }

    void update(float tempC, float humidityPct, float distNorm, float baseAirHz) {
        if (std::abs(tempC - lastTemp_) < 0.25f &&
            std::abs(humidityPct - lastHum_) < 0.5f &&
            std::abs(distNorm - lastDist_) < 0.005f &&
            std::abs(baseAirHz - lastBaseAirHz_) < 10.0f) {
            return;
        }
        const bool airEnvChanged = (std::abs(tempC - lastTemp_) >= 0.25f ||
                                    std::abs(humidityPct - lastHum_) >= 0.5f);
        lastTemp_ = tempC;
        lastHum_ = humidityPct;
        lastDist_ = distNorm;
        lastBaseAirHz_ = baseAirHz;

        if (airEnvChanged) {
            cachedAirScale_ = airCutoffScale(tempC, humidityPct);
        }

        // Effective path length scales with listener distance (4m .. 42m)
        const float pathMeters = 4.0f + 38.0f * std::clamp(distNorm, 0.0f, 1.0f);
        const float atten8kDb = attenuationDbPerMeter(8000.0f, tempC, humidityPct) * pathMeters;
        const float atmosFc = std::clamp(baseAirHz * cachedAirScale_ * (1.28f - 0.14f * std::sqrt((std::max)(0.0f, atten8kDb))),
                                         1400.0f, 0.44f * sr_);
        coeff_ = 1.0f - std::exp(-2.0f * kPi * atmosFc / sr_);
    }

    inline void processStereo(float& wL, float& wR) {
        lpL_ = sonore::flushDenormal(lpL_ + coeff_ * (wL - lpL_));
        lpR_ = sonore::flushDenormal(lpR_ + coeff_ * (wR - lpR_));
        wL = lpL_;
        wR = lpR_;
    }

private:
    float sr_ = 48000.0f;
    float coeff_ = 0.7f;
    float cachedAirScale_ = 1.0f;
    float lpL_ = 0.0f, lpR_ = 0.0f;
    float lastTemp_ = -999.0f, lastHum_ = -999.0f, lastDist_ = -999.0f, lastBaseAirHz_ = -1.0f;
};

// =============================================================================
// Feature #1: 4-Band ERB Cortical Clarity Unmasker (Vectorized SSE + Control-Rate)
// =============================================================================
#if defined(VIBREIT_HAS_SSE2)
struct alignas(16) SseSvf4 {
    __m128 a1 = _mm_setzero_ps();
    __m128 a2 = _mm_setzero_ps();
    __m128 a3 = _mm_setzero_ps();
    __m128 kVec = _mm_set1_ps(1.41421356f);
    __m128 twoK = _mm_set1_ps(2.82842712f);
    __m128 ic1 = _mm_setzero_ps();
    __m128 ic2 = _mm_setzero_ps();

    void set(float freq, float q, float sr) {
        const float f = std::clamp(freq, 10.0f, 0.49f * sr);
        const float g = std::tan(3.14159265358979323846f * f / sr);
        const float kv = 1.0f / (std::max)(0.05f, q);
        const float a1v = 1.0f / (1.0f + g * (g + kv));
        const float a2v = g * a1v;
        const float a3v = g * a2v;
        a1 = _mm_set1_ps(a1v);
        a2 = _mm_set1_ps(a2v);
        a3 = _mm_set1_ps(a3v);
        kVec = _mm_set1_ps(kv);
        twoK = _mm_set1_ps(2.0f * kv);
    }

    void reset() {
        ic1 = _mm_setzero_ps();
        ic2 = _mm_setzero_ps();
    }

    inline void tick(__m128 x, __m128& lp, __m128& ap) {
        const __m128 two = _mm_set1_ps(2.0f);
        const __m128 tiny = _mm_set1_ps(1e-24f);
        const __m128 absMask = _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff));
        const __m128 v3 = _mm_sub_ps(x, ic2);
        const __m128 v1 = _mm_add_ps(_mm_mul_ps(a1, ic1), _mm_mul_ps(a2, v3));
        const __m128 v2 = _mm_add_ps(ic2, _mm_add_ps(_mm_mul_ps(a2, ic1), _mm_mul_ps(a3, v3)));
        __m128 n1 = _mm_sub_ps(_mm_mul_ps(two, v1), ic1);
        __m128 n2 = _mm_sub_ps(_mm_mul_ps(two, v2), ic2);
        // FTZ denormal clamp (portable even if host misses MXCSR FTZ)
        n1 = _mm_and_ps(n1, _mm_cmpgt_ps(_mm_and_ps(n1, absMask), tiny));
        n2 = _mm_and_ps(n2, _mm_cmpgt_ps(_mm_and_ps(n2, absMask), tiny));
        ic1 = n1;
        ic2 = n2;
        lp = v2;
        ap = _mm_sub_ps(x, _mm_mul_ps(twoK, v1));
    }

    inline __m128 tickLp(__m128 x) {
        __m128 lp, ap;
        tick(x, lp, ap);
        (void)ap;
        return lp;
    }

    inline __m128 tickAp(__m128 x) {
        __m128 lp, ap;
        tick(x, lp, ap);
        (void)lp;
        return ap;
    }
};
#endif

class CorticalClarityUnmasker {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        constexpr float kCrossovers[3] = {220.0f, 950.0f, 3800.0f};
#if defined(VIBREIT_HAS_SSE2)
        for (int c = 0; c < 3; ++c) {
            const float f = std::clamp(kCrossovers[c], 20.0f, sr_ * 0.45f);
            svf_[c].set(f, 0.70710678f, sr_);
            svf2_[c].set(f, 0.70710678f, sr_);
        }
        comp_[1].set(std::clamp(kCrossovers[1], 20.0f, sr_ * 0.45f), 0.70710678f, sr_); // 950 Hz for b0
        comp_[0].set(std::clamp(kCrossovers[2], 20.0f, sr_ * 0.45f), 0.70710678f, sr_); // 3800 Hz for b0
        comp_[2].set(std::clamp(kCrossovers[2], 20.0f, sr_ * 0.45f), 0.70710678f, sr_); // 3800 Hz for b1
#else
        detSplit_.setSampleRate(sr_);
        wetSplitL_.setSampleRate(sr_);
        wetSplitR_.setSampleRate(sr_);
        for (auto* s : {&detSplit_, &wetSplitL_, &wetSplitR_}) {
            s->setCrossover(0, kCrossovers[0]);
            s->setCrossover(1, kCrossovers[1]);
            s->setCrossover(2, kCrossovers[2]);
        }
#endif
        atkCoeff_ = 1.0f - std::exp(-1.0f / (0.002f * sr_));
        lastReleaseMs_ = -1.0f;
        setReleaseMs(140.0f);
        reset();
    }

    void reset() {
#if defined(VIBREIT_HAS_SSE2)
        for (int c = 0; c < 3; ++c) {
            svf_[c].reset();
            svf2_[c].reset();
            comp_[c].reset();
        }
#else
        detSplit_.reset();
        wetSplitL_.reset();
        wetSplitR_.reset();
#endif
        broadEnv_ = 0.0f;
        for (int b = 0; b < 4; ++b) {
            bandEnv_[b] = 0.0f;
            bandGain_[b] = 1.0f;
            bandTargetGain_[b] = 1.0f;
        }
        ctrlCounter_ = 0;
    }

    void setReleaseMs(float relMs) {
        const float r = std::clamp(relMs, 30.0f, 450.0f);
        if (std::abs(r - lastReleaseMs_) > 0.5f) {
            lastReleaseMs_ = r;
            relCoeff_ = 1.0f - std::exp(-1.0f / (0.001f * r * sr_));
        }
    }

    float processBlock(int n, const float* keyL, const float* keyR,
                       float* wL, float* wR, float duckPct,
                       int mode, float vocalFocusPct, float relMs) {
        const float duckNorm = std::clamp(duckPct * 0.01f, 0.0f, 1.0f);
        if (duckNorm <= 0.002f || n <= 0) {
            if (broadEnv_ > 0.0f || bandGain_[0] < 0.999f || bandGain_[2] < 0.999f) {
                reset();
            }
            return 0.0f;
        }

        setReleaseMs(relMs);
        float maxAttenLin = 1.0f;

        if (mode == 0) {
            // Classic Broadband Ducker
            for (int i = 0; i < n; ++i) {
                const float inMag = (std::max)(std::fabs(keyL[i]), std::fabs(keyR[i]));
                const float c = (inMag > broadEnv_) ? atkCoeff_ : relCoeff_;
                broadEnv_ = sonore::flushDenormal(broadEnv_ + c * (inMag - broadEnv_));
                constexpr float kThresh = 0.032f;
                float grLin = 1.0f;
                if (broadEnv_ > kThresh) {
                    const float excess = (broadEnv_ - kThresh) / (broadEnv_ + 0.12f);
                    const float attenDb = 18.0f * duckNorm * std::clamp(excess * 1.45f, 0.0f, 1.0f);
                    grLin = stoneridge::fastDbToGain(-attenDb);
                    if (grLin < maxAttenLin) maxAttenLin = grLin;
                }
                wL[i] *= grLin;
                wR[i] *= grLin;
            }
            return maxAttenLin < 0.999f ? std::clamp(-sonore::gainToDb(maxAttenLin), 0.0f, 48.0f) : 0.0f;
        }

        // Mode 1: 4-Band ERB Cortical Psychoacoustic Unmasking
        const float vocalNorm = std::clamp(vocalFocusPct * 0.01f, 0.0f, 1.0f);
        const float bandWeights[4] = {
            0.55f,                     // Band 0 (<220 Hz)
            0.85f + 0.25f * vocalNorm, // Band 1 (220..950 Hz)
            0.95f + 1.35f * vocalNorm, // Band 2 (950..3800 Hz)
            0.60f                      // Band 3 (>3800 Hz)
        };
        constexpr float kThresh[4] = {0.028f, 0.022f, 0.014f, 0.012f};

#if defined(VIBREIT_HAS_SSE2)
        const __m128 vAtk = _mm_set1_ps(atkCoeff_);
        const __m128 vRel = _mm_set1_ps(relCoeff_);
        const __m128 vAbsMask = _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff));
        const __m128 vSmoothG = _mm_set1_ps(0.15f);
        __m128 vEnv = _mm_loadu_ps(bandEnv_);
        __m128 vGain = _mm_loadu_ps(bandGain_);
        __m128 vTarget = _mm_loadu_ps(bandTargetGain_);
        __m128 vMinGain = _mm_set1_ps(1.0f);

        for (int i = 0; i < n; ++i) {
            const float kMono = 0.5f * (keyL[i] + keyR[i]);
            const __m128 xIn = _mm_set_ps(0.0f, wR[i], wL[i], kMono);

            // LR4 split at 220 Hz using AP2(x) - LP4(x) = HP4(x)
            __m128 lp0_1, ap0;
            svf_[0].tick(xIn, lp0_1, ap0);
            __m128 b0 = svf2_[0].tickLp(lp0_1);
            const __m128 rem0 = _mm_sub_ps(ap0, b0);

            // LR4 split at 950 Hz + allpass comp[1] on b0
            __m128 lp1_1, ap1;
            svf_[1].tick(rem0, lp1_1, ap1);
            __m128 b1 = svf2_[1].tickLp(lp1_1);
            const __m128 rem1 = _mm_sub_ps(ap1, b1);
            b0 = comp_[1].tickAp(b0);

            // LR4 split at 3800 Hz + allpass comp[0],[2] on b0, b1
            __m128 lp2_1, ap2;
            svf_[2].tick(rem1, lp2_1, ap2);
            __m128 b2 = svf2_[2].tickLp(lp2_1);
            __m128 b3 = _mm_sub_ps(ap2, b2);
            b0 = comp_[0].tickAp(b0);
            b1 = comp_[2].tickAp(b1);

            // Transpose 4x4 in registers:
            //   b0..b3 rows = [det, wL, wR, 0] -> cols become dBands, wLBands, wRBands
            __m128 r0 = b0, r1 = b1, r2 = b2, r3 = b3;
            _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
            const __m128 mag = _mm_and_ps(r0, vAbsMask);
            const __m128 isAtk = _mm_cmpgt_ps(mag, vEnv);
            const __m128 coeff = _mm_or_ps(_mm_and_ps(isAtk, vAtk), _mm_andnot_ps(isAtk, vRel));
            vEnv = _mm_add_ps(vEnv, _mm_mul_ps(coeff, _mm_sub_ps(mag, vEnv)));

            const bool updateGain = (ctrlCounter_ == 0);
            ctrlCounter_ = (ctrlCounter_ + 1) & 7;
            if (updateGain) {
                alignas(16) float ev[4], tg[4];
                _mm_store_ps(ev, vEnv);
                for (int b = 0; b < 4; ++b) {
                    float tGain = 1.0f;
                    if (ev[b] > kThresh[b]) {
                        const float excess = (ev[b] - kThresh[b]) / (ev[b] + 0.09f);
                        const float maxCut = 22.0f * duckNorm * bandWeights[b];
                        const float attenDb = std::clamp(maxCut * excess * 1.6f, 0.0f, 26.0f);
                        tGain = stoneridge::fastDbToGain(-attenDb);
                    }
                    tg[b] = tGain;
                }
                vTarget = _mm_load_ps(tg);
            }
            vGain = _mm_add_ps(vGain, _mm_mul_ps(vSmoothG, _mm_sub_ps(vTarget, vGain)));
            vMinGain = _mm_min_ps(vMinGain, vGain);

            // Sum weighted bands L & R using fast SSE horizontal reduction
            const __m128 mL = _mm_mul_ps(r1, vGain);
            const __m128 mR = _mm_mul_ps(r2, vGain);
            const __m128 sL0 = _mm_add_ps(mL, _mm_movehl_ps(mL, mL));
            const __m128 sL1 = _mm_add_ss(sL0, _mm_shuffle_ps(sL0, sL0, 0x01));
            const __m128 sR0 = _mm_add_ps(mR, _mm_movehl_ps(mR, mR));
            const __m128 sR1 = _mm_add_ss(sR0, _mm_shuffle_ps(sR0, sR0, 0x01));
            wL[i] = _mm_cvtss_f32(sL1);
            wR[i] = _mm_cvtss_f32(sR1);
        }
        vEnv = _mm_and_ps(vEnv, _mm_cmpgt_ps(_mm_and_ps(vEnv, vAbsMask), _mm_set1_ps(1e-24f)));
        _mm_storeu_ps(bandEnv_, vEnv);
        _mm_storeu_ps(bandGain_, vGain);
        _mm_storeu_ps(bandTargetGain_, vTarget);
        alignas(16) float mg[4];
        _mm_store_ps(mg, vMinGain);
        maxAttenLin = (std::min)({mg[0], mg[1], mg[2], mg[3]});
#else
        for (int i = 0; i < n; ++i) {
            const float kMono = 0.5f * (keyL[i] + keyR[i]);
            float dB[4];
            float wetBandsL[4], wetBandsR[4];
            detSplit_.process(kMono, dB);
            wetSplitL_.process(wL[i], wetBandsL);
            wetSplitR_.process(wR[i], wetBandsR);

            const bool updateGain = (ctrlCounter_ == 0);
            ctrlCounter_ = (ctrlCounter_ + 1) & 7;

            float outL = 0.0f;
            float outR = 0.0f;
            for (int b = 0; b < 4; ++b) {
                const float mag = std::fabs(dB[b]);
                const float c = (mag > bandEnv_[b]) ? atkCoeff_ : relCoeff_;
                bandEnv_[b] = sonore::flushDenormal(bandEnv_[b] + c * (mag - bandEnv_[b]));

                if (updateGain) {
                    float targetGain = 1.0f;
                    if (bandEnv_[b] > kThresh[b]) {
                        const float excess = (bandEnv_[b] - kThresh[b]) / (bandEnv_[b] + 0.09f);
                        const float maxCut = 22.0f * duckNorm * bandWeights[b];
                        const float attenDb = std::clamp(maxCut * excess * 1.6f, 0.0f, 26.0f);
                        targetGain = stoneridge::fastDbToGain(-attenDb);
                    }
                    bandTargetGain_[b] = targetGain;
                }
                bandGain_[b] = bandGain_[b] + 0.15f * (bandTargetGain_[b] - bandGain_[b]);
                if (bandGain_[b] < maxAttenLin) maxAttenLin = bandGain_[b];

                outL += wetBandsL[b] * bandGain_[b];
                outR += wetBandsR[b] * bandGain_[b];
            }
            wL[i] = outL;
            wR[i] = outR;
        }
#endif
        return maxAttenLin < 0.999f ? std::clamp(-sonore::gainToDb(maxAttenLin), 0.0f, 48.0f) : 0.0f;
    }

private:
    float sr_ = 48000.0f;
#if defined(VIBREIT_HAS_SSE2)
    SseSvf4 svf_[3];
    SseSvf4 svf2_[3];
    SseSvf4 comp_[3];
#else
    sonore::FourBandCrossover detSplit_, wetSplitL_, wetSplitR_;
#endif
    float atkCoeff_ = 0.01f, relCoeff_ = 0.0002f;
    float lastReleaseMs_ = -1.0f;
    float broadEnv_ = 0.0f;
    float bandEnv_[4]{};
    float bandGain_[4]{1.0f, 1.0f, 1.0f, 1.0f};
    float bandTargetGain_[4]{1.0f, 1.0f, 1.0f, 1.0f};
    int ctrlCounter_ = 0;
};

// =============================================================================
// Feature #3: Split Early ASW / Late LEV Envelopment & Pinna Elevation Sculptor
// =============================================================================
class BinauralEnvelopmentSculptor {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    struct FloatApSection {
        float a1 = 1.0f, a2 = 0.0f, a3 = 0.0f, twoK = 2.82842712f;
        float ic1 = 0.0f, ic2 = 0.0f;
        void set(float freq, float q, float sr) {
            const float f = std::clamp(freq, 10.0f, 0.49f * sr);
            const float g = std::tan(kPi * f / sr);
            const float kv = 1.0f / (std::max)(0.05f, q);
            a1 = 1.0f / (1.0f + g * (g + kv));
            a2 = g * a1;
            a3 = g * a2;
            twoK = 2.0f * kv;
        }
        void reset() { ic1 = ic2 = 0.0f; }
        inline float tick(float x) noexcept {
            const float v3 = x - ic2;
            const float v1 = a1 * ic1 + a2 * v3;
            const float v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0f * v1 - ic1;
            ic2 = 2.0f * v2 - ic2;
            return x - twoK * v1;
        }
    };

    struct FloatPeakBiquad {
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float z1 = 0.0f, z2 = 0.0f;
        void setPeak(float freq, float q, float gainDb, float sr) {
            const float f = std::clamp(freq, 10.0f, 0.49f * sr);
            const float A = std::pow(10.0f, gainDb / 40.0f);
            const float w0 = 2.0f * kPi * f / sr;
            const float alpha = std::sin(w0) / (2.0f * (std::max)(0.05f, q));
            const float cs = std::cos(w0);
            const float a0 = 1.0f + alpha / A;
            const float inv = 1.0f / a0;
            b0 = (1.0f + alpha * A) * inv;
            b1 = (-2.0f * cs) * inv;
            b2 = (1.0f - alpha * A) * inv;
            a1 = b1;
            a2 = (1.0f - alpha / A) * inv;
        }
        void reset() { z1 = z2 = 0.0f; }
        inline float tick(float x) noexcept {
            const float y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }
    };

    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        apL1_.set(430.0f, 0.70710678f, sr_);
        apL2_.set(1850.0f, 0.70710678f, sr_);
        apR1_.set(670.0f, 0.70710678f, sr_);
        apR2_.set(2920.0f, 0.70710678f, sr_);
        lastPinna_ = -1.0f;
        updatePinna(0.0f);
        reset();
    }

    void reset() {
        apL1_.reset(); apL2_.reset();
        apR1_.reset(); apR2_.reset();
        pinnaNotchL_.reset(); pinnaNotchR_.reset();
        pinnaAirL_.reset(); pinnaAirR_.reset();
    }

    void updatePinna(float elevNorm) {
        const float e = std::clamp(elevNorm, 0.0f, 1.0f);
        if (std::abs(e - lastPinna_) <= 0.005f) return;
        lastPinna_ = e;
        if (e > 0.005f) {
            const float f1 = (std::min)(7400.0f, 0.42f * sr_);
            const float f2 = (std::min)(11200.0f, 0.44f * sr_);
            pinnaNotchL_.setPeak(f1, 2.8f, -6.5f * e, sr_);
            pinnaNotchR_.setPeak(f1, 2.8f, -6.5f * e, sr_);
            pinnaAirL_.setPeak(f2, 1.6f, 2.4f * e, sr_);
            pinnaAirR_.setPeak(f2, 1.6f, 2.4f * e, sr_);
        }
    }

    inline void processEarlySample(float& eL, float& eR, float aswWidthScale) {
        if (std::abs(aswWidthScale - 1.0f) <= 0.002f) return;
        const float m = 0.5f * (eL + eR);
        const float s = 0.5f * (eL - eR) * aswWidthScale;
        eL = m + s;
        eR = m - s;
    }

    inline void processLateSample(float& lL, float& lR, float levNorm, float elevNorm) {
        if (levNorm > 0.005f) {
            const float dL = apL2_.tick(apL1_.tick(lL));
            const float dR = apR2_.tick(apR1_.tick(lR));
            const float decL = lL + levNorm * (0.65f * dL - lL);
            const float decR = lR + levNorm * (0.65f * dR - lR);
            const float m = 0.5f * (decL + decR);
            const float s = 0.5f * (decL - decR) * (1.0f + 0.42f * levNorm);
            lL = m + s;
            lR = m - s;
        }
        if (elevNorm > 0.005f) {
            lL = pinnaAirL_.tick(pinnaNotchL_.tick(lL));
            lR = pinnaAirR_.tick(pinnaNotchR_.tick(lR));
        }
    }

    void processLateBlock(int n, float* lL, float* lR, float levNorm, float elevNorm) {
        const bool doLev = (levNorm > 0.005f);
        const bool doPinna = (elevNorm > 0.005f);
        if (!doLev && !doPinna) return;
        if (doPinna) updatePinna(elevNorm);

        if (doLev) {
            const float sideScale = 1.0f + 0.42f * levNorm;
            const float half = 0.5f;
            for (int i = 0; i < n; ++i) {
                const float xL = lL[i], xR = lR[i];
                const float dL = apL2_.tick(apL1_.tick(xL));
                const float dR = apR2_.tick(apR1_.tick(xR));
                const float decL = xL + levNorm * (0.65f * dL - xL);
                const float decR = xR + levNorm * (0.65f * dR - xR);
                const float m = half * (decL + decR);
                const float s = half * (decL - decR) * sideScale;
                lL[i] = m + s;
                lR[i] = m - s;
            }
        }
        if (doPinna) {
            for (int i = 0; i < n; ++i) {
                lL[i] = pinnaAirL_.tick(pinnaNotchL_.tick(lL[i]));
                lR[i] = pinnaAirR_.tick(pinnaNotchR_.tick(lR[i]));
            }
        }
    }

private:
    float sr_ = 48000.0f;
    float lastPinna_ = -1.0f;
    FloatApSection apL1_, apL2_, apR1_, apR2_;
    FloatPeakBiquad pinnaNotchL_, pinnaNotchR_, pinnaAirL_, pinnaAirR_;
};

// =============================================================================
// Feature #5: Pitch-Locked Sympathetic Resonator & Harmonic Shimmer Stage
// =============================================================================
class SympatheticTailResonator {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        decimFactor_ = (std::max)(8, static_cast<int>(std::round(sr_ / 6000.0f)));
        const float decimSr = sr_ / static_cast<float>(decimFactor_);
        const float aaFc = (std::min)(1150.0f, 0.20f * decimSr);
        aaAlpha_ = 1.0f - std::exp(-2.0f * kPi * aaFc / sr_);
        pitchDet_.setSampleRate(decimSr);
        pitchDet_.setRange(65.0f, 880.0f);
        pitchDet_.setThreshold(0.16f);
        detectedHz_ = 0.0f;
        detectedConf_ = 0.0f;
        detectedMidi_ = -1.0f;
        targetRootHz_ = 220.0f;
        lastManualKey_ = -1;
        for (int i = 0; i < 4; ++i) {
            reL_[i] = imL_[i] = 0.0f;
            reR_[i] = imR_[i] = 0.0f;
        }
        retune(220.0f, 0);
        reset();
    }

    void reset() {
        aaY1_ = aaY2_ = 0.0f;
        pitchDet_.reset();
        decimCount_ = 0;
        for (int i = 0; i < 4; ++i) {
            reL_[i] = imL_[i] = 0.0f;
            reR_[i] = imR_[i] = 0.0f;
        }
    }

    void pushDetectorSample(float monoDry, int sympMode, int manualKey, int sympScale) {
        if (sympMode == 0) {
            aaY1_ += aaAlpha_ * (monoDry - aaY1_);
            aaY2_ += aaAlpha_ * (aaY1_ - aaY2_);
            if (++decimCount_ >= decimFactor_) {
                decimCount_ = 0;
                if (pitchDet_.push(aaY2_)) {
                    const float hz = pitchDet_.frequency();
                    const float conf = pitchDet_.confidence();
                    detectedConf_ = conf;
                    if (hz > 55.0f && conf > 0.45f) {
                        detectedHz_ = hz;
                        const float rawMidi = 69.0f + 12.0f * std::log2(hz / 440.0f);
                        const float qMidi = quantizeMidiToScale(rawMidi, manualKey, sympScale);
                        detectedMidi_ = qMidi;
                        float tunedHz = 440.0f * stoneridge::fastPow2((qMidi - 69.0f) * (1.0f / 12.0f));
                        while (tunedHz < 130.0f) tunedHz *= 2.0f;
                        while (tunedHz > 520.0f) tunedHz *= 0.5f;
                        targetRootHz_ = targetRootHz_ + 0.35f * (tunedHz - targetRootHz_);
                        retune(targetRootHz_, sympScale);
                    }
                }
            }
        } else {
            const int clampedKey = std::clamp(manualKey, 0, 11);
            if (clampedKey != lastManualKey_ || sympScale != lastScale_) {
                lastManualKey_ = clampedKey;
                const float midi = 48.0f + static_cast<float>(clampedKey);
                const float hz = 440.0f * std::pow(2.0f, (midi - 69.0f) / 12.0f);
                detectedHz_ = hz;
                detectedConf_ = 1.0f;
                detectedMidi_ = midi;
                targetRootHz_ = hz;
                retune(targetRootHz_, sympScale);
            }
        }
    }

    void pushDetectorBlock(int n, const float* dryL, const float* dryR, int sympMode, int manualKey, int sympScale) {
        if (sympMode != 0) {
            pushDetectorSample(0.0f, sympMode, manualKey, sympScale);
            return;
        }
        float y1 = aaY1_, y2 = aaY2_;
        const float a = aaAlpha_;
        int cnt = decimCount_;
        const int df = decimFactor_;
        for (int i = 0; i < n; ++i) {
            const float m = 0.5f * (dryL[i] + dryR[i]);
            y1 += a * (m - y1);
            y2 += a * (y1 - y2);
            if (++cnt >= df) {
                cnt = 0;
                if (pitchDet_.push(y2)) {
                    const float hz = pitchDet_.frequency();
                    const float conf = pitchDet_.confidence();
                    detectedConf_ = conf;
                    if (hz > 55.0f && conf > 0.45f) {
                        detectedHz_ = hz;
                        const float rawMidi = 69.0f + 12.0f * std::log2(hz / 440.0f);
                        const float qMidi = quantizeMidiToScale(rawMidi, manualKey, sympScale);
                        detectedMidi_ = qMidi;
                        float tunedHz = 440.0f * stoneridge::fastPow2((qMidi - 69.0f) * (1.0f / 12.0f));
                        while (tunedHz < 130.0f) tunedHz *= 2.0f;
                        while (tunedHz > 520.0f) tunedHz *= 0.5f;
                        targetRootHz_ = targetRootHz_ + 0.35f * (tunedHz - targetRootHz_);
                        retune(targetRootHz_, sympScale);
                    }
                }
            }
        }
        aaY1_ = y1;
        aaY2_ = y2;
        decimCount_ = cnt;
    }

    inline void processSample(float& wL, float& wR, float sympNorm) {
        if (sympNorm <= 0.005f) return;
        const float driveL = 0.032f * stoneridge::fastTanh(wL * 0.8f);
        const float driveR = 0.032f * stoneridge::fastTanh(wR * 0.8f);
        float sumL = 0.0f, sumR = 0.0f;
        constexpr float kTapW[4] = {0.36f, 0.28f, 0.22f, 0.18f};
        for (int k = 0; k < 4; ++k) {
            const float nrL = rcos_[k] * reL_[k] - rsin_[k] * imL_[k] + driveL;
            const float niL = rsin_[k] * reL_[k] + rcos_[k] * imL_[k];
            reL_[k] = nrL;
            imL_[k] = niL;

            const float nrR = rcos_[k] * reR_[k] - rsin_[k] * imR_[k] + driveR;
            const float niR = rsin_[k] * reR_[k] + rcos_[k] * imR_[k];
            reR_[k] = nrR;
            imR_[k] = niR;

            const float stereobal = (k & 1) ? 1.12f : 0.88f;
            sumL += nrL * kTapW[k] * stereobal;
            sumR += nrR * kTapW[k] * (2.0f - stereobal);
        }
        wL += sympNorm * 0.55f * stoneridge::fastTanh(sumL);
        wR += sympNorm * 0.55f * stoneridge::fastTanh(sumR);
    }

    void processBlock(int n, float* wL, float* wR, float sympNorm) {
        if (sympNorm <= 0.005f || n <= 0) return;
        const float gain = sympNorm * 0.55f;
#if defined(VIBREIT_HAS_SSE2)
        const __m128 rc = _mm_loadu_ps(rcos_);
        const __m128 rs = _mm_loadu_ps(rsin_);
        __m128 vReL = _mm_loadu_ps(reL_);
        __m128 vImL = _mm_loadu_ps(imL_);
        __m128 vReR = _mm_loadu_ps(reR_);
        __m128 vImR = _mm_loadu_ps(imR_);
        const __m128 tapWL = _mm_set_ps(0.18f * 1.12f, 0.22f * 0.88f, 0.28f * 1.12f, 0.36f * 0.88f);
        const __m128 tapWR = _mm_set_ps(0.18f * 0.88f, 0.22f * 1.12f, 0.28f * 0.88f, 0.36f * 1.12f);

        for (int i = 0; i < n; ++i) {
            const __m128 dL = _mm_set1_ps(0.032f * stoneridge::fastTanh(wL[i] * 0.8f));
            const __m128 dR = _mm_set1_ps(0.032f * stoneridge::fastTanh(wR[i] * 0.8f));

            const __m128 nrL = _mm_add_ps(_mm_sub_ps(_mm_mul_ps(rc, vReL), _mm_mul_ps(rs, vImL)), dL);
            const __m128 niL = _mm_add_ps(_mm_mul_ps(rs, vReL), _mm_mul_ps(rc, vImL));
            vReL = nrL; vImL = niL;

            const __m128 nrR = _mm_add_ps(_mm_sub_ps(_mm_mul_ps(rc, vReR), _mm_mul_ps(rs, vImR)), dR);
            const __m128 niR = _mm_add_ps(_mm_mul_ps(rs, vReR), _mm_mul_ps(rc, vImR));
            vReR = nrR; vImR = niR;

            const __m128 wSumL = _mm_mul_ps(nrL, tapWL);
            const __m128 wSumR = _mm_mul_ps(nrR, tapWR);
            const __m128 sL0 = _mm_add_ps(wSumL, _mm_movehl_ps(wSumL, wSumL));
            const float sumL = _mm_cvtss_f32(_mm_add_ss(sL0, _mm_shuffle_ps(sL0, sL0, 0x01)));
            const __m128 sR0 = _mm_add_ps(wSumR, _mm_movehl_ps(wSumR, wSumR));
            const float sumR = _mm_cvtss_f32(_mm_add_ss(sR0, _mm_shuffle_ps(sR0, sR0, 0x01)));

            wL[i] += gain * stoneridge::fastTanh(sumL);
            wR[i] += gain * stoneridge::fastTanh(sumR);
        }
        _mm_storeu_ps(reL_, vReL);
        _mm_storeu_ps(imL_, vImL);
        _mm_storeu_ps(reR_, vReR);
        _mm_storeu_ps(imR_, vImR);
#else
        for (int i = 0; i < n; ++i) {
            processSample(wL[i], wR[i], sympNorm);
        }
        (void)gain;
#endif
    }

    float detectedHz() const { return detectedHz_; }
    float detectedConfidence() const { return detectedConf_; }
    float detectedNote() const { return detectedMidi_; }

private:
    static float quantizeMidiToScale(float midi, int rootKey, int scaleId) {
        static constexpr int kMajor[7] = {0, 2, 4, 5, 7, 9, 11};
        static constexpr int kMinor[7] = {0, 2, 3, 5, 7, 8, 10};
        static constexpr int kPenta[5] = {0, 2, 4, 7, 9};
        static constexpr int kFifths[2] = {0, 7};
        if (scaleId == 4) return std::round(midi); // Chromatic

        const int* table = kMajor;
        int len = 7;
        if (scaleId == 1) { table = kMinor; len = 7; }
        else if (scaleId == 2) { table = kPenta; len = 5; }
        else if (scaleId == 3) { table = kFifths; len = 2; }

        const float base = std::round(midi);
        float best = base;
        float bestDist = 99.0f;
        for (int cand = -6; cand <= 6; ++cand) {
            const int m = static_cast<int>(base) + cand;
            const int pc = ((m - rootKey) % 12 + 12) % 12;
            bool ok = false;
            for (int j = 0; j < len; ++j) {
                if (table[j] == pc) { ok = true; break; }
            }
            if (ok) {
                const float d = std::fabs(static_cast<float>(m) - midi);
                if (d < bestDist) { bestDist = d; best = static_cast<float>(m); }
            }
        }
        return best;
    }

    void retune(float rootHz, int sympScale) {
        lastScale_ = sympScale;
        const float thirdRatio = (sympScale == 1) ? 1.189207f : 1.259921f; // minor 3rd vs major 3rd
        const float ratios[4] = {1.0f, 1.498307f, 2.0f, thirdRatio};
        const float rVals[4] = {0.9978f, 0.9974f, 0.9970f, 0.9968f};
        for (int k = 0; k < 4; ++k) {
            const float f = std::clamp(rootHz * ratios[k], 60.0f, 0.40f * sr_);
            const double w = 2.0 * kPi * static_cast<double>(f) / static_cast<double>(sr_);
            // Scale pole radius gracefully across sample rates so T60 stays musical
            const double r = std::pow(static_cast<double>(rVals[k]), 48000.0 / static_cast<double>(sr_));
            rcos_[k] = static_cast<float>(r * std::cos(w));
            rsin_[k] = static_cast<float>(r * std::sin(w));
        }
    }

    float sr_ = 48000.0f;
    float aaAlpha_ = 0.14f;
    float aaY1_ = 0.0f, aaY2_ = 0.0f;
    sonore::PitchDetector<256> pitchDet_;
    int decimFactor_ = 8;
    int decimCount_ = 0;
    int lastManualKey_ = -1;
    float targetRootHz_ = 220.0f;
    int lastScale_ = -1;
    float detectedHz_ = 0.0f;
    float detectedConf_ = 0.0f;
    float detectedMidi_ = -1.0f;

    alignas(16) float rcos_[4]{}, rsin_[4]{};
    alignas(16) float reL_[4]{}, imL_[4]{}, reR_[4]{}, imR_[4]{};
};

class HarmonicShimmerStage {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    struct FloatHpSection {
        float a1 = 1.0f, a2 = 0.0f, a3 = 0.0f, k = 1.41421356f;
        float ic1 = 0.0f, ic2 = 0.0f;
        void set(float freq, float q, float sr) {
            const float f = std::clamp(freq, 10.0f, 0.49f * sr);
            const float g = std::tan(kPi * f / sr);
            k = 1.0f / (std::max)(0.05f, q);
            a1 = 1.0f / (1.0f + g * (g + k));
            a2 = g * a1;
            a3 = g * a2;
        }
        void reset() { ic1 = ic2 = 0.0f; }
        inline float tick(float x) noexcept {
            const float v3 = x - ic2;
            const float v1 = a1 * ic1 + a2 * v3;
            const float v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0f * v1 - ic1;
            ic2 = 2.0f * v2 - ic2;
            return x - k * v1 - v2;
        }
    };

    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        const size_t minLen = static_cast<size_t>(std::ceil(0.16f * sr_)) + 16;
        size_t pow2 = 2048;
        while (pow2 < minLen) pow2 <<= 1;
        mask_ = pow2 - 1;
        ringL_.assign(pow2, 0.0f);
        ringR_.assign(pow2, 0.0f);
        windowSamps_ = std::clamp(0.058f * sr_, 256.0f, static_cast<float>(pow2 - 64));
        hpL_.set(260.0f, 0.7071f, sr_);
        hpR_.set(260.0f, 0.7071f, sr_);
        reset();
    }

    void reset() {
        std::fill(ringL_.begin(), ringL_.end(), 0.0f);
        std::fill(ringR_.begin(), ringR_.end(), 0.0f);
        writePos_ = 0;
        phaseA_ = 0.0f;
        phaseB_ = 0.5f;
        hpL_.reset();
        hpR_.reset();
        fbL_ = fbR_ = 0.0f;
    }

    inline void processSample(float& wL, float& wR, float shimmerNorm) {
        if (shimmerNorm <= 0.005f || ringL_.empty()) return;
        processBlock(1, &wL, &wR, shimmerNorm);
    }

    void processBlock(int n, float* wL, float* wR, float shimmerNorm) {
        if (shimmerNorm <= 0.005f || ringL_.empty() || n <= 0) return;

        const float rateStep = 1.0f / windowSamps_;
        const float winHalfSamps = windowSamps_ * 0.50f;
        const float mixG = shimmerNorm * 0.78f;
        const size_t mask = mask_;
        float* rL = ringL_.data();
        float* rR = ringR_.data();
        size_t wp = writePos_;
        float phA = phaseA_, phB = phaseB_;
        float fbL = fbL_, fbR = fbR_;

        for (int i = 0; i < n; ++i) {
            const float inL = hpL_.tick(wL[i] + fbL * 0.34f);
            const float inR = hpR_.tick(wR[i] + fbR * 0.34f);
            rL[wp] = inL;
            rR[wp] = inR;

            phA += rateStep; if (phA >= 1.0f) phA -= 1.0f;
            phB += rateStep; if (phB >= 1.0f) phB -= 1.0f;

            // Compute integer & fractional grain read offsets ONCE for both L and R
            const float fA = static_cast<float>(wp) - (2.0f + (1.0f - phA) * windowSamps_);
            const int iA0 = static_cast<int>(fA + 65536.0f) - 65536;
            const float frA = fA - static_cast<float>(iA0);
            const size_t idxA0 = static_cast<size_t>(iA0) & mask;
            const size_t idxA1 = (idxA0 + 1) & mask;

            const float fB = static_cast<float>(wp) - (2.0f + (1.0f - phB) * windowSamps_);
            const int iB0 = static_cast<int>(fB + 65536.0f) - 65536;
            const float frB = fB - static_cast<float>(iB0);
            const size_t idxB0 = static_cast<size_t>(iB0) & mask;
            const size_t idxB1 = (idxB0 + 1) & mask;

            const float fF = static_cast<float>(wp) - (2.0f + (1.0f - phA) * winHalfSamps);
            const int iF0 = static_cast<int>(fF + 65536.0f) - 65536;
            const float frF = fF - static_cast<float>(iF0);
            const size_t idxF0 = static_cast<size_t>(iF0) & mask;
            const size_t idxF1 = (idxF0 + 1) & mask;

            const float sA = 4.0f * phA * (1.0f - phA);
            const float sinApprox = sA * (0.775f + 0.225f * sA);
            const float winA = sinApprox * sinApprox;
            const float winB = 1.0f - winA;

            const float gAL = rL[idxA0] + frA * (rL[idxA1] - rL[idxA0]);
            const float gBL = rL[idxB0] + frB * (rL[idxB1] - rL[idxB0]);
            const float gFL = rL[idxF0] + frF * (rL[idxF1] - rL[idxF0]);
            const float gAR = rR[idxA0] + frA * (rR[idxA1] - rR[idxA0]);
            const float gBR = rR[idxB0] + frB * (rR[idxB1] - rR[idxB0]);
            const float gFR = rR[idxF0] + frF * (rR[idxF1] - rR[idxF0]);

            const float sL = stoneridge::fastTanh((gAL * winA + gBL * winB) * 0.72f + gFL * winA * 0.24f);
            const float sR = stoneridge::fastTanh((gAR * winA + gBR * winB) * 0.72f + gFR * winA * 0.24f);
            fbL = sL;
            fbR = sR;
            wp = (wp + 1) & mask;

            wL[i] += mixG * sL;
            wR[i] += mixG * sR;
        }
        writePos_ = wp;
        phaseA_ = phA;
        phaseB_ = phB;
        fbL_ = fbL;
        fbR_ = fbR;
    }

private:
    float sr_ = 48000.0f;
    std::vector<float> ringL_, ringR_;
    size_t mask_ = 0;
    size_t writePos_ = 0;
    float windowSamps_ = 2400.0f;
    float phaseA_ = 0.0f;
    float phaseB_ = 0.5f;
    float fbL_ = 0.0f, fbR_ = 0.0f;
    FloatHpSection hpL_, hpR_;
};

// =============================================================================
// Feature #6: Transient/Sustain Splitter & Dynamic Send De-Esser
// =============================================================================
class SendConditioningStage {
public:
    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        deEsDetL_.setSampleRate(sr_); deEsDetR_.setSampleRate(sr_);
        deEsCutL_.setSampleRate(sr_); deEsCutR_.setSampleRate(sr_);
        deEsDetL_.bandpass(std::min(6800.0f, 0.40f * sr_), 1.1f);
        deEsDetR_.bandpass(std::min(6800.0f, 0.40f * sr_), 1.1f);
        deEsCutL_.highShelf(std::min(3800.0f, 0.36f * sr_), 0.7071f, 0.0f);
        deEsCutR_.highShelf(std::min(3800.0f, 0.36f * sr_), 0.7071f, 0.0f);

        fastAtk_ = 1.0f - std::exp(-1.0f / (0.0015f * sr_));
        fastRel_ = 1.0f - std::exp(-1.0f / (0.018f * sr_));
        slowCoeff_ = 1.0f - std::exp(-1.0f / (0.045f * sr_));
        deEsAtk_ = 1.0f - std::exp(-1.0f / (0.0012f * sr_));
        deEsRel_ = 1.0f - std::exp(-1.0f / (0.045f * sr_));
        lastCutDb_ = 0.0f;
        reset();
    }

    void reset() {
        deEsDetL_.reset(); deEsDetR_.reset();
        deEsCutL_.reset(); deEsCutR_.reset();
        fastEnv_ = 0.0f;
        slowEnv_ = 0.0f;
        deEsEnv_ = 0.0f;
        lastCutDb_ = 0.0f;
    }

    void processBlock(int n, float* condL, float* condR,
                      float* erInL, float* erInR,
                      float* lateInL, float* lateInR,
                      float deEssNorm, float transErNorm, float transLateNorm) {
        if (n <= 0) return;
        const bool useDeEss = (deEssNorm > 0.005f);
        const bool useTrans = (std::fabs(transErNorm) > 0.005f || std::fabs(transLateNorm) > 0.005f);

        if (!useDeEss && !useTrans) {
            std::memcpy(erInL, condL, static_cast<size_t>(n) * sizeof(float));
            std::memcpy(erInR, condR, static_cast<size_t>(n) * sizeof(float));
            std::memcpy(lateInL, condL, static_cast<size_t>(n) * sizeof(float));
            std::memcpy(lateInR, condR, static_cast<size_t>(n) * sizeof(float));
            return;
        }

        const float shelfFc = (std::min)(3800.0f, 0.36f * sr_);
        for (int i = 0; i < n; ++i) {
            float xL = condL[i];
            float xR = condR[i];

            if (useDeEss) {
                const float sb = (std::max)(std::fabs(deEsDetL_.process(xL)), std::fabs(deEsDetR_.process(xR)));
                const float dc = (sb > deEsEnv_) ? deEsAtk_ : deEsRel_;
                deEsEnv_ = sonore::flushDenormal(deEsEnv_ + dc * (sb - deEsEnv_));
                if ((i & 7) == 0) {
                    constexpr float kSibThresh = 0.024f;
                    float cutDb = 0.0f;
                    if (deEsEnv_ > kSibThresh) {
                        const float ex = (deEsEnv_ - kSibThresh) / (deEsEnv_ + 0.06f);
                        cutDb = -16.0f * deEssNorm * std::clamp(ex * 1.6f, 0.0f, 1.0f);
                    }
                    if (std::fabs(cutDb - lastCutDb_) > 0.18f) {
                        lastCutDb_ = cutDb;
                        deEsCutL_.highShelf(shelfFc, 0.7071f, cutDb);
                        deEsCutR_.highShelf(shelfFc, 0.7071f, cutDb);
                    }
                }
                xL = deEsCutL_.process(xL);
                xR = deEsCutR_.process(xR);
            }

            if (useTrans) {
                const float mag = (std::max)(std::fabs(xL), std::fabs(xR));
                const float fc = (mag > fastEnv_) ? fastAtk_ : fastRel_;
                fastEnv_ = sonore::flushDenormal(fastEnv_ + fc * (mag - fastEnv_));
                slowEnv_ = sonore::flushDenormal(slowEnv_ + slowCoeff_ * (mag - slowEnv_));
                const float transFrac = std::clamp((fastEnv_ - slowEnv_) / (fastEnv_ + slowEnv_ + 0.015f), 0.0f, 1.0f);
                const float gEr = std::clamp(1.0f + transErNorm * transFrac * 1.25f, 0.05f, 2.0f);
                const float gLate = std::clamp(1.0f + transLateNorm * transFrac * 1.25f, 0.05f, 2.0f);
                erInL[i] = xL * gEr;
                erInR[i] = xR * gEr;
                lateInL[i] = xL * gLate;
                lateInR[i] = xR * gLate;
            } else {
                erInL[i] = lateInL[i] = xL;
                erInR[i] = lateInR[i] = xR;
            }
        }
    }

private:
    float sr_ = 48000.0f;
    sonore::Biquad deEsDetL_, deEsDetR_, deEsCutL_, deEsCutR_;
    float fastAtk_ = 0.01f, fastRel_ = 0.001f, slowCoeff_ = 0.0005f;
    float deEsAtk_ = 0.01f, deEsRel_ = 0.0005f;
    float fastEnv_ = 0.0f, slowEnv_ = 0.0f, deEsEnv_ = 0.0f;
    float lastCutDb_ = 0.0f;
};

// =============================================================================
// Feature #8: Tempo-Locked Tail Envelope Sculptor (Gated / Reverse / Pump / Euclid)
// =============================================================================
class TailEnvelopeSculptor {
public:
    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        smoothCoeff_ = 1.0f - std::exp(-1.0f / (0.006f * sr_));
        gateAtk_ = 1.0f - std::exp(-1.0f / (0.002f * sr_));
        gateRel_ = 1.0f - std::exp(-1.0f / (0.035f * sr_));
        reset();
    }

    void reset() {
        freeBeats_ = 0.0;
        envSm_ = 1.0f;
        gateHoldCounter_ = 0;
        gateEnv_ = 1.0f;
        dryEnv_ = 0.0f;
    }

    inline void processBlock(int n, const float* dryL, const float* dryR,
                             float* wL, float* wR,
                             int tailShape, float amtNorm,
                             const sonore::TransportInfo& transport) {
        if (tailShape <= 0 || amtNorm <= 0.005f || n <= 0) {
            envSm_ = 1.0f;
            return;
        }
        const double bpm = (transport.hasTempo && transport.tempo > 10.0) ? transport.tempo : 120.0;
        const double beatsPerSec = bpm / 60.0;
        const double beatsPerSample = beatsPerSec / static_cast<double>(sr_);
        double curBeat = (transport.isPlaying && transport.hasBeats) ? transport.positionBeats : freeBeats_;
        const int holdSamples = static_cast<int>(0.110f * sr_);

        for (int i = 0; i < n; ++i) {
            const float inMag = (std::max)(std::fabs(dryL[i]), std::fabs(dryR[i]));
            const float c = (inMag > dryEnv_) ? gateAtk_ : gateRel_;
            dryEnv_ = sonore::flushDenormal(dryEnv_ + c * (inMag - dryEnv_));

            float targetEnv = 1.0f;
            const double pBeat = curBeat - std::floor(curBeat);
            const float p = static_cast<float>(pBeat < 0.0 ? pBeat + 1.0 : pBeat);

            switch (tailShape) {
                case 1: { // 80s Gated (classic onset hold then crisp gate cut)
                    if (dryEnv_ > 0.025f) gateHoldCounter_ = holdSamples;
                    else if (gateHoldCounter_ > 0) --gateHoldCounter_;
                    targetEnv = (gateHoldCounter_ > 0) ? 1.0f : 0.04f;
                    break;
                }
                case 2: { // Reverse Bloom (builds quadratically toward beat downbeat)
                    targetEnv = 0.12f + 0.88f * (p * p);
                    break;
                }
                case 3: { // Rhythm Pump (uses shared stoneridge::evalMasterCurve shape 0)
                    targetEnv = stoneridge::evalMasterCurve(0, p, 0.0f, 8, 5, 0, nullptr, false, 0.0f);
                    break;
                }
                case 4: // Euclidean Chop (uses shared stoneridge::evalMasterCurve shape 7)
                default: {
                    targetEnv = stoneridge::evalMasterCurve(7, p, 0.0f, 8, 5, 0, nullptr, false, 0.0f);
                    break;
                }
            }

            const float blended = 1.0f + amtNorm * (targetEnv - 1.0f);
            envSm_ = sonore::flushDenormal(envSm_ + smoothCoeff_ * (blended - envSm_));
            wL[i] *= envSm_;
            wR[i] *= envSm_;

            curBeat += beatsPerSample;
        }
        if (!(transport.isPlaying && transport.hasBeats)) {
            freeBeats_ = curBeat;
        }
    }

private:
    float sr_ = 48000.0f;
    double freeBeats_ = 0.0;
    float smoothCoeff_ = 0.003f;
    float gateAtk_ = 0.01f, gateRel_ = 0.001f;
    float envSm_ = 1.0f;
    float dryEnv_ = 0.0f;
    float gateEnv_ = 1.0f;
    int gateHoldCounter_ = 0;
};

// =============================================================================
// Feature #9: Lock-Free ISO 3382 Acoustic & Correlation Telemetry
// =============================================================================
struct Iso3382Telemetry {
    std::atomic<float> rt60{2.2f};
    std::atomic<float> edt{1.9f};
    std::atomic<float> c80{2.4f};
    std::atomic<float> d50{58.0f};
    std::atomic<float> iacc{0.28f};
    std::atomic<float> stereoCorr{0.28f};
    std::atomic<float> grDb{0.0f};
    std::atomic<float> detectedHz{0.0f};
    std::atomic<float> detectedConf{0.0f};
    std::atomic<float> detectedNote{-1.0f};
};

} // namespace vibreit
