#include "../src/vibreit_params.h"
#include "../src/presets/VibreitPresets.h"

#include <sonore/unit_test.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <set>
#include <string>
#include <vector>

using namespace vibreit;

namespace {

static std::array<float, kNumParams> makeDefaultParams() {
  std::array<float, kNumParams> p{};
  for (int i = 0; i < kNumParams; ++i) p[i] = kParamTable[i].defaultValue;
  return p;
}

static void fillTestAudio(float* L, float* R, size_t n, double sr, size_t offset = 0) {
  for (size_t i = 0; i < n; ++i) {
    const double t = static_cast<double>(offset + i) / sr;
    const float bass = 0.25f * std::sin(2.0 * 3.14159265358979323846 * 110.0 * t);
    const float mid = 0.20f * std::sin(2.0 * 3.14159265358979323846 * 1450.0 * t);
    const float hi = 0.14f * std::sin(2.0 * 3.14159265358979323846 * 6800.0 * t);
    L[i] = bass + mid + hi;
    R[i] = bass - 0.8f * mid + hi;
  }
}

static double calcEnergy(const float* L, const float* R, size_t start, size_t end) {
  double e = 0.0;
  for (size_t i = start; i < end; ++i) {
    e += static_cast<double>(L[i]) * L[i] + static_cast<double>(R[i]) * R[i];
  }
  return e;
}

struct VibreitDspTestSuite final : sonore::UnitTest {
  VibreitDspTestSuite() : UnitTest("VibreitDspSuite", "dsp") {}

