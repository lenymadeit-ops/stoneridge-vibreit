#include "vibreit_params.h"
#include "presets/VibreitPresets.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

static void makeMusicStimulus(float* L, float* R, int n, double sr) {
  const double twoPi = 6.28318530717958647692;
  for (int i = 0; i < n; ++i) {
    const double t = static_cast<double>(i) / sr;
    const double beatPos = std::fmod(t * 2.0, 1.0); // 120 BPM
    const float kickEnv = static_cast<float>(std::exp(-beatPos * 14.0));
    const float sub = 0.24f * kickEnv * static_cast<float>(std::sin(twoPi * (55.0 + 90.0 * std::exp(-beatPos * 35.0)) * t));
    const float bass = 0.12f * static_cast<float>(std::sin(twoPi * 110.0 * t));
    const float mid = 0.10f * static_cast<float>(std::sin(twoPi * 440.0 * t)) +
                      0.07f * static_cast<float>(std::sin(twoPi * 660.0 * t));
    const float hi = 0.05f * static_cast<float>(std::sin(twoPi * 3800.0 * t)) +
                     0.03f * static_cast<float>(std::sin(twoPi * 7200.0 * t));
    const float hatEnv = (beatPos > 0.48 && beatPos < 0.58) ? 0.07f : 0.0f;
    L[i] = sub + bass + mid + hi + hatEnv * ((i & 1) ? 1.0f : -1.0f);
    R[i] = sub + bass - 0.8f * mid + 0.9f * hi - hatEnv * ((i & 2) ? 0.7f : -0.7f);
  }
}

int main(int argc, char** argv) {
  double sr = 48000.0;
  for (int i = 1; i + 1 < argc; ++i) {
    if (std::strcmp(argv[i], "--sr") == 0) sr = std::atof(argv[i + 1]);
  }
  if (sr < 8000.0) sr = 48000.0;

  const int n = static_cast<int>(sr * 2.0);
  const int blk = 256;
  std::vector<float> dryL(n), dryR(n), bufL(n), bufR(n);
  makeMusicStimulus(dryL.data(), dryR.data(), n, sr);

  SonoreDsp dsp;
  sonore::AudioBlock<float> sc;
  sonore::TransportInfo tr{};
  tr.tempo = 120.0;
  tr.hasTempo = true;
  tr.isPlaying = true;
  tr.hasBeats = true;

  std::printf("PRESETS_BEGIN\n");
  for (int pi = 0; pi < vibreit::kNumPresets; ++pi) {
    dsp.prepare({sr, static_cast<uint32_t>(blk), 2});
    bufL = dryL;
    bufR = dryR;
    for (int off = 0; off < n; off += blk) {
      const int m = (std::min)(blk, n - off);
      tr.positionBeats = (static_cast<double>(off) / sr) * 2.0;
      dsp.setTransport(tr);
      float* ptrs[2] = {bufL.data() + off, bufR.data() + off};
      sonore::AudioBlock<float> io(ptrs, 2, static_cast<size_t>(m));
      dsp.process(io, sc, vibreit::kPresetValues[pi]);
    }
    dsp.waitForErWorker();

    const int start = static_cast<int>(sr * 0.5);
    double sumSq = 0.0, sumL = 0.0, sumR = 0.0;
    float peak = 0.0f;
    bool finite = true;
    for (int i = start; i < n; ++i) {
      const float l = bufL[i], r = bufR[i];
      if (!std::isfinite(l) || !std::isfinite(r)) {
        finite = false;
        break;
      }
      sumL += l;
      sumR += r;
      sumSq += 0.5 * (static_cast<double>(l) * l + static_cast<double>(r) * r);
      const float a = (std::max)(std::fabs(l), std::fabs(r));
      if (a > peak) peak = a;
    }
    const int count = (std::max)(1, n - start);
    const double rms = std::sqrt(sumSq / static_cast<double>(count));
    const double rmsDb = rms > 1e-7 ? 20.0 * std::log10(rms) : -140.0;
    const double peakDb = peak > 1e-7f ? 20.0 * std::log10(peak) : -140.0;
    const double dc = (std::max)(std::fabs(sumL / count), std::fabs(sumR / count));
    std::printf("%d\t%s\t%.4f\t%.4f\t%.6f\t%.4f\t%d\n",
                pi, vibreit::kPresets[pi].name, rmsDb, peakDb, dc,
                dsp.stereoCorrelation(), finite ? 1 : 0);
  }
  std::printf("PRESETS_END\n");
  return 0;
}
