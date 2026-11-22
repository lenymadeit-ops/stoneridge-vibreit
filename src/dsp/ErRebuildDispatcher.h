#pragma once

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

#if defined(__AVX2__) || defined(__SSE2__) || defined(_M_X64)
#include <immintrin.h>
#endif

#include <sonore/dsp.h>
#include "TrueStereoErSynthesizer.h"

namespace vibreit {

/**
 * Real-Time Zero-Allocation Vectorized True-Stereo (LL, LR, RL, RR) Early Reflection Engine.
 *
 * Uses a double-mirrored power-of-two circular buffer so all 28 taps read contiguous
 * memory slices without index bitmasking, allowing AVX2/SSE2 FMA tap accumulation.
 */
class ErRebuildDispatcher {
public:
    ErRebuildDispatcher() = default;
    ~ErRebuildDispatcher() = default;

    ErRebuildDispatcher(const ErRebuildDispatcher&) = delete;
    ErRebuildDispatcher& operator=(const ErRebuildDispatcher&) = delete;

    void prepare(double sampleRate, int /*maxBlockSize*/, const ErSpecKey& initialKey) {
        sampleRate_ = sampleRate > 8000.0 ? sampleRate : 48000.0;

        // 150 ms max ER delay line + 512 guard margin (power of two, double-mirrored)
        const size_t minLen = static_cast<size_t>(std::ceil(0.150 * sampleRate_)) + 512;
        size_t pow2 = 2048;
        while (pow2 < minLen) pow2 <<= 1;
        ringLen_ = pow2;
        ringMask_ = pow2 - 1;
        ringL_.assign(pow2 * 2 + 16, 0.0f);
        ringR_.assign(pow2 * 2 + 16, 0.0f);
        writePos_ = 0;

        xfadeTotal_ = (std::max)(32, static_cast<int>(0.025 * sampleRate_));
        xfadePos_ = xfadeTotal_;

        lastKey_ = initialKey;
        const int maxTapDelay = static_cast<int>(pow2 - 512);
        TrueStereoErSynthesizer::buildTapTable(initialKey, sampleRate_, maxTapDelay, activeTable_);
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
        const int maxTapDelay = static_cast<int>(ringLen_ > 512 ? ringLen_ - 512 : 512);
        TrueStereoErSynthesizer::buildTapTable(key, sampleRate_, maxTapDelay, activeTable_);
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
            if (numSamples > 0) {
                std::memset(outL, 0, static_cast<size_t>(numSamples) * sizeof(float));
                std::memset(outR, 0, static_cast<size_t>(numSamples) * sizeof(float));
            }
            return;
        }
        erCleared_ = false;

        int offset = 0;
        while (offset < numSamples) {
            const int chunk = (std::min)(numSamples - offset, kChunkSize);
            processChunk(chunk, inL + offset, inR + offset, outL + offset, outR + offset, erGain);
            offset += chunk;
        }
    }

    void waitForIdle() noexcept {}

private:
    static constexpr int kChunkSize = 256;

