#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <vector>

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
        lastTemp_ = -999.0f;
        lastHum_ = -999.0f;
        lastDist_ = -999.0f;
    }

    void update(float tempC, float humidityPct, float distNorm, float baseAirHz) {
        if (std::abs(tempC - lastTemp_) < 0.25f &&
            std::abs(humidityPct - lastHum_) < 0.5f &&
            std::abs(distNorm - lastDist_) < 0.005f) {
            return;
        }
        lastTemp_ = tempC;
        lastHum_ = humidityPct;
        lastDist_ = distNorm;

        // Effective path length scales with listener distance (4m .. 42m)
        const float pathMeters = 4.0f + 38.0f * std::clamp(distNorm, 0.0f, 1.0f);
        const float atten8kDb = attenuationDbPerMeter(8000.0f, tempC, humidityPct) * pathMeters;
        // Translate extra atmospheric absorption beyond reference (~3 dB) into LPF corner
        const float fcScale = airCutoffScale(tempC, humidityPct);
        const float atmosFc = std::clamp(baseAirHz * fcScale * (1.28f - 0.14f * std::sqrt((std::max)(0.0f, atten8kDb))),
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
    float lpL_ = 0.0f, lpR_ = 0.0f;
    float lastTemp_ = -999.0f, lastHum_ = -999.0f, lastDist_ = -999.0f;
};

// =============================================================================
// Feature #1: 4-Band ERB Cortical Clarity Unmasker
// =============================================================================
class CorticalClarityUnmasker {
public:
    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        detSplit_.setSampleRate(sr_);
        wetSplitL_.setSampleRate(sr_);
        wetSplitR_.setSampleRate(sr_);
        constexpr float kC0 = 220.0f;
        constexpr float kC1 = 950.0f;
        constexpr float kC2 = 3800.0f;
        for (auto* s : {&detSplit_, &wetSplitL_, &wetSplitR_}) {
            s->setCrossover(0, kC0);
            s->setCrossover(1, kC1);
            s->setCrossover(2, kC2);
        }
        atkCoeff_ = 1.0f - std::exp(-1.0f / (0.002f * sr_));
        lastReleaseMs_ = -1.0f;
        setReleaseMs(140.0f);
        reset();
    }

    void reset() {
        detSplit_.reset();
        wetSplitL_.reset();
        wetSplitR_.reset();
        broadEnv_ = 0.0f;
        for (int b = 0; b < 4; ++b) {
            bandEnv_[b] = 0.0f;
            bandGain_[b] = 1.0f;
        }
    }

    void setReleaseMs(float relMs) {
        const float r = std::clamp(relMs, 30.0f, 450.0f);
        if (std::abs(r - lastReleaseMs_) > 0.5f) {
            lastReleaseMs_ = r;
            relCoeff_ = 1.0f - std::exp(-1.0f / (0.001f * r * sr_));
        }
    }

    /**
     * Unmasks key signal (dry or external sidechain) out of wet reverb (wL, wR).
     * Returns peak gain reduction in dB across all active bands.
     */
    float processBlock(int n, const float* keyL, const float* keyR,
                       float* wL, float* wR, float duckPct,
                       int mode, float vocalFocusPct, float relMs) {
        const float duckNorm = std::clamp(duckPct * 0.01f, 0.0f, 1.0f);
        if (duckNorm <= 0.002f || n <= 0) {
            broadEnv_ = 0.0f;
            for (int b = 0; b < 4; ++b) {
                bandEnv_[b] = 0.0f;
                bandGain_[b] = 1.0f;
            }
            return 0.0f;
        }

        setReleaseMs(relMs);
        float maxAttenLin = 1.0f;

        if (mode == 0) {
            // Classic Broadband Ducker (ultra-low CPU fallback)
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
            0.55f,                     // Band 0 (<220 Hz): gentle warmth preservation
            0.85f + 0.25f * vocalNorm, // Band 1 (220..950 Hz): body/chest unmasking
            0.95f + 1.35f * vocalNorm, // Band 2 (950..3800 Hz): Vocal Formant / presence zone
            0.60f                      // Band 3 (>3800 Hz): natural shimmer air
        };
        const float thresh[4] = {0.028f, 0.022f, 0.014f, 0.012f};

        for (int i = 0; i < n; ++i) {
            const float kMono = 0.5f * (keyL[i] + keyR[i]);
            float kd[4]{}, wl[4]{}, wr[4]{};
            detSplit_.process(kMono, kd);
            wetSplitL_.process(wL[i], wl);
            wetSplitR_.process(wR[i], wr);

            float sumL = 0.0f;
            float sumR = 0.0f;
            for (int b = 0; b < 4; ++b) {
                const float mag = std::fabs(kd[b]);
                const float c = (mag > bandEnv_[b]) ? atkCoeff_ : relCoeff_;
                bandEnv_[b] = sonore::flushDenormal(bandEnv_[b] + c * (mag - bandEnv_[b]));

                float targetG = 1.0f;
                if (bandEnv_[b] > thresh[b]) {
                    const float ex = (bandEnv_[b] - thresh[b]) / (bandEnv_[b] + 0.08f);
                    const float attenDb = std::clamp(16.0f * duckNorm * bandWeights[b] * ex * 1.55f, 0.0f, 22.0f);
                    targetG = stoneridge::fastDbToGain(-attenDb);
                }
                bandGain_[b] += 0.15f * (targetG - bandGain_[b]);
                if (bandGain_[b] < maxAttenLin) maxAttenLin = bandGain_[b];

                sumL += wl[b] * bandGain_[b];
                sumR += wr[b] * bandGain_[b];
            }
            wL[i] = sumL;
            wR[i] = sumR;
        }
        return maxAttenLin < 0.999f ? std::clamp(-sonore::gainToDb(maxAttenLin), 0.0f, 48.0f) : 0.0f;
    }

private:
    float sr_ = 48000.0f;
    sonore::MultibandSplitter<4> detSplit_;
    sonore::MultibandSplitter<4> wetSplitL_, wetSplitR_;
    float atkCoeff_ = 0.01f;
    float relCoeff_ = 0.0005f;
    float lastReleaseMs_ = -1.0f;
    float broadEnv_ = 0.0f;
    float bandEnv_[4]{};
    float bandGain_[4]{1.0f, 1.0f, 1.0f, 1.0f};
};

