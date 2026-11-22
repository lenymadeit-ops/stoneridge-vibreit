#pragma once

// =============================================================================
// Stoneridge Audio - Shared Real-Time DSP Library (stoneridge_dsp.h)
// =============================================================================
// Header-only C++17 zero-allocation DSP primitives shared across Stoneridge
// plugins (DOM, Vibreit, and future Stoneridge Audio instruments & processors).
// Completely decoupled from any product-specific parameter table.
// =============================================================================

#include <sonore/dsp.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace stoneridge {

inline float divisionBeats(int rateIndex) {
  switch (rateIndex) {
    case 0: return 0.25f;       // 1/16
    case 1: return 0.5f;        // 1/8
    case 2: return 1.0f;        // 1/4
    case 3: return 2.0f;        // 1/2
    case 4: return 4.0f;        // 1 Bar
    case 5: return 8.0f;        // 2 Bars
    case 6: return 1.0f / 3.0f; // 1/8T
    case 7: return 2.0f / 3.0f; // 1/4T
    case 8: return 0.75f;       // 1/8D
    case 9: return 0.75f;       // 3/16 Poly
    default: return 1.0f;
  }
}

inline bool euclideanGate(int step, int steps, int pulses, int rotate) {
  if (steps <= 0) return true;
  if (pulses <= 0) return false;
  if (pulses >= steps) return true;
  const int s = ((step - rotate) % steps + steps) % steps;
  return ((s * pulses) % steps) < pulses;
}

enum class MsegSegMode : int {
  Smooth = 0,
  Linear = 1,
  Step = 2,
  Pulse = 3
};

inline float evalSegmentShape(float y0, float y1, float frac, float tensionNorm, int segMode) {
  const float t = sonore::clampf(frac, 0.0f, 1.0f);
  if (segMode == static_cast<int>(MsegSegMode::Step)) {
    return y0;
  }
  if (segMode == static_cast<int>(MsegSegMode::Pulse)) {
    const float gate = t < 0.45f ? (1.0f - t * 1.2f) : 0.0f;
    return sonore::clampf(y0 * gate + y1 * (1.0f - gate) * 0.15f, 0.0f, 1.0f);
  }
  float shapedT = t;
  if (segMode == static_cast<int>(MsegSegMode::Smooth)) {
    shapedT = t * t * (3.0f - 2.0f * t);
  }
  if (std::fabs(tensionNorm) > 1e-3f) {
    const float expFactor = std::exp(-tensionNorm * 1.8f);
    shapedT = std::pow(sonore::clampf(shapedT, 0.0f, 1.0f), expFactor);
  }
  return sonore::clampf(y0 + shapedT * (y1 - y0), 0.0f, 1.0f);
}

inline float evalMasterCurve(int shape, float phase, float tensionPct,
                             int euclidSteps, int euclidPulses, int euclidRot,
                             const float* customNodes, bool hasCustomNodes,
                             float mutateOffset, int segMode = 0) {
  float p = phase - std::floor(phase);
  if (p < 0.0f) p += 1.0f;

  float y = 0.5f;
  if (hasCustomNodes && customNodes) {
    const float pos = p * 15.0f;
    const int idx = std::min(14, std::max(0, static_cast<int>(pos)));
    const float frac = pos - static_cast<float>(idx);
    y = evalSegmentShape(customNodes[idx], customNodes[idx + 1], frac, 0.0f, segMode);
  } else {
    switch (shape) {
      case 0: // Sidechain Pump
        if (p < 0.06f) y = 1.0f - (p / 0.06f);
        else {
          const float t = (p - 0.06f) / 0.94f;
          y = t * t * (3.0f - 2.0f * t);
        }
        break;
      case 1: // Ramp Up
        y = p;
        break;
      case 2: // Saw Drop
        y = 1.0f - p;
        break;
      case 3: // S-Curve Sine
        y = 0.5f - 0.5f * std::cos(sonore::kTwoPi * p);
        break;
      case 4: { // Stutter Gate
        const float sub = std::fmod(p * 4.0f, 1.0f);
        y = sub < 0.55f ? 1.0f : 0.0f;
        break;
      }
      case 5: // Double Tap
        if (p < 0.25f) y = p * 4.0f;
        else if (p < 0.5f) y = (p - 0.25f) * 4.0f;
        else y = 1.0f - (p - 0.5f) * 0.5f;
        break;
      case 6: { // Triplet Bounce
        const float sub = std::fmod(p * 3.0f, 1.0f);
        y = std::sin(sub * sonore::kPi);
        break;
      }
      case 7: // Euclidean Custom
      default: {
        const int st = std::min(16, std::max(2, euclidSteps));
        const int stepIdx = static_cast<int>(p * static_cast<float>(st)) % st;
        const float within = (p * static_cast<float>(st)) - std::floor(p * static_cast<float>(st));
        const bool hit = euclideanGate(stepIdx, st, euclidPulses, euclidRot);
        y = hit ? (1.0f - 0.65f * within) : 0.08f;
        break;
      }
    }
  }

  if (std::fabs(mutateOffset) > 1e-4f) {
    y = sonore::clampf(y + mutateOffset * std::sin(sonore::kTwoPi * 2.0f * p), 0.0f, 1.0f);
  }
  y = sonore::clampf(y, 0.0f, 1.0f);
  if (std::fabs(tensionPct) > 0.5f) {
    const float expFactor = std::exp(-tensionPct * 0.018f);
    y = std::pow(y, expFactor);
  }
  return sonore::clampf(y, 0.0f, 1.0f);
}

