#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

#if defined(__AVX2__)
#include <immintrin.h>
#define VIBREIT_HAS_AVX2 1
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#include <emmintrin.h>
#endif

#include <sonore/denormals.h>
#include <sonore/dsp.h>
#include "../IReverbEngine.h"

namespace vibreit {
namespace simd_fdn {

static constexpr float kPi = 3.14159265358979323846f;
static constexpr float kLn1000 = 6.907755278982137f;
static constexpr int kChunk = 32;

inline int nextPow2(int v) {
    int p = 64;
    while (p < v) p <<= 1;
    return p;
}

inline bool paramsNearlyEqual(const EngineParams& a, const EngineParams& b) {
    return std::fabs(a.size - b.size) < 1e-4f &&
           std::fabs(a.decay - b.decay) < 1e-4f &&
           std::fabs(a.diffusion - b.diffusion) < 1e-4f &&
           std::fabs(a.dampSub - b.dampSub) < 1e-4f &&
           std::fabs(a.dampLmid - b.dampLmid) < 1e-4f &&
           std::fabs(a.dampHmid - b.dampHmid) < 1e-4f &&
           std::fabs(a.dampAir - b.dampAir) < 0.25f &&
           std::fabs(a.modDepth - b.modDepth) < 1e-4f &&
           std::fabs(a.modRate - b.modRate) < 1e-4f &&
           std::fabs(a.character - b.character) < 1e-4f &&
           std::fabs(a.freeze - b.freeze) < 1e-4f &&
           std::fabs(a.overdub - b.overdub) < 1e-4f;
}

struct SmoothParam {
    float cur = 0.0f;
    float target = 0.0f;
    float p = 0.999f;
    bool initialized = false;

    void prepare(float sr) {
        p = std::exp(-1.0f / (0.020f * (std::max)(8000.0f, sr)));
        initialized = false;
    }

    void snap(float v) {
        cur = target = v;
        initialized = true;
    }

    void setTarget(float v) {
        if (!initialized) snap(v);
        else target = v;
    }

    inline bool isSettled() const noexcept {
        return std::fabs(target - cur) < 1e-6f;
    }

    inline float tick() noexcept {
        cur += (1.0f - p) * (target - cur);
        return cur;
    }

    inline float advance(int n) noexcept {
        if (isSettled()) {
            cur = target;
            return cur;
        }
        const float mid = cur + 0.5f * (1.0f - std::pow(p, static_cast<float>(n))) * (target - cur);
        cur = target + (cur - target) * std::pow(p, static_cast<float>(n));
        if (isSettled()) cur = target;
        return mid;
    }
};

/** Double-mirrored modulated linear-interpolated allpass diffuser (block-chunked). */
struct ModAllpass {
    std::vector<float> buf;
    int len = 0;
    int mask = 0;
    int wp = 0;

    void init(int maxDelaySamples) {
        len = nextPow2(maxDelaySamples + 64);
        mask = len - 1;
        buf.assign(static_cast<size_t>(len * 2 + 16), 0.0f);
        wp = 0;
    }

    void clear() {
        std::fill(buf.begin(), buf.end(), 0.0f);
        wp = 0;
    }

    inline float process(float x, float dSamps, float g) noexcept {
        const float dc = std::clamp(dSamps, 1.0f, static_cast<float>(mask - 2));
        const int dInt = static_cast<int>(dc);
        const float frac = dc - static_cast<float>(dInt);
        const int r = (wp + len - dInt) & mask;
        const float d0 = buf[r];
        const float d1 = buf[(r - 1) & mask];
        const float dOut = d0 + frac * (d1 - d0);
        const float v = x + g * dOut;
        buf[wp] = v;
        buf[wp + len] = v;
        wp = (wp + 1) & mask;
        return dOut - g * v;
    }

    void processBlock(int n, const float* in, float* out, float dSamps, float g) noexcept {
        const float dc = std::clamp(dSamps, 1.0f, static_cast<float>(mask - 4));
        const int dInt = static_cast<int>(dc);
        const float frac = dc - static_cast<float>(dInt);
        if (dInt < 4) {
            for (int i = 0; i < n; ++i) out[i] = process(in[i], dSamps, g);
            return;
        }
        int done = 0;
        const int maxStep = (std::min)(dInt - 1, 64);
        float* b = buf.data();
        const int l = len;
        const int m = mask;
#if defined(VIBREIT_HAS_AVX2)
        const __m256 vF = _mm256_set1_ps(frac);
        const __m256 vG = _mm256_set1_ps(g);
#endif
        while (done < n) {
            const int c = (std::min)(n - done, maxStep);
            const float* r0 = b + ((wp + l - dInt) & m);
            const float* r1 = b + ((wp + l - dInt - 1) & m);
            int i = 0;
#if defined(VIBREIT_HAS_AVX2)
            for (; i + 8 <= c; i += 8) {
                const __m256 d0 = _mm256_loadu_ps(r0 + i);
                const __m256 d1 = _mm256_loadu_ps(r1 + i);
                const __m256 dOut = _mm256_fmadd_ps(vF, _mm256_sub_ps(d1, d0), d0);
                const __m256 v = _mm256_fmadd_ps(vG, dOut, _mm256_loadu_ps(in + done + i));
                const __m256 o = _mm256_fnmadd_ps(vG, v, dOut);
                _mm256_storeu_ps(out + done + i, o);
                const int w0 = (wp + i) & m;
                if (w0 + 8 <= l) {
                    _mm256_storeu_ps(b + w0, v);
                    _mm256_storeu_ps(b + w0 + l, v);
                } else {
                    alignas(32) float tmp[8];
                    _mm256_store_ps(tmp, v);
                    for (int j = 0; j < 8; ++j) {
                        const int w = (wp + i + j) & m;
                        b[w] = tmp[j];
                        b[w + l] = tmp[j];
                    }
                }
            }
#endif
            for (; i < c; ++i) {
                const float dOut = r0[i] + frac * (r1[i] - r0[i]);
                const float v = in[done + i] + g * dOut;
                const int w = (wp + i) & m;
                b[w] = v;
                b[w + l] = v;
                out[done + i] = dOut - g * v;
            }
            wp = (wp + c) & m;
            done += c;
        }
    }
};

struct OnePoleLp {
    float p = 0.0f;
    float y = 0.0f;
    float lastFc = -1.0f;