// =============================================================================
// Feature #3: Split Early ASW / Late LEV Envelopment & Pinna Elevation Sculptor
// =============================================================================
class BinauralEnvelopmentSculptor {
public:
    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        apL1_.setSampleRate(sr_); apL2_.setSampleRate(sr_);
        apR1_.setSampleRate(sr_); apR2_.setSampleRate(sr_);
        apL1_.allpass(430.0f, 0.70710678f);
        apL2_.allpass(1850.0f, 0.70710678f);
        apR1_.allpass(670.0f, 0.70710678f);
        apR2_.allpass(2920.0f, 0.70710678f);

        pinnaNotchL_.setSampleRate(sr_); pinnaNotchR_.setSampleRate(sr_);
        pinnaAirL_.setSampleRate(sr_); pinnaAirR_.setSampleRate(sr_);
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
            // Classic 7.4 kHz pinna concha dip + 11.2 kHz overhead air ridge
            pinnaNotchL_.peak(std::min(7400.0f, 0.42f * sr_), 2.8f, -6.5f * e);
            pinnaNotchR_.peak(std::min(7400.0f, 0.42f * sr_), 2.8f, -6.5f * e);
            pinnaAirL_.peak(std::min(11200.0f, 0.44f * sr_), 1.6f, 2.4f * e);
            pinnaAirR_.peak(std::min(11200.0f, 0.44f * sr_), 1.6f, 2.4f * e);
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
            const float dL = apL2_.process(apL1_.process(lL));
            const float dR = apR2_.process(apR1_.process(lR));
            // Decorrelate lateral channels smoothly + subtle M/S side wraparound boost
            const float decL = lL + levNorm * (0.65f * dL - lL);
            const float decR = lR + levNorm * (0.65f * dR - lR);
            const float m = 0.5f * (decL + decR);
            const float s = 0.5f * (decL - decR) * (1.0f + 0.42f * levNorm);
            lL = m + s;
            lR = m - s;
        }
        if (elevNorm > 0.005f) {
            updatePinna(elevNorm);
            lL = pinnaAirL_.process(pinnaNotchL_.process(lL));
            lR = pinnaAirR_.process(pinnaNotchR_.process(lR));
        }
    }

private:
    float sr_ = 48000.0f;
    float lastPinna_ = -1.0f;
    sonore::SvfSection apL1_, apL2_, apR1_, apR2_;
    sonore::Biquad pinnaNotchL_, pinnaNotchR_, pinnaAirL_, pinnaAirR_;
};