    static void accumulateTaps(const TrueStereoTapTable& tbl, int n,
                               const float* rL, const float* rR,
                               size_t writeStart, size_t ringLen, size_t mask,
                               float* sumL, float* sumR) noexcept {
        std::memset(sumL, 0, static_cast<size_t>(n) * sizeof(float));
        std::memset(sumR, 0, static_cast<size_t>(n) * sizeof(float));

        for (int k = 0; k < TrueStereoTapTable::kNumTaps; ++k) {
            const float gLL = tbl.gainLL[k];
            const float gRL = tbl.gainRL[k];
            const float gLR = tbl.gainLR[k];
            const float gRR = tbl.gainRR[k];

            const float* pLL = rL + ((writeStart + ringLen - static_cast<size_t>(tbl.delayL_LL[k])) & mask);
            const float* pLR = rL + ((writeStart + ringLen - static_cast<size_t>(tbl.delayL_LR[k])) & mask);
            const float* pRL = rR + ((writeStart + ringLen - static_cast<size_t>(tbl.delayR_RL[k])) & mask);
            const float* pRR = rR + ((writeStart + ringLen - static_cast<size_t>(tbl.delayR_RR[k])) & mask);

            int i = 0;
#if defined(__AVX2__)
            const __m256 vGLL = _mm256_set1_ps(gLL);
            const __m256 vGRL = _mm256_set1_ps(gRL);
            const __m256 vGLR = _mm256_set1_ps(gLR);
            const __m256 vGRR = _mm256_set1_ps(gRR);
            for (; i + 8 <= n; i += 8) {
                __m256 accL = _mm256_loadu_ps(sumL + i);
                accL = _mm256_fmadd_ps(_mm256_loadu_ps(pLL + i), vGLL, accL);
                accL = _mm256_fmadd_ps(_mm256_loadu_ps(pRL + i), vGRL, accL);
                _mm256_storeu_ps(sumL + i, accL);

                __m256 accR = _mm256_loadu_ps(sumR + i);
                accR = _mm256_fmadd_ps(_mm256_loadu_ps(pLR + i), vGLR, accR);
                accR = _mm256_fmadd_ps(_mm256_loadu_ps(pRR + i), vGRR, accR);
                _mm256_storeu_ps(sumR + i, accR);
            }
#elif defined(__SSE2__) || defined(_M_X64)
            const __m128 vGLL = _mm_set1_ps(gLL);
            const __m128 vGRL = _mm_set1_ps(gRL);
            const __m128 vGLR = _mm_set1_ps(gLR);
            const __m128 vGRR = _mm_set1_ps(gRR);
            for (; i + 4 <= n; i += 4) {
                __m128 accL = _mm_loadu_ps(sumL + i);
                accL = _mm_add_ps(accL, _mm_mul_ps(_mm_loadu_ps(pLL + i), vGLL));
                accL = _mm_add_ps(accL, _mm_mul_ps(_mm_loadu_ps(pRL + i), vGRL));
                _mm_storeu_ps(sumL + i, accL);

                __m128 accR = _mm_loadu_ps(sumR + i);
                accR = _mm_add_ps(accR, _mm_mul_ps(_mm_loadu_ps(pLR + i), vGLR));
                accR = _mm_add_ps(accR, _mm_mul_ps(_mm_loadu_ps(pRR + i), vGRR));
                _mm_storeu_ps(sumR + i, accR);
            }
#endif
            for (; i < n; ++i) {
                sumL[i] += pLL[i] * gLL + pRL[i] * gRL;
                sumR[i] += pLR[i] * gLR + pRR[i] * gRR;
            }
        }
    }

    void processChunk(int n, const float* inL, const float* inR,
                      float* outL, float* outR, float erGain) noexcept {
        float* rL = ringL_.data();
        float* rR = ringR_.data();
        const size_t mask = ringMask_;
        const size_t rLen = ringLen_;
        const size_t writeStart = writePos_;

        // Write mirrored circular buffer entries (guarantees zero wrap inside taps)
        for (int i = 0; i < n; ++i) {
            const size_t w = (writeStart + static_cast<size_t>(i)) & mask;
            const float xL = inL[i];
            const float xR = inR[i];
            rL[w] = xL;
            rL[w + rLen] = xL;
            rR[w] = xR;
            rR[w + rLen] = xR;
        }

        alignas(32) float sumL[kChunkSize];
        alignas(32) float sumR[kChunkSize];
        accumulateTaps(activeTable_, n, rL, rR, writeStart, rLen, mask, sumL, sumR);

        if (xfadePos_ < xfadeTotal_) {
            alignas(32) float prevL[kChunkSize];
            alignas(32) float prevR[kChunkSize];
            accumulateTaps(prevTable_, n, rL, rR, writeStart, rLen, mask, prevL, prevR);
            const float invTotal = 1.0f / static_cast<float>(xfadeTotal_);
            for (int i = 0; i < n; ++i) {
                if (xfadePos_ < xfadeTotal_) {
                    const float t = static_cast<float>(xfadePos_) * invTotal;
                    sumL[i] = prevL[i] + t * (sumL[i] - prevL[i]);
                    sumR[i] = prevR[i] + t * (sumR[i] - prevR[i]);
                    ++xfadePos_;
                }
            }
        }

        const float alpha = activeTable_.airLpAlpha;
        float lpL = lpL_;
        float lpR = lpR_;
        for (int i = 0; i < n; ++i) {
            lpL += alpha * (sumL[i] - lpL);
            lpR += alpha * (sumR[i] - lpR);
            outL[i] = lpL * erGain;
            outR[i] = lpR * erGain;
        }
        lpL_ = sonore::flushDenormal(lpL);
        lpR_ = sonore::flushDenormal(lpR);
        writePos_ = (writeStart + static_cast<size_t>(n)) & mask;
    }

    double sampleRate_ = 48000.0;
    std::vector<float> ringL_, ringR_;
    size_t ringLen_ = 0;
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