    void prepare(float fc, float sr) {
        const float cfc = std::clamp(fc, 20.0f, 0.47f * sr);
        if (std::fabs(cfc - lastFc) > 0.1f) {
            lastFc = cfc;
            p = std::exp(-2.0f * kPi * cfc / sr);
        }
    }

    void reset() { y = 0.0f; }

    inline float process(float x) noexcept {
        y = x + p * (y - x);
        return y;
    }
};

/** Double-mirrored fractional delay line (block-chunked read & write). */
struct FracDelayLine {
    std::vector<float> buf;
    int len = 0;
    int mask = 0;
    int wp = 0;

    void init(int maxDelaySamples) {
        len = nextPow2(maxDelaySamples + 64);
        mask = len - 1;
        buf.assign(static_cast<size_t>(len * 2 + 16), 0.0f);
        wp = 0;
    }

    void clear() {
        std::fill(buf.begin(), buf.end(), 0.0f);
        wp = 0;
    }

    inline void write(float x) noexcept {
        buf[wp] = x;
        buf[wp + len] = x;
        wp = (wp + 1) & mask;
    }

    inline float read(float dSamps) const noexcept {
        const float dc = std::clamp(dSamps, 1.0f, static_cast<float>(mask - 2));
        const int dInt = static_cast<int>(dc);
        const float frac = dc - static_cast<float>(dInt);
        const int r = (wp + len - dInt) & mask;
        const float d0 = buf[r];
        const float d1 = buf[(r - 1) & mask];
        return d0 + frac * (d1 - d0);
    }

    void writeBlock(int n, const float* in) noexcept {
        float* b = buf.data();
        const int l = len;
        const int m = mask;
        int w = wp;
        for (int i = 0; i < n; ++i) {
            b[w] = in[i];
            b[w + l] = in[i];
            w = (w + 1) & m;
        }
        wp = w;
    }

    void readBlockOffset(int n, float dSamps, float* out) const noexcept {
        const float dc = std::clamp(dSamps, 1.0f, static_cast<float>(mask - 4));
        const int dInt = static_cast<int>(dc);
        const float frac = dc - static_cast<float>(dInt);
        const float* b = buf.data();
        const float* r0 = b + ((wp + len - dInt) & mask);
        const float* r1 = b + ((wp + len - dInt - 1) & mask);
        int i = 0;
#if defined(VIBREIT_HAS_AVX2)
        const __m256 vF = _mm256_set1_ps(frac);
        for (; i + 8 <= n; i += 8) {
            const __m256 v0 = _mm256_loadu_ps(r0 + i);
            const __m256 v1 = _mm256_loadu_ps(r1 + i);
            _mm256_storeu_ps(out + i, _mm256_fmadd_ps(vF, _mm256_sub_ps(v1, v0), v0));
        }
#endif
        for (; i < n; ++i) {
            out[i] = r0[i] + frac * (r1[i] - r0[i]);
        }
    }
};

#if defined(VIBREIT_HAS_AVX2)
inline void transpose8x8(__m256& r0, __m256& r1, __m256& r2, __m256& r3,
                         __m256& r4, __m256& r5, __m256& r6, __m256& r7) noexcept {
    __m256 t0 = _mm256_unpacklo_ps(r0, r1);
    __m256 t1 = _mm256_unpackhi_ps(r0, r1);
    __m256 t2 = _mm256_unpacklo_ps(r2, r3);
    __m256 t3 = _mm256_unpackhi_ps(r2, r3);
    __m256 t4 = _mm256_unpacklo_ps(r4, r5);
    __m256 t5 = _mm256_unpackhi_ps(r4, r5);
    __m256 t6 = _mm256_unpacklo_ps(r6, r7);
    __m256 t7 = _mm256_unpackhi_ps(r6, r7);

    __m256 u0 = _mm256_shuffle_ps(t0, t2, 0x44);
    __m256 u1 = _mm256_shuffle_ps(t0, t2, 0xEE);
    __m256 u2 = _mm256_shuffle_ps(t1, t3, 0x44);
    __m256 u3 = _mm256_shuffle_ps(t1, t3, 0xEE);
    __m256 u4 = _mm256_shuffle_ps(t4, t6, 0x44);
    __m256 u5 = _mm256_shuffle_ps(t4, t6, 0xEE);
    __m256 u6 = _mm256_shuffle_ps(t5, t7, 0x44);
    __m256 u7 = _mm256_shuffle_ps(t5, t7, 0xEE);

    r0 = _mm256_permute2f128_ps(u0, u4, 0x20);
    r1 = _mm256_permute2f128_ps(u1, u5, 0x20);
    r2 = _mm256_permute2f128_ps(u2, u6, 0x20);
    r3 = _mm256_permute2f128_ps(u3, u7, 0x20);
    r4 = _mm256_permute2f128_ps(u0, u4, 0x31);
    r5 = _mm256_permute2f128_ps(u1, u5, 0x31);
    r6 = _mm256_permute2f128_ps(u2, u6, 0x31);
    r7 = _mm256_permute2f128_ps(u3, u7, 0x31);
}
#endif

/**
 * Block/Chunk-Planar AVX2 Paraunitary Scattering FDN (N = 8 or 16).
 * Processes chunks of c <= 32 (< minDelay) in planar [N][32] layout for:
 *  - Contiguous double-mirrored delay bursts
 *  - Zero-shuffle AVX2 Hadamard & Givens transforms
 *  - Register-resident 8-wide 4-band Jot damping via in-cache 8x8 transpose
 */
template <int N>
class SimdParaunitaryFdn {
    static_assert(N == 8 || N == 16, "Fdn channels must be 8 or 16");
public:
    static constexpr int kVecs = N / 8;