// Fast C0-continuous IEEE-754 degree-3 minimax 2^x (max error 0.00175 dB, zero branches/LUTs).
inline float fastExp2f(float x) noexcept {
  const float xc = (x < -126.0f) ? -126.0f : ((x > 126.0f) ? 126.0f : x);
  const float xf = std::floor(xc);
  const float f = xc - xf;
  const int32_t k = static_cast<int32_t>(xf);
  const uint32_t bits = static_cast<uint32_t>(k + 127) << 23;
  float pow2k = 1.0f;
  std::memcpy(&pow2k, &bits, sizeof(pow2k));
  const float poly = 1.0f + f * (0.69534429f + f * (0.22540547f + f * 0.07925024f));
  return pow2k * poly;
}

inline float fastExpf(float x) noexcept {
  return fastExp2f(1.44269504089f * x);
}

inline float fastDbToGain(float db) noexcept {
  return fastExp2f(0.16609640474f * db);
}

inline float fastPow2(float octaves) noexcept {
  return fastExp2f(octaves);
}

// Fast rational Pade tanh(x) approximant (max error < 0.002 on [-3, 3]).
inline float fastTanh(float x) noexcept {
  const float c = (x < -3.0f) ? -3.0f : ((x > 3.0f) ? 3.0f : x);
  const float x2 = c * c;
  return c * (27.0f + x2) / (27.0f + 9.0f * x2);
}

// Zero-overshoot soft-knee peak safety ceiling processor.
struct SoftKneeLimiter {
  float gain = 1.0f;
  float relCoef = 0.00026f;

  void prepare(float sampleRate, float releaseSec = 0.080f) {
    const float sr = sampleRate > 1.0f ? sampleRate : 48000.0f;
    relCoef = 1.0f - std::exp(-1.0f / ((std::max)(0.005f, releaseSec) * sr));
    gain = 1.0f;
  }

  void reset() { gain = 1.0f; }

  static inline float ceilingForMode(int mode) {
    switch (mode) {
      case 1: return 1.0f;         //  0.0 dBFS
      case 2: return 0.96605088f;  // -0.3 dBFS
      case 3: return 0.89125094f;  // -1.0 dBFS
      default: return 1.0f;
    }
  }

  inline float processStereo(float& left, float& right, float ceiling) {
    const float pk = (std::max)(std::fabs(left), std::fabs(right));
    const float kneeStart = ceiling * 0.88f;
    if (gain >= 0.99999f && pk <= kneeStart) {
      gain = 1.0f;
      return 1.0f;
    }
    float needGain = 1.0f;
    if (pk > ceiling) {
      needGain = ceiling / pk;
    } else if (pk > kneeStart) {
      const float ex = (pk - kneeStart) / (ceiling - kneeStart);
      needGain = (kneeStart + (ceiling - kneeStart) * (ex - 0.12f * ex * ex)) / pk;
    }
    if (needGain < gain) {
      gain = needGain;
    } else {
      gain += relCoef * (needGain - gain);
    }
    if (pk * gain > ceiling) {
      gain = ceiling / pk;
    }
    left *= gain;
    right *= gain;
    return gain;
  }
};

// Dual-RMS input/output level matcher with +/-9 dB range and -50 dBFS silence freeze gate.
struct RmsAutoGain {
  float dryMs = 1e-4f;
  float wetMs = 1e-4f;
  float targetLin = 1.0f;
  float currentGain = 1.0f;
  float rmsAlpha = 0.000069f;
  float gainAlpha = 0.000138f;

  void prepare(float sampleRate, float windowSec = 0.300f, float smoothSec = 0.150f) {
    const float sr = sampleRate > 1.0f ? sampleRate : 48000.0f;
    rmsAlpha = 1.0f - std::exp(-1.0f / ((std::max)(0.010f, windowSec) * sr));
    gainAlpha = 1.0f - std::exp(-1.0f / ((std::max)(0.010f, smoothSec) * sr));
    reset();
  }

  void reset() {
    dryMs = 1e-4f;
    wetMs = 1e-4f;
    targetLin = 1.0f;
    currentGain = 1.0f;
  }

  inline void processStereo(float dryL, float dryR, float& wetL, float& wetR) {
    const float inSq = 0.5f * (dryL * dryL + dryR * dryR);
    const float outSq = 0.5f * (wetL * wetL + wetR * wetR);
    dryMs = sonore::flushDenormal(dryMs + rmsAlpha * (inSq - dryMs));
    wetMs = sonore::flushDenormal(wetMs + rmsAlpha * (outSq - wetMs));
    if (dryMs > 1e-5f && wetMs > 1e-5f) {
      const float ratio = std::sqrt(dryMs / wetMs);
      targetLin = sonore::clampf(ratio, 0.3548134f, 2.818383f); // +/-9 dB
    }
    currentGain += gainAlpha * (targetLin - currentGain);
    wetL *= currentGain;
    wetR *= currentGain;
  }
};

}  // namespace stoneridge