// =============================================================================
// Feature #5: Pitch-Locked Sympathetic Resonator & Harmonic Shimmer Stage
// =============================================================================
class SympatheticTailResonator {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        pitchDet_.setSampleRate(sr_);
        pitchDet_.setRange(65.0f, 880.0f);
        pitchDet_.setThreshold(0.16f);
        detectedHz_ = 0.0f;
        detectedConf_ = 0.0f;
        detectedMidi_ = -1.0f;
        targetRootHz_ = 220.0f;
        for (int i = 0; i < 4; ++i) {
            reL_[i] = imL_[i] = 0.0f;
            reR_[i] = imR_[i] = 0.0f;
        }
        retune(220.0f, 0);
        reset();
    }

    void reset() {
        pitchDet_.reset();
        for (int i = 0; i < 4; ++i) {
            reL_[i] = imL_[i] = 0.0f;
            reR_[i] = imR_[i] = 0.0f;
        }
    }

    void pushDetectorSample(float monoDry, int sympMode, int manualKey, int sympScale) {
        if (sympMode == 0) {
            if (pitchDet_.push(monoDry)) {
                const float hz = pitchDet_.frequency();
                const float conf = pitchDet_.confidence();
                detectedConf_ = conf;
                if (hz > 55.0f && conf > 0.45f) {
                    detectedHz_ = hz;
                    const float rawMidi = 69.0f + 12.0f * std::log2(hz / 440.0f);
                    const float qMidi = quantizeMidiToScale(rawMidi, manualKey, sympScale);
                    detectedMidi_ = qMidi;
                    float tunedHz = 440.0f * std::pow(2.0f, (qMidi - 69.0f) / 12.0f);
                    while (tunedHz < 130.0f) tunedHz *= 2.0f;
                    while (tunedHz > 520.0f) tunedHz *= 0.5f;
                    targetRootHz_ = targetRootHz_ + 0.35f * (tunedHz - targetRootHz_);
                    retune(targetRootHz_, sympScale);
                }
            }
        } else {
            // Manual root key (C4 = MIDI 60 .. B4 = MIDI 71, dropped an octave to C3..B3 for rich tail body)
            const float midi = 48.0f + static_cast<float>(std::clamp(manualKey, 0, 11));
            const float hz = 440.0f * std::pow(2.0f, (midi - 69.0f) / 12.0f);
            detectedHz_ = hz;
            detectedConf_ = 1.0f;
            detectedMidi_ = midi;
            if (std::abs(hz - targetRootHz_) > 0.25f || sympScale != lastScale_) {
                targetRootHz_ = hz;
                retune(targetRootHz_, sympScale);
            }
        }
    }

    inline void processSample(float& wL, float& wR, float sympNorm) {
        if (sympNorm <= 0.005f) return;
        const float driveL = 0.032f * std::tanh(wL * 0.8f);
        const float driveR = 0.032f * std::tanh(wR * 0.8f);
        float sumL = 0.0f, sumR = 0.0f;
        // 4 coupled-form harmonic resonators: Root, P5 (or b3), Octave, Scale 3rd
        constexpr float kTapW[4] = {0.36f, 0.28f, 0.22f, 0.18f};
        for (int k = 0; k < 4; ++k) {
            const float nrL = rcos_[k] * reL_[k] - rsin_[k] * imL_[k] + driveL;
            const float niL = rsin_[k] * reL_[k] + rcos_[k] * imL_[k];
            reL_[k] = sonore::flushDenormal(nrL);
            imL_[k] = sonore::flushDenormal(niL);

            const float nrR = rcos_[k] * reR_[k] - rsin_[k] * imR_[k] + driveR;
            const float niR = rsin_[k] * reR_[k] + rcos_[k] * imR_[k];
            reR_[k] = sonore::flushDenormal(nrR);
            imR_[k] = sonore::flushDenormal(niR);

            // Slight stereo harmonic stagger for spacious chord bloom
            const float stereobal = (k & 1) ? 1.12f : 0.88f;
            sumL += nrL * kTapW[k] * stereobal;
            sumR += nrR * kTapW[k] * (2.0f - stereobal);
        }
        const float wetSympL = std::tanh(sumL);
        const float wetSympR = std::tanh(sumR);
        wL += sympNorm * 0.55f * wetSympL;
        wR += sympNorm * 0.55f * wetSympR;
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
    sonore::PitchDetector<2048> pitchDet_;
    float targetRootHz_ = 220.0f;
    int lastScale_ = -1;
    float detectedHz_ = 0.0f;
    float detectedConf_ = 0.0f;
    float detectedMidi_ = -1.0f;

    float rcos_[4]{}, rsin_[4]{};
    float reL_[4]{}, imL_[4]{}, reR_[4]{}, imR_[4]{};
};