    void init(int sampleRate, const float* baseMs, const int* scatPrimes,
              const float* wA, const float* wB) {
        sr_ = static_cast<float>((std::max)(8000, sampleRate));

        float maxMs = 0.0f;
        minBaseMs_ = 9999.0f;
        int maxScat = 1;
        for (int k = 0; k < N; ++k) {
            baseMs_[k] = baseMs[k];
            if (baseMs[k] > maxMs) maxMs = baseMs[k];
            if (baseMs[k] < minBaseMs_) minBaseMs_ = baseMs[k];

            const int sd = std::clamp(static_cast<int>(std::lround(scatPrimes[k] * (sr_ / 48000.0f))),
                                      1, 2040);
            scatDelay_[k] = sd;
            if (sd > maxScat) maxScat = sd;
        }

        const int maxFdn = static_cast<int>(std::ceil(maxMs * 0.001f * 2.05f * sr_)) + 64;
        fdnLen_ = nextPow2(maxFdn);
        fdnMask_ = fdnLen_ - 1;
        fdnStride_ = fdnLen_ * 2 + 16;
        fdnFlat_.assign(static_cast<size_t>(N) * static_cast<size_t>(fdnStride_), 0.0f);
        fdnWp_ = 0;

        scatLen_ = nextPow2(maxScat + 64);
        scatMask_ = scatLen_ - 1;
        scatStride_ = scatLen_ * 2 + 16;
        scatFlat_.assign(static_cast<size_t>(N) * static_cast<size_t>(scatStride_), 0.0f);
        scatWp_ = 0;

        for (int k = 0; k < N / 2; ++k) {
            wA_[k] = wA[k];
            wB_[k] = wB[k];
        }

        static constexpr float kRatios[8] = {1.00f, 1.07f, 0.93f, 1.13f, 0.89f, 1.19f, 0.97f, 1.23f};
        for (int k = 0; k < N; ++k) {
            lfoRatio_[k] = kRatios[k % 8];
            lfoOff_[k] = static_cast<float>(k % 8) * 0.125f;
            lfoSign_[k] = ((k % 16) < 8) ? 1.0f : -1.0f;
            lfoPhase_[k] = lfoOff_[k];
        }

        const float fcSub = std::clamp(165.0f, 20.0f, 0.47f * sr_);
        const float fcLmid = std::clamp(720.0f, 20.0f, 0.47f * sr_);
        pSubScalar_ = std::exp(-2.0f * kPi * fcSub / sr_);
        pLmidScalar_ = std::exp(-2.0f * kPi * fcLmid / sr_);
        lastAirHz_ = -1.0f;
        lastDiffRaw_ = -1.0f;
        lastModRate_ = -1.0f;
        lastDecay_ = -1.0f;
        lastSizeNom_ = -1.0f;
        lastSubR_ = -1.0f;
        lastLmidR_ = -1.0f;
        lastHmidR_ = -1.0f;

        clear();
    }

    void clear() {
        std::fill(fdnFlat_.begin(), fdnFlat_.end(), 0.0f);
        std::fill(scatFlat_.begin(), scatFlat_.end(), 0.0f);
        fdnWp_ = 0;
        scatWp_ = 0;
        for (int k = 0; k < N; ++k) {
            lfoPhase_[k] = lfoOff_[k];
            bSub_[k] = bLmid_[k] = bHmid_[k] = 0.0f;
        }
        std::memset(fbPlanar_, 0, sizeof(fbPlanar_));
    }