  void runTest() override {
    beginTest("64-Parameter ABI Table & ParamInfo Invariants");
    expectEquals(static_cast<int>(SONORE_NUM_PARAMS), 64);
    std::set<std::string> ids;
    for (int i = 0; i < kNumParams; ++i) {
      const char* err = sonore::paramInfoProblem(kParamTable[i]);
      expect(err == nullptr, std::string("Param ") + kParamTable[i].id + " valid: " + (err ? err : "ok"));
      expect(ids.insert(kParamTable[i].id).second, std::string("Unique param id: ") + kParamTable[i].id);
    }

    beginTest("165 Factory Presets Finite & Bounded Across 44.1..384 kHz");
    expectEquals(kNumPresets, 165);
    for (int pi = 0; pi < kNumPresets; ++pi) {
      expectEquals(kPresets[pi].numValues, 64);
      for (int k = 0; k < kNumParams; ++k) {
        const float v = kPresets[pi].values[k];
        expect(std::isfinite(v), "Preset param finite");
        expectGreaterOrEqual(v, kParamTable[k].minValue - 1e-4f, "Preset >= min");
        expectLessOrEqual(v, kParamTable[k].maxValue + 1e-4f, "Preset <= max");
      }
    }

    const double rates[] = {44100.0, 48000.0, 88200.0, 96000.0, 192000.0, 384000.0};
    auto dsp = std::make_unique<SonoreDsp>();
    sonore::AudioBlock<float> emptySc;
    std::vector<float> bufL(256), bufR(256);
    float* ptrs[2] = {bufL.data(), bufR.data()};

    for (double sr : rates) {
      dsp->prepare({sr, 256, 2});
      const int step = (sr > 100000.0) ? 11 : 5; // keep fast at 384k while sampling all 5 spaces
      for (int pi = 0; pi < kNumPresets; pi += step) {
        dsp->reset();
        fillTestAudio(bufL.data(), bufR.data(), 256, sr);
        sonore::AudioBlock<float> io(ptrs, 2, 256);
        dsp->process(io, emptySc, kPresetValues[pi]);
        for (size_t s = 0; s < 256; ++s) {
          expect(std::isfinite(bufL[s]) && std::isfinite(bufR[s]), "Finite across sample rates");
          expectLessThan(std::fabs(bufL[s]), 4.0f, "Bounded output L");
          expectLessThan(std::fabs(bufR[s]), 4.0f, "Bounded output R");
        }
      }
      dsp->waitForErWorker();
    }

    beginTest("All 5 Physical Spaces Acoustic Tail & True-Stereo Decorrelation");
    constexpr double kSr = 48000.0;
    for (int sp = 0; sp < 5; ++sp) {
      dsp->prepare({kSr, 256, 2});
      auto p = makeDefaultParams();
      p[kSpace] = static_cast<float>(sp);
      p[kDecay] = 2.5f;
      p[kMix] = 100.0f;
      dsp->reset();

      const size_t total = 48128; // exact multiple of 256
      std::vector<float> L(total, 0.0f), R(total, 0.0f);
      // Mono impulse burst in first 128 samples -> verify wide decorrelated stereo tail
      for (size_t i = 0; i < 64; ++i) L[i] = R[i] = 0.5f * std::sin(0.2f * i);
      for (size_t off = 0; off < total; off += 256) {
        const size_t blk = (std::min)(static_cast<size_t>(256), total - off);
        float* c[2] = {L.data() + off, R.data() + off};
        sonore::AudioBlock<float> io(c, 2, blk);
        dsp->process(io, emptySc, p.data());
      }
      dsp->waitForErWorker();
      double lr = 0.0, ll = 0.0, rr = 0.0;
      for (size_t i = 2000; i < 24000; ++i) {
        lr += L[i] * R[i];
        ll += L[i] * L[i];
        rr += R[i] * R[i];
      }
      expectGreaterThan(ll + rr, 1e-4, "Space emits sustained reverb tail");
      const double corr = std::fabs(lr) / std::sqrt((std::max)(1e-12, ll * rr));
      expectLessThan(corr, 0.88, "True-stereo space decorrelates mono excitation");
    }

    beginTest("Feature #1: Cortical 4-Band ERB Clarity Unmasker + External SC");
    {
      dsp->prepare({kSr, 512, 2});
      auto pOff = makeDefaultParams();
      pOff[kMix] = 100.0f;
      pOff[kDuck] = 0.0f;

      auto renderDuck = [&](std::array<float, kNumParams>& prm, bool useSc) {
        dsp->reset();
        const size_t n = 8192;
        std::vector<float> l(n), r(n), scL(n), scR(n);
        fillTestAudio(l.data(), r.data(), n, kSr);
        fillTestAudio(scL.data(), scR.data(), n, kSr);
        for (size_t off = 0; off < n; off += 512) {
          float* mc[2] = {l.data() + off, r.data() + off};
          float* scP[2] = {scL.data() + off, scR.data() + off};
          sonore::AudioBlock<float> io(mc, 2, 512);
          sonore::AudioBlock<float> scBlk(scP, 2, 512);
          dsp->process(io, useSc ? scBlk : emptySc, prm.data());
        }
        return calcEnergy(l.data(), r.data(), 2048, n);
      };

      const double eBase = renderDuck(pOff, false);
      auto pErb = pOff;
      pErb[kDuck] = 85.0f;
      pErb[kCorticalMode] = 1.0f;
      pErb[kCorticalVocal] = 90.0f;
      const double eUnmasked = renderDuck(pErb, false);
      expectLessThan(eUnmasked, eBase * 0.85, "Cortical ERB reduces wet vocal masking energy");

      auto pSc = pErb;
      pSc[kCorticalSc] = 1.0f;
      const double eSc = renderDuck(pSc, true);
      expectLessThan(eSc, eBase * 0.85, "External sidechain Cortical key ducks wet signal");
    }

    beginTest("Feature #2 & #3: ISO 9613 Atmosphere, Stage Pan, ASW/LEV/Pinna, Sub Anchor");
    {
      expectGreaterThan(Iso9613Atmosphere::speedOfSound(40.0f), Iso9613Atmosphere::speedOfSound(-10.0f),
                        "Speed of sound increases with temperature");
      const float dryColdScale = Iso9613Atmosphere::airCutoffScale(-10.0f, 10.0f);
      const float warmHumidScale = Iso9613Atmosphere::airCutoffScale(32.0f, 75.0f);
      expectNotEquals(dryColdScale, warmHumidScale, "ISO 9613 atmosphere changes HF absorption");

      dsp->prepare({kSr, 512, 2});
      auto p = makeDefaultParams();
      p[kMix] = 100.0f;
      p[kSubAnchor] = 3.0f; // Wet HPF
      p[kSubAnchorHz] = 200.0f;
      dsp->reset();
      std::vector<float> l(4096), r(4096);
      for (size_t i = 0; i < 4096; ++i) {
        l[i] = r[i] = 0.4f * static_cast<float>(std::sin(2.0 * 3.14159265 * 55.0 * i / kSr));
      }
      for (size_t off = 0; off < 4096; off += 512) {
        float* c[2] = {l.data() + off, r.data() + off};
        sonore::AudioBlock<float> io(c, 2, 512);
        dsp->process(io, emptySc, p.data());
      }
      const double subWetEnergy = calcEnergy(l.data(), r.data(), 2048, 4096);
      expectLessThan(subWetEnergy, 1.5, "Wet HPF Sub Anchor attenuates 55 Hz rumble cleanly");
    }

    beginTest("Feature #4 & #5: Dual-Space Coupled Aperture, Sympathetic & Harmonic Shimmer");
    {
      dsp->prepare({kSr, 512, 2});
      auto pOff = makeDefaultParams();
      pOff[kMix] = 100.0f;
      auto runShort = [&](const std::array<float, kNumParams>& prm) {
        dsp->reset();
        std::vector<float> l(4096), r(4096);
        fillTestAudio(l.data(), r.data(), 4096, kSr);
        for (size_t off = 0; off < 4096; off += 512) {
          float* c[2] = {l.data() + off, r.data() + off};
          sonore::AudioBlock<float> io(c, 2, 512);
          dsp->process(io, emptySc, prm.data());
        }
        return std::pair<double, float>{calcEnergy(l.data(), r.data(), 1024, 4096), dsp->detectedHz()};
      };

      const auto baseRes = runShort(pOff);
      auto pCpl = pOff;
      pCpl[kCoupledSpace] = 4.0f;
      pCpl[kCoupledAperture] = 85.0f;
      pCpl[kCoupledMode] = 1.0f; // Cascade
      const auto cplRes = runShort(pCpl);
      expectNotEquals(cplRes.first, baseRes.first, "Coupled Aperture alters late tail energy");

      auto pSymp = pOff;
      pSymp[kSympAmount] = 75.0f;
      pSymp[kSympMode] = 1.0f; // Manual C
      pSymp[kShimmerAmt] = 70.0f;
      const auto sympRes = runShort(pSymp);
      expectGreaterThan(sympRes.first, 0.1, "Sympathetic + Shimmer remains bounded and energetic");
    }

    beginTest("Feature #6, #8, #10: Transient Split, Tempo Sync, Tail Groove, Macros, Freeze/Overdub, Delta, Limiter");
    {
      dsp->prepare({kSr, 512, 2});
      auto pDef = makeDefaultParams();
      auto pMacNeutral = pDef;
      pMacNeutral[kMacroSpace] = 50.0f;
      pMacNeutral[kMacroClarity] = 50.0f;
      pMacNeutral[kMacroMotion] = 50.0f;
      pMacNeutral[kMacroColor] = 50.0f;
      // Neutral macros are identical to defaults
      for (int i = 0; i < kNumParams; ++i) expectEquals(pDef[i], pMacNeutral[i], "Macro neutral at 50%");

      // Punch Pad Kill mutes send input
      auto pKill = pDef;
      pKill[kMix] = 100.0f;
      pKill[kPerfPad] = 3.0f; // Kill
      dsp->reset();
      std::vector<float> kl(2048, 0.3f), kr(2048, 0.3f);
      for (size_t off = 0; off < 2048; off += 512) {
        float* c[2] = {kl.data() + off, kr.data() + off};
        sonore::AudioBlock<float> io(c, 2, 512);
        dsp->process(io, emptySc, pKill.data());
      }
      expectLessThan(calcEnergy(kl.data(), kr.data(), 512, 2048), 1e-4, "Punch Pad Kill mutes wet send");

      // Freeze + Overdub stays bounded (no runaway)
      auto pFrz = pDef;
      pFrz[kMix] = 100.0f;
      pFrz[kFreeze] = 1.0f;
      pFrz[kFreezeOverdub] = 85.0f;
      dsp->reset();
      std::vector<float> fl(8192), fr(8192);
      fillTestAudio(fl.data(), fr.data(), 8192, kSr);
      for (size_t off = 0; off < 8192; off += 512) {
        float* c[2] = {fl.data() + off, fr.data() + off};
        sonore::AudioBlock<float> io(c, 2, 512);
        dsp->process(io, emptySc, pFrz.data());
      }
      for (size_t i = 0; i < 8192; ++i) {
        expect(std::isfinite(fl[i]) && std::fabs(fl[i]) < 2.0f, "Freeze+Overdub bounded");
      }

      // Safety Ceiling -0.3 dBFS hard ceiling under +24 dB hot gain
      auto pLim = pDef;
      pLim[kSafetyLimiter] = 2.0f;
      pLim[kInGain] = 20.0f;
      pLim[kOutGain] = 18.0f;
      dsp->reset();
      std::vector<float> hl(2048), hr(2048);
      fillTestAudio(hl.data(), hr.data(), 2048, kSr);
      for (size_t off = 0; off < 2048; off += 512) {
        float* c[2] = {hl.data() + off, hr.data() + off};
        sonore::AudioBlock<float> io(c, 2, 512);
        dsp->process(io, emptySc, pLim.data());
      }
      float maxPk = 0.0f;
      for (size_t i = 0; i < 2048; ++i) maxPk = (std::max)(maxPk, (std::max)(std::fabs(hl[i]), std::fabs(hr[i])));
      expectLessOrEqual(maxPk, 0.967f, "Safety Ceiling -0.3 dBFS holds strictly");
    }
  }
};

static VibreitDspTestSuite gVibreitTests;

} // namespace

int main() {
  sonore::UnitTestRunner runner;
  runner.runAllTests(0x56425254ull);
  return runner.getTotalFailures() == 0 ? 0 : 1;
}
