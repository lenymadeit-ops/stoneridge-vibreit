#pragma once

#include <algorithm>
#include <cmath>
#include <vector>

#include <sonore/dsp.h>
#include "TrueStereoErSynthesizer.h"

namespace vibreit {

/**
 * Real-Time Zero-Allocation True-Stereo (LL, LR, RL, RR) Early Reflection Engine.
 *
 * Pre-allocates circular stereo delay lines ONCE in prepare() and crossfades
 * smoothly over 25 ms between two fixed-size TrueStereoTapTable structs whenever
 * room/stage/atmosphere parameters move.
 *
 * Guarantees:
 *  - Strictly ZERO heap allocations in requestIfChanged(), process(), or reset()
 *  - Strictly ZERO background threads or mutexes (100% deterministic across Native & WASM)
 */
class ErRebuildDispatcher {
public:
    ErRebuildDispatcher() = default;
    ~ErRebuildDispatcher() = default;

    ErRebuildDispatcher(const ErRebuildDispatcher&) = delete;
    ErRebuildDispatcher& operator=(const ErRebuildDispatcher&) = delete;

    void prepare(double sampleRate, int /*maxBlockSize*/, const ErSpecKey& initialKey) {
        sampleRate_ = sampleRate > 8000.0 ? sampleRate : 48000.0;

        // 150 ms max ER delay line at any sample rate (power of two for bitmask wrap)
        const size_t minLen = static_cast<size_t>(std::ceil(0.150 * sampleRate_)) + 64;
        size_t pow2 = 2048;
        while (pow2 < minLen) pow2 <<= 1;
        ringMask_ = pow2 - 1;
        ringL_.assign(pow2, 0.0f);
        ringR_.assign(pow2, 0.0f);
        writePos_ = 0;

        xfadeTotal_ = (std::max)(32, static_cast<int>(0.025 * sampleRate_));
        xfadePos_ = xfadeTotal_;

        lastKey_ = initialKey;
        TrueStereoErSynthesizer::buildTapTable(initialKey, sampleRate_, static_cast<int>(pow2 - 8), activeTable_);
        prevTable_ = activeTable_;
        lpL_ = 0.0f;
        lpR_ = 0.0f;
        erCleared_ = false;
    }

    void reset() noexcept {
        std::fill(ringL_.begin(), ringL_.end(), 0.0f);
        std::fill(ringR_.begin(), ringR_.end(), 0.0f);
        writePos_ = 0;
        lpL_ = 0.0f;
        lpR_ = 0.0f;
        xfadePos_ = xfadeTotal_;
    }

    /** [audio-thread, zero-allocation] Recomputes 3D tap table in-place & starts 25 ms crossfade. */
    void requestIfChanged(const ErSpecKey& key) noexcept {
        if (key == lastKey_) return;
        lastKey_ = key;
        prevTable_ = activeTable_;
        TrueStereoErSynthesizer::buildTapTable(
            key, sampleRate_, static_cast<int>(ringMask_ > 16 ? ringMask_ - 8 : 512), activeTable_);
        xfadePos_ = 0;
    }

    /** [audio-thread, zero-allocation] Processes 4-channel True-Stereo Early Reflections. */
    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR, float erGain) noexcept {
        if (erGain <= 0.0005f || numSamples <= 0 || ringL_.empty()) {
            if (!erCleared_) {
                reset();
                erCleared_ = true;
            }
            std::fill(outL, outL + numSamples, 0.0f);
            std::fill(outR, outR + numSamples, 0.0f);
            return;
        }
        erCleared_ = false;

        const size_t mask = ringMask_;
        const float alpha = activeTable_.airLpAlpha;

        for (int i = 0; i < numSamples; ++i) {
            ringL_[writePos_] = inL[i];
            ringR_[writePos_] = inR[i];

            float sumL = 0.0f;
            float sumR = 0.0f;
            for (int k = 0; k < TrueStereoTapTable::kNumTaps; ++k) {
                const float sLL = ringL_[(writePos_ - static_cast<size_t>(activeTable_.delayL_LL[k])) & mask];
                const float sLR = ringL_[(writePos_ - static_cast<size_t>(activeTable_.delayL_LR[k])) & mask];
                const float sRL = ringR_[(writePos_ - static_cast<size_t>(activeTable_.delayR_RL[k])) & mask];
                const float sRR = ringR_[(writePos_ - static_cast<size_t>(activeTable_.delayR_RR[k])) & mask];
                sumL += sLL * activeTable_.gainLL[k] + sRL * activeTable_.gainRL[k];
                sumR += sLR * activeTable_.gainLR[k] + sRR * activeTable_.gainRR[k];
            }

            if (xfadePos_ < xfadeTotal_) {
                float prevL = 0.0f;
                float prevR = 0.0f;
                for (int k = 0; k < TrueStereoTapTable::kNumTaps; ++k) {
                    const float pLL = ringL_[(writePos_ - static_cast<size_t>(prevTable_.delayL_LL[k])) & mask];
                    const float pLR = ringL_[(writePos_ - static_cast<size_t>(prevTable_.delayL_LR[k])) & mask];
                    const float pRL = ringR_[(writePos_ - static_cast<size_t>(prevTable_.delayR_RL[k])) & mask];
                    const float pRR = ringR_[(writePos_ - static_cast<size_t>(prevTable_.delayR_RR[k])) & mask];
                    prevL += pLL * prevTable_.gainLL[k] + pRL * prevTable_.gainRL[k];
                    prevR += pLR * prevTable_.gainLR[k] + pRR * prevTable_.gainRR[k];
                }
                const float t = static_cast<float>(xfadePos_) / static_cast<float>(xfadeTotal_);
                sumL = prevL + t * (sumL - prevL);
                sumR = prevR + t * (sumR - prevR);
                ++xfadePos_;
            }

            lpL_ = sonore::flushDenormal(lpL_ + alpha * (sumL - lpL_));
            lpR_ = sonore::flushDenormal(lpR_ + alpha * (sumR - lpR_));
            outL[i] = lpL_ * erGain;
            outR[i] = lpR_ * erGain;

            writePos_ = (writePos_ + 1) & mask;
        }
    }

    void waitForIdle() noexcept {}

private:
    double sampleRate_ = 48000.0;
    std::vector<float> ringL_, ringR_;
    size_t ringMask_ = 0;
    size_t writePos_ = 0;

    ErSpecKey lastKey_{};
    TrueStereoTapTable activeTable_{};
    TrueStereoTapTable prevTable_{};
    int xfadePos_ = 0;
    int xfadeTotal_ = 1200;
    float lpL_ = 0.0f, lpR_ = 0.0f;
    bool erCleared_ = false;
};

} // namespace vibreit