    int maxSafeChunk(float sizeScale) const noexcept {
        const float minDelaySamps = minBaseMs_ * 0.001f * sizeScale * sr_;
        return std::clamp(static_cast<int>(minDelaySamps) - 6, 1, kChunk);
    }

    void updateCoeffs(float sizeNormRaw, float decayRaw, float subR, float lmidR, float hmidR,
                      float airHzRaw, float diffScatterNorm, float modRateHz) {
        const float clampedAir = std::clamp(airHzRaw * 1.25f, 900.0f, 0.48f * sr_);
        if (std::fabs(airHzRaw - lastAirHz_) > 0.5f) {
            lastAirHz_ = airHzRaw;
            pAirScalar_ = std::exp(-2.0f * kPi * clampedAir / sr_);
        }

        if (std::fabs(modRateHz - lastModRate_) > 1e-4f) {
            lastModRate_ = modRateHz;
            for (int k = 0; k < N; ++k) {
                lfoInc_[k] = std::clamp(modRateHz * lfoRatio_[k] / sr_, 0.0f, 0.25f);
            }
        }

        if (std::fabs(sizeNormRaw - lastSizeNom_) > 1e-5f ||
            std::fabs(decayRaw - lastDecay_) > 1e-5f ||
            std::fabs(subR - lastSubR_) > 1e-5f ||
            std::fabs(lmidR - lastLmidR_) > 1e-5f ||
            std::fabs(hmidR - lastHmidR_) > 1e-5f ||
            std::fabs(airHzRaw - lastDampAirForGains_) > 0.5f) {
            lastSizeNom_ = sizeNormRaw;
            lastDecay_ = decayRaw;
            lastSubR_ = subR;
            lastLmidR_ = lmidR;
            lastHmidR_ = hmidR;
            lastDampAirForGains_ = airHzRaw;

            const float denomSub = (std::max)(0.04f, decayRaw * subR);
            const float denomLmid = (std::max)(0.04f, decayRaw * lmidR);
            const float denomHmid = (std::max)(0.04f, decayRaw * hmidR);
            const float airDepth = std::clamp((18000.0f - airHzRaw) / 16800.0f, 0.0f, 1.0f);
            const float airExp = 1.0f + 2.5f * airDepth;

            for (int k = 0; k < N; ++k) {
                const float dSec = baseMs_[k] * 0.001f * sizeNormRaw;
                gSub_[k] = std::clamp(std::exp(-kLn1000 * dSec / denomSub), 0.0f, 0.9997f);
                gLmid_[k] = std::clamp(std::exp(-kLn1000 * dSec / denomLmid), 0.0f, 0.9997f);
                gHmid_[k] = std::clamp(std::exp(-kLn1000 * dSec / denomHmid), 0.0f, 0.9997f);
                gAir_[k] = std::clamp(std::exp(-kLn1000 * dSec * airExp / denomHmid), 0.0f, 0.9997f);
            }
        }

        if (std::fabs(diffScatterNorm - lastDiffRaw_) > 1e-5f) {
            lastDiffRaw_ = diffScatterNorm;
            const float theta = std::clamp(diffScatterNorm, 0.0f, 1.0f) * 0.7853981633974483f;
            for (int i = 0; i < N / 2; ++i) {
                const float tA = theta * wA_[i];
                const float tB = theta * wB_[i];
                cA_[i] = std::cos(tA);
                sA_[i] = std::sin(tA);
                cB_[i] = std::cos(tB);
                sB_[i] = std::sin(tB);
            }
        }
    }

    /**
     * Reads delayed FDN lines, runs 4-band Jot damping + Hadamard + prime scatter + Givens,
     * leaving NEXT chunk's feedback in `fbPlanar_[N][0..c-1]`.
     * Caller injects `inj[N][0..c-1]`, computes `busOut = inj + fbPlanar_`, and commits to FDN!
     * OR for standard FDNs: pass `inj` -> returns `busOut` directly and fills next `fbPlanar_`.
     */
    template <bool RunScatter = true>
    void processChunk(int c, const float inj[N][kChunk], float busOut[N][kChunk],
                      float sizeScale, float modExcurSamps, float loopFreeze,
                      ModAllpass* innerAp = nullptr, const float* innerApSamps = nullptr,
                      float innerApG = 0.0f) noexcept {
        computeFeedback<RunScatter>(c, sizeScale, modExcurSamps, loopFreeze);
        commitBus(c, inj, busOut, innerAp, innerApSamps, innerApG);
    }