class HarmonicShimmerStage {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    void prepare(float sampleRate) {
        sr_ = sampleRate > 8000.0f ? sampleRate : 48000.0f;
        const size_t minLen = static_cast<size_t>(std::ceil(0.16f * sr_)) + 16;
        size_t pow2 = 2048;
        while (pow2 < minLen) pow2 <<= 1;
        mask_ = pow2 - 1;
        ringL_.assign(pow2, 0.0f);
        ringR_.assign(pow2, 0.0f);
        windowSamps_ = std::clamp(0.058f * sr_, 256.0f, static_cast<float>(pow2 - 64));
        hpL_.setSampleRate(sr_); hpR_.setSampleRate(sr_);
        hpL_.highpass(260.0f, 0.7071f);
        hpR_.highpass(260.0f, 0.7071f);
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

        // Safe capped shimmer input (post-HPF so sub never accumulates)
        const float inL = hpL_.process(wL + fbL_ * 0.34f);
        const float inR = hpR_.process(wR + fbR_ * 0.34f);
        ringL_[writePos_] = inL;
        ringR_[writePos_] = inR;

        // Dual overlap-add grains pitched +12 semitones (speed ratio 2.0 => pointer moves +1.0 relative to write)
        const float rateStep = 1.0f / windowSamps_;
        phaseA_ += rateStep; if (phaseA_ >= 1.0f) phaseA_ -= 1.0f;
        phaseB_ += rateStep; if (phaseB_ >= 1.0f) phaseB_ -= 1.0f;

        auto readInterp = [&](const std::vector<float>& buf, float delaySamps) -> float {
            const float fPos = static_cast<float>(writePos_) - delaySamps;
            const int i0 = static_cast<int>(std::floor(fPos));
            const float frac = fPos - static_cast<float>(i0);
            const size_t idx0 = static_cast<size_t>(i0) & mask_;
            const size_t idx1 = (idx0 + 1) & mask_;
            return buf[idx0] * (1.0f - frac) + buf[idx1] * frac;
        };

        // +12 st octave grains: as phase rises 0..1, read delay shrinks (window -> 2)
        const float dA = 2.0f + (1.0f - phaseA_) * windowSamps_;
        const float dB = 2.0f + (1.0f - phaseB_) * windowSamps_;
        const float winA = 0.5f * (1.0f - std::cos(2.0f * kPi * phaseA_));
        const float winB = 0.5f * (1.0f - std::cos(2.0f * kPi * phaseB_));

        const float octL = readInterp(ringL_, dA) * winA + readInterp(ringL_, dB) * winB;
        const float octR = readInterp(ringR_, dA) * winA + readInterp(ringR_, dB) * winB;

        // Subtle +7 st fifth harmonic overtone via slower grain read (0.4983x rate)
        const float dF = 2.0f + (1.0f - phaseA_) * (windowSamps_ * 0.50f);
        const float fifthL = readInterp(ringL_, dF) * winA;
        const float fifthR = readInterp(ringR_, dF) * winA;

        const float sL = std::tanh(octL * 0.72f + fifthL * 0.24f);
        const float sR = std::tanh(octR * 0.72f + fifthR * 0.24f);
        fbL_ = sonore::flushDenormal(sL);
        fbR_ = sonore::flushDenormal(sR);

        writePos_ = (writePos_ + 1) & mask_;

        wL += shimmerNorm * 0.78f * sL;
        wR += shimmerNorm * 0.78f * sR;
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
    sonore::SvfSection hpL_, hpR_;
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
        const bool useDeEss = (deEssNorm > 0.005f);
        const bool useTrans = (std::fabs(transErNorm) > 0.005f || std::fabs(transLateNorm) > 0.005f);

        for (int i = 0; i < n; ++i) {
            float xL = condL[i];
            float xR = condR[i];

            if (useDeEss) {
                const float sb = (std::max)(std::fabs(deEsDetL_.process(xL)), std::fabs(deEsDetR_.process(xR)));
                const float dc = (sb > deEsEnv_) ? deEsAtk_ : deEsRel_;
                deEsEnv_ = sonore::flushDenormal(deEsEnv_ + dc * (sb - deEsEnv_));
                constexpr float kSibThresh = 0.024f;
                float cutDb = 0.0f;
                if (deEsEnv_ > kSibThresh) {
                    const float ex = (deEsEnv_ - kSibThresh) / (deEsEnv_ + 0.06f);
                    cutDb = -16.0f * deEssNorm * std::clamp(ex * 1.6f, 0.0f, 1.0f);
                }
                if (std::fabs(cutDb - lastCutDb_) > 0.15f) {
                    lastCutDb_ = cutDb;
                    const float fc = std::min(3800.0f, 0.36f * sr_);
                    deEsCutL_.highShelf(fc, 0.7071f, cutDb);
                    deEsCutR_.highShelf(fc, 0.7071f, cutDb);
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