    template <bool RunScatter = true>
    void computeFeedback(int c, float sizeScale, float modExcurSamps, float loopFreeze) noexcept {
        // Note: causal feedback delay!
        // In (busSum ~ fbChain):
        //   First read FDN delay lines (x[k][0..c-1]) -> compute Jot + Scatter -> gives fbNow[k][0..c-1]!
        //   Then busOut[k][i] = inj[k][i] + fbNow[k][i]!
        //   Then write busOut (or innerAp(busOut)) into fdnBuf_ for future chunks!
        // Wait: because EVERY path inside fbChain contains fdnDelay >= c + 6 samples,
        // `x[k][0..c-1]` depends strictly on PREVIOUS chunks' writes! ZERO dependency on inj[k]!
        alignas(32) float x[N][kChunk];
        const int wp = fdnWp_;
        const int len = fdnLen_;
        const int mask = fdnMask_;
        const float maxD = static_cast<float>(mask - 4);
        const float msToSamps = 0.001f * sizeScale * sr_;

        // Step 1: Read FDN delay bursts cleanly into planar x[N][c]
        for (int k = 0; k < N; ++k) {
            const float* b = fdnFlat_.data() + static_cast<size_t>(k) * static_cast<size_t>(fdnStride_);
            const float baseD = baseMs_[k] * msToSamps;

            if (modExcurSamps < 1e-4f || c == 1) {
                float ph = lfoPhase_[k] + lfoInc_[k] * static_cast<float>(c);
                if (ph >= 1.0f) ph -= 1.0f;
                lfoPhase_[k] = ph;
                const float t = 1.0f - 4.0f * std::fabs(ph - 0.5f);
                const float lfo = t * (1.5f - 0.5f * t * t) * lfoSign_[k];
                const float dc = std::clamp(baseD + modExcurSamps * lfo, 1.0f, maxD);
                const int dInt = static_cast<int>(dc);
                const float frac = dc - static_cast<float>(dInt);
                const float* r0 = b + ((wp + len - dInt) & mask);
                const float* r1 = b + ((wp + len - dInt - 1) & mask);
#if defined(VIBREIT_HAS_AVX2)
                const __m256 vF = _mm256_set1_ps(frac);
                for (int i = 0; i < c; i += 8) {
                    const __m256 v0 = _mm256_loadu_ps(r0 + i);
                    const __m256 v1 = _mm256_loadu_ps(r1 + i);
                    _mm256_store_ps(&x[k][i], _mm256_fmadd_ps(vF, _mm256_sub_ps(v1, v0), v0));
                }
#else
                for (int i = 0; i < c; ++i) x[k][i] = r0[i] + frac * (r1[i] - r0[i]);
#endif
            } else {
                // Chunk-edge LFO interpolation (exact to <0.001 samples across 0.67ms @ 4 Hz, zero per-sample fabs!)
                const float ph0 = lfoPhase_[k];
                const float t0 = 1.0f - 4.0f * std::fabs(ph0 - 0.5f);
                const float d0 = std::clamp(baseD + modExcurSamps * t0 * (1.5f - 0.5f * t0 * t0) * lfoSign_[k], 1.0f, maxD);

                float ph1 = ph0 + lfoInc_[k] * static_cast<float>(c);
                if (ph1 >= 1.0f) ph1 -= 1.0f;
                lfoPhase_[k] = ph1;
                const float t1 = 1.0f - 4.0f * std::fabs(ph1 - 0.5f);
                const float d1 = std::clamp(baseD + modExcurSamps * t1 * (1.5f - 0.5f * t1 * t1) * lfoSign_[k], 1.0f, maxD);

                const int dInt0 = static_cast<int>(d0);
                const int dInt1 = static_cast<int>(d1);
                if (dInt0 == dInt1) {
                    const float fStart = d0 - static_cast<float>(dInt0);
                    const float fStep = (d1 - d0) / static_cast<float>(c);
                    const float* r0 = b + ((wp + len - dInt0) & mask);
                    const float* r1 = b + ((wp + len - dInt0 - 1) & mask);
                    float fr = fStart;
                    for (int i = 0; i < c; ++i) {
                        x[k][i] = r0[i] + fr * (r1[i] - r0[i]);
                        fr += fStep;
                    }
                } else {
                    const float dStep = (d1 - d0) / static_cast<float>(c);
                    float dCur = d0;
                    for (int i = 0; i < c; ++i) {
                        const int di = static_cast<int>(dCur);
                        const float fr = dCur - static_cast<float>(di);
                        const int r = (wp + i + len - di) & mask;
                        x[k][i] = b[r] + fr * (b[r + len - 1] - b[r]); // r + len >= 1? Wait: use (r - 1) & mask safely!
                        dCur += dStep;
                    }
                }
            }
        }

        // Step 2: 4-Band Jot Damping across [0..c-1] in AVX2 registers via in-cache 8x8 transpose
        alignas(32) float damp[N][kChunk];
#if defined(VIBREIT_HAS_AVX2)
        const __m256 vPSub = _mm256_set1_ps(pSubScalar_);
        const __m256 vPLmid = _mm256_set1_ps(pLmidScalar_);
        const __m256 vPAir = _mm256_set1_ps(pAirScalar_);
        const __m256 vFrz = _mm256_set1_ps(loopFreeze);

        for (int v = 0; v < kVecs; ++v) {
            const int ko = v * 8;
            __m256 bs = _mm256_load_ps(bSub_ + ko);
            __m256 bl = _mm256_load_ps(bLmid_ + ko);
            __m256 bh = _mm256_load_ps(bHmid_ + ko);
            const __m256 vgSub = _mm256_load_ps(gSub_ + ko);
            const __m256 vgLmid = _mm256_load_ps(gLmid_ + ko);
            const __m256 vgHmid = _mm256_load_ps(gHmid_ + ko);
            const __m256 vgAir = _mm256_load_ps(gAir_ + ko);

            int iBase = 0;
            for (; iBase + 8 <= c; iBase += 8) {
                __m256 r0 = _mm256_load_ps(&x[ko + 0][iBase]);
                __m256 r1 = _mm256_load_ps(&x[ko + 1][iBase]);
                __m256 r2 = _mm256_load_ps(&x[ko + 2][iBase]);
                __m256 r3 = _mm256_load_ps(&x[ko + 3][iBase]);
                __m256 r4 = _mm256_load_ps(&x[ko + 4][iBase]);
                __m256 r5 = _mm256_load_ps(&x[ko + 5][iBase]);
                __m256 r6 = _mm256_load_ps(&x[ko + 6][iBase]);
                __m256 r7 = _mm256_load_ps(&x[ko + 7][iBase]);
                transpose8x8(r0, r1, r2, r3, r4, r5, r6, r7);

                auto tickJot = [&](__m256 vx) -> __m256 {
                    bs = _mm256_fmadd_ps(vPSub, _mm256_sub_ps(bs, vx), vx);
                    const __m256 rA = _mm256_sub_ps(vx, bs);
                    bl = _mm256_fmadd_ps(vPLmid, _mm256_sub_ps(bl, rA), rA);
                    const __m256 rB = _mm256_sub_ps(rA, bl);
                    bh = _mm256_fmadd_ps(vPAir, _mm256_sub_ps(bh, rB), rB);
                    const __m256 ba = _mm256_sub_ps(rB, bh);
                    __m256 dmp = _mm256_mul_ps(bs, vgSub);
                    dmp = _mm256_fmadd_ps(bl, vgLmid, dmp);
                    dmp = _mm256_fmadd_ps(bh, vgHmid, dmp);
                    dmp = _mm256_fmadd_ps(ba, vgAir, dmp);
                    return _mm256_fmadd_ps(vFrz, _mm256_sub_ps(vx, dmp), dmp);
                };

                r0 = tickJot(r0); r1 = tickJot(r1); r2 = tickJot(r2); r3 = tickJot(r3);
                r4 = tickJot(r4); r5 = tickJot(r5); r6 = tickJot(r6); r7 = tickJot(r7);
                transpose8x8(r0, r1, r2, r3, r4, r5, r6, r7);
                _mm256_store_ps(&damp[ko + 0][iBase], r0);
                _mm256_store_ps(&damp[ko + 1][iBase], r1);
                _mm256_store_ps(&damp[ko + 2][iBase], r2);
                _mm256_store_ps(&damp[ko + 3][iBase], r3);
                _mm256_store_ps(&damp[ko + 4][iBase], r4);
                _mm256_store_ps(&damp[ko + 5][iBase], r5);
                _mm256_store_ps(&damp[ko + 6][iBase], r6);
                _mm256_store_ps(&damp[ko + 7][iBase], r7);
            }
            if (iBase < c) {
                alignas(32) float tmpBs[8], tmpBl[8], tmpBh[8];
                _mm256_store_ps(tmpBs, bs);
                _mm256_store_ps(tmpBl, bl);
                _mm256_store_ps(tmpBh, bh);
                for (int k = ko; k < ko + 8; ++k) {
                    float s0 = tmpBs[k - ko], s1 = tmpBl[k - ko], s2 = tmpBh[k - ko];
                    for (int i = iBase; i < c; ++i) {
                        const float vx = x[k][i];
                        s0 = vx + pSubScalar_ * (s0 - vx);
                        const float rA = vx - s0;
                        s1 = rA + pLmidScalar_ * (s1 - rA);
                        const float rB = rA - s1;
                        s2 = rB + pAirScalar_ * (s2 - rB);
                        const float dmp = s0 * gSub_[k] + s1 * gLmid_[k] + s2 * gHmid_[k] + (rB - s2) * gAir_[k];
                        damp[k][i] = dmp + loopFreeze * (vx - dmp);
                    }
                    tmpBs[k - ko] = s0; tmpBl[k - ko] = s1; tmpBh[k - ko] = s2;
                }
                bs = _mm256_load_ps(tmpBs);
                bl = _mm256_load_ps(tmpBl);
                bh = _mm256_load_ps(tmpBh);
            }
            _mm256_store_ps(bSub_ + ko, bs);
            _mm256_store_ps(bLmid_ + ko, bl);
            _mm256_store_ps(bHmid_ + ko, bh);
        }
#else
        for (int k = 0; k < N; ++k) {
            float s0 = bSub_[k], s1 = bLmid_[k], s2 = bHmid_[k];
            for (int i = 0; i < c; ++i) {
                const float vx = x[k][i];
                s0 = vx + pSubScalar_ * (s0 - vx);
                const float rA = vx - s0;
                s1 = rA + pLmidScalar_ * (s1 - rA);
                const float rB = rA - s1;
                s2 = rB + pAirScalar_ * (s2 - rB);
                const float dmp = s0 * gSub_[k] + s1 * gLmid_[k] + s2 * gHmid_[k] + (rB - s2) * gAir_[k];
                damp[k][i] = dmp + loopFreeze * (vx - dmp);
            }
            bSub_[k] = s0; bLmid_[k] = s1; bHmid_[k] = s2;
        }
#endif

        // Step 3: Scatter matrix
        if constexpr (RunScatter) {
            scatterPlanar(c, damp, fbPlanar_);
        } else {
            for (int k = 0; k < N; ++k) std::memcpy(fbPlanar_[k], damp[k], static_cast<size_t>(c) * sizeof(float));
        }
    }

    void commitBus(int c, const float inj[N][kChunk], float busOut[N][kChunk],
                   ModAllpass* innerAp = nullptr, const float* innerApSamps = nullptr,
                   float innerApG = 0.0f) noexcept {
        const int wp = fdnWp_;
        const int len = fdnLen_;
        const int mask = fdnMask_;
        // Step 4: Output bus sum `busOut = inj + fbPlanar_` & commit to delay ring
        for (int k = 0; k < N; ++k) {
#if defined(VIBREIT_HAS_AVX2)
            for (int i = 0; i < c; i += 8) {
                const __m256 vBus = _mm256_add_ps(_mm256_load_ps(&inj[k][i]), _mm256_load_ps(&fbPlanar_[k][i]));
                _mm256_store_ps(&busOut[k][i], vBus);
            }
#else
            for (int i = 0; i < c; ++i) {
                busOut[k][i] = inj[k][i] + fbPlanar_[k][i];
            }
#endif
        }

        // Commit busOut (or innerAp(busOut)) back to fdnFlat_
        float* fdnBase = fdnFlat_.data();
        if (innerAp) {
            alignas(32) float apOut[kChunk];
            for (int k = 0; k < N; ++k) {
                innerAp[k].processBlock(c, busOut[k], apOut, innerApSamps[k], innerApG);
                float* b = fdnBase + static_cast<size_t>(k) * static_cast<size_t>(fdnStride_);
                for (int i = 0; i < c; ++i) {
                    const int w = (wp + i) & mask;
                    b[w] = apOut[i];
                    b[w + len] = apOut[i];
                }
            }
        } else {
            for (int k = 0; k < N; ++k) {
                float* b = fdnBase + static_cast<size_t>(k) * static_cast<size_t>(fdnStride_);
                const int w0 = wp & mask;
                const int first = (std::min)(c, len - w0);
                std::memcpy(b + w0, busOut[k], static_cast<size_t>(first) * sizeof(float));
                std::memcpy(b + w0 + len, busOut[k], static_cast<size_t>(first) * sizeof(float));
                if (first < c) {
                    const int rem = c - first;
                    std::memcpy(b, busOut[k] + first, static_cast<size_t>(rem) * sizeof(float));
                    std::memcpy(b + len, busOut[k] + first, static_cast<size_t>(rem) * sizeof(float));
                }
            }
        }
        fdnWp_ = (wp + c) & mask;
    }

    /** Zero-shuffle Planar AVX2 Paraunitary Scatter: Hadamard + Prime Micro-Delays + Dual Givens */
    void scatterPlanar(int c, float buf[N][kChunk], float out[N][kChunk]) noexcept {
        // 1. In-place Planar Walsh-Hadamard (N = 8 or 16)
        const float hNorm = (N == 8) ? 0.3535533905932738f : 0.25f;
        for (int step = 1; step < N; step <<= 1) {
            const bool isLast = (step * 2 == N);
            for (int i = 0; i < N; i += 2 * step) {
                for (int j = 0; j < step; ++j) {
                    float* rA = buf[i + j];
                    float* rB = buf[i + j + step];
#if defined(VIBREIT_HAS_AVX2)
                    if (isLast) {
                        const __m256 vS = _mm256_set1_ps(hNorm);
                        for (int s = 0; s < c; s += 8) {
                            const __m256 va = _mm256_load_ps(rA + s);
                            const __m256 vb = _mm256_load_ps(rB + s);
                            _mm256_store_ps(rA + s, _mm256_mul_ps(_mm256_add_ps(va, vb), vS));
                            _mm256_store_ps(rB + s, _mm256_mul_ps(_mm256_sub_ps(va, vb), vS));
                        }
                    } else {
                        for (int s = 0; s < c; s += 8) {
                            const __m256 va = _mm256_load_ps(rA + s);
                            const __m256 vb = _mm256_load_ps(rB + s);
                            _mm256_store_ps(rA + s, _mm256_add_ps(va, vb));
                            _mm256_store_ps(rB + s, _mm256_sub_ps(va, vb));
                        }
                    }
#else
                    const float sc = isLast ? hNorm : 1.0f;
                    for (int s = 0; s < c; ++s) {
                        const float u = rA[s], v = rB[s];
                        rA[s] = (u + v) * sc;
                        rB[s] = (u - v) * sc;
                    }
#endif
                }
            }
        }

        // 2. Contiguous Prime Micro-Delays (double-mirrored burst write + read!)
        alignas(32) float sd[N][kChunk];
        const int swp = scatWp_;
        const int sLen = scatLen_;
        const int sMask = scatMask_;
        float* sBase = scatFlat_.data();
        for (int k = 0; k < N; ++k) {
            float* sb = sBase + static_cast<size_t>(k) * static_cast<size_t>(scatStride_);
            const int first = (std::min)(c, sLen - swp);
            std::memcpy(sb + swp, buf[k], static_cast<size_t>(first) * sizeof(float));
            std::memcpy(sb + swp + sLen, buf[k], static_cast<size_t>(first) * sizeof(float));
            if (first < c) {
                const int rem = c - first;
                std::memcpy(sb, buf[k] + first, static_cast<size_t>(rem) * sizeof(float));
                std::memcpy(sb + sLen, buf[k] + first, static_cast<size_t>(rem) * sizeof(float));
            }
            const float* src = sb + ((swp + sLen - scatDelay_[k]) & sMask);
            std::memcpy(sd[k], src, static_cast<size_t>(c) * sizeof(float));
        }
        scatWp_ = (swp + c) & sMask;

        // 3. Layer 1 Planar Givens on adjacent pairs (2*i, 2*i+1)
        alignas(32) float g1[N][kChunk];
        for (int i = 0; i < N / 2; ++i) {
            const float* a = sd[2 * i];
            const float* b = sd[2 * i + 1];
            float* d0 = g1[2 * i];
            float* d1 = g1[2 * i + 1];
#if defined(VIBREIT_HAS_AVX2)
            const __m256 vc = _mm256_set1_ps(cA_[i]);
            const __m256 vs = _mm256_set1_ps(sA_[i]);
            for (int s = 0; s < c; s += 8) {
                const __m256 va = _mm256_load_ps(a + s);
                const __m256 vb = _mm256_load_ps(b + s);
                _mm256_store_ps(d0 + s, _mm256_fmsub_ps(vc, va, _mm256_mul_ps(vs, vb)));
                _mm256_store_ps(d1 + s, _mm256_fmadd_ps(vs, va, _mm256_mul_ps(vc, vb)));
            }
#else
            const float ca = cA_[i], sa = sA_[i];
            for (int s = 0; s < c; ++s) {
                d0[s] = ca * a[s] - sa * b[s];
                d1[s] = sa * a[s] + ca * b[s];
            }
#endif
        }

        // 4. Layer 2 Planar Givens (ro.interleave(N/2, 2): pairs (g1[i], g1[N/2 + i]) -> out[2*i], out[2*i+1])
        constexpr int half = N / 2;
        for (int i = 0; i < half; ++i) {
            const float* a = g1[i];
            const float* b = g1[half + i];
            float* o0 = out[2 * i];
            float* o1 = out[2 * i + 1];
#if defined(VIBREIT_HAS_AVX2)
            const __m256 vc = _mm256_set1_ps(cB_[i]);
            const __m256 vs = _mm256_set1_ps(sB_[i]);
            for (int s = 0; s < c; s += 8) {
                const __m256 va = _mm256_load_ps(a + s);
                const __m256 vb = _mm256_load_ps(b + s);
                _mm256_store_ps(o0 + s, _mm256_fmsub_ps(vc, va, _mm256_mul_ps(vs, vb)));
                _mm256_store_ps(o1 + s, _mm256_fmadd_ps(vs, va, _mm256_mul_ps(vc, vb)));
            }
#else
            const float cb = cB_[i], sb = sB_[i];
            for (int s = 0; s < c; ++s) {
                o0[s] = cb * a[s] - sb * b[s];
                o1[s] = sb * a[s] + cb * b[s];
            }
#endif
        }
    }

    float sr_ = 48000.0f;
    float minBaseMs_ = 30.0f;
    float baseMs_[N]{};

    std::vector<float> fdnFlat_;
    int fdnLen_ = 0, fdnMask_ = 0, fdnStride_ = 0, fdnWp_ = 0;

    std::vector<float> scatFlat_;
    int scatLen_ = 0, scatMask_ = 0, scatStride_ = 0, scatWp_ = 0;
    int scatDelay_[N]{};

    float wA_[N / 2]{}, wB_[N / 2]{};
    float lfoRatio_[N]{}, lfoOff_[N]{}, lfoSign_[N]{}, lfoPhase_[N]{}, lfoInc_[N]{};

    float pSubScalar_ = 0.0f, pLmidScalar_ = 0.0f, pAirScalar_ = 0.0f;
    alignas(32) float bSub_[N]{}, bLmid_[N]{}, bHmid_[N]{};
    alignas(32) float gSub_[N]{}, gLmid_[N]{}, gHmid_[N]{}, gAir_[N]{};
    float cA_[N / 2]{}, sA_[N / 2]{}, cB_[N / 2]{}, sB_[N / 2]{};
    alignas(32) float fbPlanar_[N][kChunk]{};

    float lastAirHz_ = -1.0f, lastDampAirForGains_ = -1.0f;
    float lastDiffRaw_ = -1.0f, lastModRate_ = -1.0f;
    float lastDecay_ = -1.0f, lastSizeNom_ = -1.0f;
    float lastSubR_ = -1.0f, lastLmidR_ = -1.0f, lastHmidR_ = -1.0f;
};

} // namespace simd_fdn
} // namespace vibreit
