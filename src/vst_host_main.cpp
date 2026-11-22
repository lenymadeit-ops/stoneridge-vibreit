// =============================================================================
// Stoneridge Vibreit - Dedicated VST3 / CLAP / LV2 Test Host (VibreitVstHost)
// =============================================================================
// Supports:
//   - Automated VST3/CLAP/LV2 self-testing (`--self-test`)
//   - Plugin metadata, 64-parameter & 165-preset inspection (`--describe`)
//   - Offline WAV processing or built-in groove test render (`--in` / `--out`)
//   - Interactive CLI shell (`--interactive`)
//   - Live Windows host GUI + WASAPI real-time audio audition (`--gui` on Win32)
// =============================================================================

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <sonore/audio_wasapi.h>
#endif

#include <sonore/host.h>
#include <sonore/wav.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

namespace fs = std::filesystem;

static std::string toLower(std::string s) {
  for (char& ch : s) {
    if (ch >= 'A' && ch <= 'Z') ch = (char) (ch - 'A' + 'a');
  }
  return s;
}

static bool hasExtension(const fs::path& p, const char* extLower) {
  return toLower(p.extension().string()) == extLower;
}

static std::vector<fs::path> candidatePluginPaths(const fs::path& exePath,
                                                  const std::string& explicitPath) {
  std::vector<fs::path> out;
  std::error_code ec;
  if (!explicitPath.empty()) {
    out.push_back(fs::u8path(explicitPath));
    return out;
  }

  const fs::path exeDir = exePath.has_parent_path() ? exePath.parent_path() : fs::current_path(ec);
  const fs::path cwd = fs::current_path(ec);

  const fs::path bases[] = {
      exeDir,
      exeDir.parent_path(),
      exeDir / "vst3",
      exeDir.parent_path() / "vst3",
      exeDir.parent_path() / "vst3" / "Release",
      exeDir / "Release",
      cwd,
      cwd / "build",
      cwd / "build" / "vst3",
      cwd / "build" / "vst3" / "Release",
      cwd / "build" / "Release",
  };
  const char* names[] = {
      "VibreitVST3.vst3",
      "vst3/VibreitVST3.vst3",
      "vst3/Release/VibreitVST3.vst3",
      "Vibreit.clap",
      "VibreitLV2.lv2",
  };

  for (const fs::path& b : bases) {
    if (b.empty()) continue;
    for (const char* n : names) {
      fs::path p = fs::weakly_canonical(b / n, ec);
      if (ec) p = b / n;
      if (fs::exists(p, ec)) {
        bool seen = false;
        for (const auto& prev : out) {
          if (prev == p) {
            seen = true;
            break;
          }
        }
        if (!seen) out.push_back(p);
      }
    }
  }
  return out;
}

static const sonore::host::PluginDescription* pickDescription(
    const std::vector<sonore::host::PluginDescription>& descs, const std::string& wantFormat) {
  if (!wantFormat.empty()) {
    const std::string wantLower = toLower(wantFormat);
    for (const auto& d : descs) {
      if (toLower(d.format) == wantLower) return &d;
    }
  }
  for (const auto& d : descs) {
    if (d.format == "VST3") return &d;
  }
  return descs.empty() ? nullptr : &descs[0];
}

struct GrooveSynth {
  double sampleRate = 48000.0;
  double samplePos = 0.0;
  double bpm = 124.0;
  uint32_t rngState = 0x13579BDFu;

  void reset(double sr) {
    sampleRate = sr > 1.0 ? sr : 48000.0;
    samplePos = 0.0;
    rngState = 0x13579BDFu;
  }

  inline float nextNoise() {
    rngState = rngState * 1664525u + 1013904223u;
    return (float) ((int32_t) (rngState >> 8) % 20001 - 10000) / 10000.0f;
  }

  void generate(float* L, float* R, size_t n) {
    const double twoPi = 6.28318530717958647692;
    const double beatsPerSec = bpm / 60.0;
    for (size_t i = 0; i < n; ++i) {
      const double t = samplePos / sampleRate;
      const double beat = std::fmod(t * beatsPerSec, 4.0);
      const double qPhase = std::fmod(beat, 1.0);
      const double offPhase = std::fmod(beat + 0.5, 1.0);

      const double kickEnv = std::exp(-qPhase * 11.5);
      const double kickHz = 52.0 + 110.0 * std::exp(-qPhase * 34.0);
      const float kick = (float) (0.42 * kickEnv * std::sin(twoPi * kickHz * t));
      const float bass = (float) (0.18 * (0.35 + 0.65 * offPhase) * std::sin(twoPi * 110.0 * t));
      const float chord = (float) (0.10 * std::sin(twoPi * 220.0 * t) +
                                   0.08 * std::sin(twoPi * 329.63 * t) +
                                   0.06 * std::sin(twoPi * 440.0 * t));
      const float chordR = (float) (0.10 * std::sin(twoPi * 220.5 * t) +
                                    0.08 * std::sin(twoPi * 329.0 * t) +
                                    0.06 * std::sin(twoPi * 441.2 * t));
      const float hatEnv = offPhase < 0.10 ? (float) std::exp(-offPhase * 38.0) : 0.0f;
      const float hat = 0.06f * hatEnv * nextNoise();

      L[i] = kick + bass + chord + hat;
      R[i] = kick + bass + chordR - 0.8f * hat;
      samplePos += 1.0;
    }
  }
};

struct RenderStats {
  float peak = 0.0f;
  double rmsL = 0.0;
  double rmsR = 0.0;
  bool finite = true;
};

static RenderStats measureStats(const float* L, const float* R, size_t n) {
  RenderStats st{};
  double sumL = 0.0, sumR = 0.0;
  for (size_t i = 0; i < n; ++i) {
    if (!std::isfinite(L[i]) || !std::isfinite(R[i])) {
      st.finite = false;
      continue;
    }
    st.peak = std::max(st.peak, std::max(std::fabs(L[i]), std::fabs(R[i])));
    sumL += (double) L[i] * L[i];
    sumR += (double) R[i] * R[i];
  }
  if (n > 0) {
    st.rmsL = std::sqrt(sumL / (double) n);
    st.rmsR = std::sqrt(sumR / (double) n);
  }
  return st;
}

static bool processPluginBuffer(sonore::host::HostedPlugin& plugin, std::vector<float>& L,
                                std::vector<float>& R, uint32_t blockSize) {
  const size_t total = L.size();
  for (size_t off = 0; off < total; off += blockSize) {
    const size_t m = std::min<size_t>(blockSize, total - off);
    float* ptrs[2] = {L.data() + off, R.data() + off};
    sonore::AudioBlock<float> blk(ptrs, 2, m);
    plugin.process(blk, nullptr);
  }
  for (size_t i = 0; i < total; ++i) {
    if (!std::isfinite(L[i]) || !std::isfinite(R[i])) return false;
  }
  return true;
}

static std::vector<sonore::host::PluginDescription> discoverPlugins(
    const fs::path& exePath, const std::string& explicitPath) {
  std::vector<sonore::host::PluginDescription> all;
  const std::vector<fs::path> paths = candidatePluginPaths(exePath, explicitPath);
  for (const fs::path& p : paths) {
    const std::string s = p.string();
    const auto found = sonore::host::describeFile(s);
    for (const auto& d : found) {
      bool dup = false;
      for (const auto& prev : all) {
        if (prev.format == d.format && prev.id == d.id && prev.path == d.path) {
          dup = true;
          break;
        }
      }
      if (!dup) all.push_back(d);
    }
  }
  return all;
}

static int runSelfTest(const fs::path& exePath, const std::string& explicitVst) {
  std::printf("── Stoneridge Vibreit VST Host Self-Test ─────────────────────────\n");
  const auto discovered = discoverPlugins(exePath, explicitVst);
  if (discovered.empty()) {
    std::printf("  FAIL no plugin bundles found near %s\n", exePath.string().c_str());
    return 1;
  }

  std::printf("  Discovered %zu plugin description(s):\n", discovered.size());
  for (const auto& d : discovered) {
    std::printf("    [%s] %s (%s) v%s -> %s\n", d.format.c_str(), d.name.c_str(),
                d.vendor.c_str(), d.version.c_str(), d.path.c_str());
  }

  const sonore::host::PluginDescription* vstDesc = pickDescription(discovered, "VST3");
  if (!vstDesc) {
    std::printf("  FAIL could not find any loadable VST3 descriptor\n");
    return 1;
  }

  int failures = 0;
  auto check = [&](bool cond, const char* msg) {
    std::printf("  %-4s %s\n", cond ? "ok" : "FAIL", msg);
    if (!cond) ++failures;
  };

  auto testFormat = [&](const sonore::host::PluginDescription& desc) {
    std::printf("\n  Testing %s: %s\n", desc.format.c_str(), desc.path.c_str());
    std::unique_ptr<sonore::host::HostedPlugin> plugin = sonore::host::loadPlugin(desc);
    check(plugin && plugin->isValid(), "plugin loads cleanly");
    if (!plugin || !plugin->isValid()) return;

    const int nParams = plugin->numParameters();
    const bool paramsOk = nParams >= 64 && plugin->parameter(0).name == "Space" &&
                          plugin->parameter(32).name == "Cortical Mode" &&
                          plugin->parameter(63).name == "A/B Morph";
    check(paramsOk, "exposes all 64 Vibreit v2.0 parameters (0..63)");
    check(plugin->numPresets() == 165, "exposes all 165 factory presets");
    check(plugin->prepare(48000.0, 512, 2), "prepares at 48 kHz stereo (block 512)");
    check(plugin->latencySamples() == 0, "reports zero-latency (0 samples) dry path");

    // Test preset loading + audio processing across all 5 Spaces
    GrooveSynth synth;
    const int probePresets[] = {0, 33, 66, 99, 132};
    bool presetsFinite = true;
    for (int pIdx : probePresets) {
      if (pIdx >= plugin->numPresets()) continue;
      if (!plugin->loadPreset(pIdx)) {
        presetsFinite = false;
        break;
      }
      synth.reset(48000.0);
      std::vector<float> L(8192), R(8192);
      synth.generate(L.data(), R.data(), L.size());
      if (!processPluginBuffer(*plugin, L, R, 512)) {
        presetsFinite = false;
        break;
      }
      const RenderStats st = measureStats(L.data(), R.data(), L.size());
      if (!st.finite || st.peak < 0.01f || st.peak > 2.5f) {
        presetsFinite = false;
        break;
      }
    }
    check(presetsFinite, "factory presets across all 5 spaces render clean stereo audio");

    // Verify saveState / loadState round-trip
    std::vector<float> dummyL(512, 0.0f), dummyR(512, 0.0f);
    plugin->setParameterValue(2, 6.4);    // Decay
    plugin->setParameterValue(21, 58.0);  // Mix
    plugin->setParameterValue(44, 42.0);  // Door Aperture
    processPluginBuffer(*plugin, dummyL, dummyR, 512);
    std::vector<uint8_t> blob;
    const bool savedOk = plugin->saveState(blob) && !blob.empty();
    plugin->setParameterValue(2, 0.5);
    plugin->setParameterValue(21, 10.0);
    plugin->setParameterValue(44, 0.0);
    processPluginBuffer(*plugin, dummyL, dummyR, 512);
    const bool restoredOk = savedOk && plugin->loadState(blob.data(), blob.size()) &&
                            std::fabs(plugin->parameterValue(2) - 6.4) < 0.35 &&
                            std::fabs(plugin->parameterValue(21) - 58.0) < 0.5 &&
                            std::fabs(plugin->parameterValue(44) - 42.0) < 0.5;
    check(restoredOk, "saveState / loadState round-trips parameter values accurately");

    // Verify Safety Limiter mode 2 (-0.3 dBFS) hard ceiling via hosted plugin
    plugin->setParameterValue(26, 2.0);   // Safety Ceiling -0.3 dBFS
    plugin->setParameterValue(22, 12.0);  // Input Gain +12 dB
    plugin->setParameterValue(23, 12.0);  // Output Gain +12 dB
    std::vector<float> hotL(4096), hotR(4096);
    synth.reset(48000.0);
    synth.generate(hotL.data(), hotR.data(), hotL.size());
    processPluginBuffer(*plugin, hotL, hotR, 512);
    const RenderStats hotSt = measureStats(hotL.data(), hotR.data(), hotL.size());
    check(hotSt.peak <= 0.967f, "hosted Safety Ceiling -0.3 dBFS prevents overshoot");

    plugin->release();
  };

  testFormat(*vstDesc);
  if (const auto* clapDesc = pickDescription(discovered, "CLAP")) {
    if (clapDesc != vstDesc) testFormat(*clapDesc);
  }
  if (const auto* lv2Desc = pickDescription(discovered, "LV2")) {
    if (lv2Desc != vstDesc) testFormat(*lv2Desc);
  }

  std::printf("\n── VibreitVstHost Self-Test: %s (%d failure(s)) ───────────────\n",
              failures == 0 ? "PASSED" : "FAILED", failures);
  return failures == 0 ? 0 : 1;
}

static void printDescription(sonore::host::HostedPlugin& plugin) {
  const auto& d = plugin.description();
  std::printf("Plugin   : %s (%s)\n", d.name.c_str(), d.format.c_str());
  std::printf("Vendor   : %s  Version: %s\n", d.vendor.c_str(), d.version.c_str());
  std::printf("Path     : %s\n", d.path.c_str());
  std::printf("Latency  : %u samples  Tail: %u samples  Editor: %s  Params: %d  Presets: %d\n",
              (unsigned) plugin.latencySamples(), (unsigned) plugin.tailSamples(),
              plugin.hasEditor() ? "yes" : "no", plugin.numParameters(), plugin.numPresets());
  std::printf("\nParameters:\n");
  for (int i = 0; i < plugin.numParameters(); ++i) {
    const auto& p = plugin.parameter(i);
    const double cur = plugin.parameterValue(i);
    std::printf("  [%2d] %-28s min=%-8g max=%-8g val=%-8g (%s)%s\n", i, p.name.c_str(), p.minValue,
                p.maxValue, cur, plugin.parameterText(i, cur).c_str(), p.stepped ? " [stepped]" : "");
  }
}

static int runRender(sonore::host::HostedPlugin& plugin, const std::string& inWavPath,
                     const std::string& outWavPath, uint32_t blockSize) {
  uint32_t sr = 48000;
  std::vector<float> L, R;
  if (!inWavPath.empty()) {
    sonore::WavData in;
    if (!sonore::readWav(inWavPath.c_str(), &in) || in.numChannels == 0 || in.numFrames() == 0) {
      std::printf("error: failed to read WAV '%s'\n", inWavPath.c_str());
      return 1;
    }
    sr = in.sampleRate;
    const size_t n = in.numFrames();
    L.resize(n);
    R.resize(n);
    for (size_t i = 0; i < n; ++i) {
      L[i] = in.samples[i * in.numChannels];
      R[i] = in.numChannels > 1 ? in.samples[i * in.numChannels + 1] : L[i];
    }
  } else {
    const size_t n = sr * 2;
    L.resize(n);
    R.resize(n);
    GrooveSynth synth;
    synth.reset((double) sr);
    synth.generate(L.data(), R.data(), n);
  }

  if (!plugin.prepare((double) sr, blockSize, 2)) {
    std::printf("error: prepare(%u Hz, %u) failed\n", sr, blockSize);
    return 1;
  }

  const RenderStats drySt = measureStats(L.data(), R.data(), L.size());
  if (!processPluginBuffer(plugin, L, R, blockSize)) {
    std::printf("error: plugin produced non-finite samples\n");
    return 1;
  }
  const RenderStats wetSt = measureStats(L.data(), R.data(), L.size());
  std::printf("Rendered %zu frames @ %u Hz (latency=%u smp): dryPk=%.3f -> wetPk=%.3f rmsL=%.3f rmsR=%.3f\n",
              L.size(), sr, (unsigned) plugin.latencySamples(), drySt.peak, wetSt.peak, wetSt.rmsL, wetSt.rmsR);

  if (!outWavPath.empty()) {
    std::vector<float> interleaved(L.size() * 2);
    for (size_t i = 0; i < L.size(); ++i) {
      interleaved[i * 2] = L[i];
      interleaved[i * 2 + 1] = R[i];
    }
    if (!sonore::writeWav(outWavPath.c_str(), interleaved.data(), L.size(), 2, sr)) {
      std::printf("error: failed to write WAV '%s'\n", outWavPath.c_str());
      return 1;
    }
    std::printf("Wrote 32-bit float WAV: %s\n", outWavPath.c_str());
  }
  return 0;
}

static int runInteractive(sonore::host::HostedPlugin& plugin, uint32_t blockSize) {
  if (!plugin.prepare(48000.0, blockSize, 2)) {
    std::printf("error: prepare failed\n");
    return 1;
  }
  std::printf("Interactive VST Host (%s - %s)\n", plugin.description().format.c_str(),
              plugin.description().name.c_str());
  std::printf("Commands:\n"
              "  presets [start]        List presets (15 at a time)\n"
              "  preset <idx>           Recall factory preset 0..%d\n"
              "  params                 List all %d parameters\n"
              "  set <idx> <val>        Set parameter plain value\n"
              "  bypass <0|1>           Toggle plugin bypass\n"
              "  test                   Process 2s built-in groove & print stats\n"
              "  render <out.wav>       Render 2s groove through VST to WAV\n"
              "  quit                   Exit host\n",
              plugin.numPresets() - 1, plugin.numParameters());

  std::string line;
  while (true) {
    std::printf("vibreit-vst> ");
    if (!std::getline(std::cin, line)) break;
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) continue;
    if (cmd == "quit" || cmd == "exit" || cmd == "q") break;
    if (cmd == "params") {
      printDescription(plugin);
    } else if (cmd == "presets") {
      int start = 0;
      if (!(iss >> start)) start = 0;
      start = std::max(0, start);
      const int end = std::min(plugin.numPresets(), start + 15);
      for (int i = start; i < end; ++i) {
        std::printf("  [%3d] %s\n", i, plugin.presetName(i).c_str());
      }
    } else if (cmd == "preset") {
      int idx = 0;
      if (iss >> idx && plugin.loadPreset(idx)) {
        std::printf("Loaded preset [%d] %s\n", idx, plugin.presetName(idx).c_str());
      } else {
        std::printf("Invalid preset index.\n");
      }
    } else if (cmd == "set") {
      int idx = -1;
      double val = 0.0;
      if (iss >> idx >> val && plugin.setParameterValue(idx, val)) {
        std::vector<float> tL(blockSize, 0.0f), tR(blockSize, 0.0f);
        processPluginBuffer(plugin, tL, tR, blockSize);
        if (plugin.takeRestartRequest()) plugin.prepare(48000.0, blockSize, 2);
        std::printf("Param [%d] %s = %s\n", idx, plugin.parameter(idx).name.c_str(),
                    plugin.parameterText(idx, plugin.parameterValue(idx)).c_str());
      } else {
        std::printf("Invalid parameter index/value.\n");
      }
    } else if (cmd == "bypass") {
      int b = 0;
      iss >> b;
      plugin.setBypassed(b != 0);
      std::printf("Bypassed: %s\n", plugin.isBypassed() ? "ON" : "OFF");
    } else if (cmd == "test") {
      runRender(plugin, "", "", blockSize);
    } else if (cmd == "render") {
      std::string outPath;
      iss >> outPath;
      if (outPath.empty()) outPath = "vibreit_vst_test.wav";
      runRender(plugin, "", outPath, blockSize);
    } else {
      std::printf("Unknown command '%s'. Type 'params', 'presets', 'preset <idx>', 'set <idx> <val>', "
                  "'test', 'render <wav>', or 'quit'.\n",
                  cmd.c_str());
    }
  }
  plugin.release();
  return 0;
}

#if defined(_WIN32)
struct Win32GuiHostState {
  sonore::host::HostedPlugin* plugin = nullptr;
  bool resizing = false;
};

static LRESULT CALLBACK vstHostWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  auto* st = reinterpret_cast<Win32GuiHostState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
  switch (msg) {
    case WM_SIZE:
      if (st && st->plugin && !st->resizing && wParam != SIZE_MINIMIZED) {
        const uint32_t w = LOWORD(lParam);
        const uint32_t h = HIWORD(lParam);
        if (w > 0 && h > 0) {
          st->resizing = true;
          st->plugin->setEditorSize(w, h);
          st->resizing = false;
        }
      }
      return 0;
    case WM_CLOSE:
      DestroyWindow(hwnd);
      return 0;
    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;
    default:
      return DefWindowProcW(hwnd, msg, wParam, lParam);
  }
}

static int runWindowsGuiHost(sonore::host::HostedPlugin& plugin) {
  const std::string titleUtf8 =
      "Stoneridge Vibreit VST Host - " + plugin.description().format + " (" + plugin.description().name + ")";
  const std::wstring titleW = sonore::pathio::widen(titleUtf8.c_str());

  if (!plugin.hasEditor()) {
    std::printf("Plugin reports no GUI editor; falling back to interactive CLI.\n");
    return runInteractive(plugin, 512);
  }

  sonore::standalone::WasapiOutput audioOut;
  double sr = 48000.0;
  uint32_t devCh = 2;
  std::atomic<bool> audioRunning{false};
  GrooveSynth synth;
  std::vector<float> tmpL(8192, 0.0f), tmpR(8192, 0.0f);

  const bool audioOpened = audioOut.open([&](float* interleaved, uint32_t frames, uint32_t ch) {
    if (!audioRunning.load(std::memory_order_acquire)) {
      std::memset(interleaved, 0, (size_t) frames * ch * sizeof(float));
      return;
    }
    size_t offset = 0;
    while (offset < frames) {
      const size_t chunk = std::min<size_t>(frames - offset, std::min<size_t>(tmpL.size(), 2048));
      synth.generate(tmpL.data(), tmpR.data(), chunk);
      float* ptrs[2] = {tmpL.data(), tmpR.data()};
      sonore::AudioBlock<float> blk(ptrs, 2, chunk);
      plugin.process(blk, nullptr);
      for (size_t i = 0; i < chunk; ++i) {
        const size_t base = (offset + i) * ch;
        if (ch >= 1) interleaved[base] = tmpL[i];
        if (ch >= 2) interleaved[base + 1] = tmpR[i];
        for (uint32_t c = 2; c < ch; ++c) interleaved[base + c] = 0.0f;
      }
      offset += chunk;
    }
  });

  if (audioOpened) {
    sr = audioOut.sampleRate();
    devCh = audioOut.channels();
  } else {
    std::printf("Notice: WASAPI device unavailable (%s); opening GUI without live audio.\n",
                audioOut.error().c_str());
  }
  synth.reset(sr);
  if (!plugin.prepare(sr, 2048, 2)) {
    std::printf("error: failed to prepare plugin at %.0f Hz\n", sr);
    return 1;
  }
  if (audioOpened) {
    audioRunning.store(true, std::memory_order_release);
    if (!audioOut.run()) {
      audioRunning.store(false, std::memory_order_release);
    } else {
      std::printf("Live WASAPI audio audition started @ %.0f Hz (%u ch).\n", sr, (unsigned) devCh);
    }
  }

  Win32GuiHostState wndState{&plugin, false};
  WNDCLASSEXW wc{};
  wc.cbSize = sizeof(wc);
  wc.lpfnWndProc = vstHostWndProc;
  wc.hInstance = GetModuleHandleW(nullptr);
  wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
  wc.hbrBackground = (HBRUSH) GetStockObject(BLACK_BRUSH);
  wc.lpszClassName = L"StoneridgeVibreitVstHostWindow";
  RegisterClassExW(&wc);

  RECT rect = {0, 0, 1280, 800};
  AdjustWindowRectEx(&rect, WS_OVERLAPPEDWINDOW, FALSE, 0);
  HWND hwnd = CreateWindowExW(0, wc.lpszClassName, titleW.c_str(), WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                              CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left,
                              rect.bottom - rect.top, nullptr, nullptr, wc.hInstance, nullptr);
  if (!hwnd) {
    audioRunning.store(false, std::memory_order_release);
    audioOut.stop();
    plugin.release();
    return 1;
  }
  SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&wndState));

  if (!plugin.openEditor((void*) hwnd)) {
    std::printf("error: failed to open VST editor inside host window\n");
    DestroyWindow(hwnd);
    audioRunning.store(false, std::memory_order_release);
    audioOut.stop();
    plugin.release();
    return 1;
  }

  uint32_t ew = 1280, eh = 800;
  if (plugin.editorSize(ew, eh) && ew > 0 && eh > 0) {
    RECT r2 = {0, 0, (LONG) ew, (LONG) eh};
    AdjustWindowRectEx(&r2, WS_OVERLAPPEDWINDOW, FALSE, 0);
    SetWindowPos(hwnd, nullptr, 0, 0, r2.right - r2.left, r2.bottom - r2.top, SWP_NOMOVE | SWP_NOZORDER);
  }

  std::printf("VST Editor open. Close the window to exit.\n");
  SetTimer(hwnd, 1, 20, nullptr);
  MSG msg{};
  while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
    plugin.idleEditor();
  }
  KillTimer(hwnd, 1);

  plugin.closeEditor();
  audioRunning.store(false, std::memory_order_release);
  audioOut.stop();
  plugin.release();
  return 0;
}
#endif

static void printUsage(const char* prog) {
  std::printf("Usage: %s [options]\n"
              "  --self-test            Run automated VST3/CLAP/LV2 host verification\n"
              "  --vst <path>           Load specific .vst3, .clap, or .lv2 bundle\n"
              "  --describe             Print plugin metadata & all 64 parameters\n"
              "  --preset <idx>         Load factory preset 0..164\n"
              "  --param <idx=val>      Set plain parameter value (repeatable)\n"
              "  --in <in.wav>          Input WAV file for offline render\n"
              "  --out <out.wav>        Output 32-bit float WAV file\n"
              "  --block <N>            Audio block size (default 512)\n"
              "  --interactive          Interactive parameter & preset test console\n"
              "  --gui                  Open host window with live VST3 GUI + audio (Windows)\n",
              prog);
}

}  // namespace

int main(int argc, char** argv) {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  sonore::host::setHostName("Stoneridge Vibreit VST Host");

  const fs::path exePath = argc > 0 ? fs::u8path(argv[0]) : fs::current_path();
  std::string vstPath;
  std::string inWav;
  std::string outWav;
  uint32_t blockSize = 512;
  int presetIdx = -1;
  bool doSelfTest = false;
  bool doDescribe = false;
  bool doInteractive = false;
  bool doGui = false;
  std::vector<std::pair<int, double>> paramOverrides;

  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "--help" || a == "-h") {
      printUsage(argv[0]);
      return 0;
    } else if (a == "--self-test") {
      doSelfTest = true;
    } else if (a == "--describe") {
      doDescribe = true;
    } else if (a == "--interactive") {
      doInteractive = true;
    } else if (a == "--gui") {
      doGui = true;
    } else if (a == "--vst" && i + 1 < argc) {
      vstPath = argv[++i];
    } else if (a == "--in" && i + 1 < argc) {
      inWav = argv[++i];
    } else if (a == "--out" && i + 1 < argc) {
      outWav = argv[++i];
    } else if (a == "--block" && i + 1 < argc) {
      blockSize = (uint32_t) std::max(1, std::atoi(argv[++i]));
    } else if (a == "--preset" && i + 1 < argc) {
      presetIdx = std::atoi(argv[++i]);
    } else if (a == "--param" && i + 1 < argc) {
      const char* spec = argv[++i];
      const char* eq = std::strchr(spec, '=');
      if (!eq) {
        std::printf("error: --param expects <idx>=<val>, got '%s'\n", spec);
        return 2;
      }
      paramOverrides.push_back({std::atoi(spec), std::strtod(eq + 1, nullptr)});
    } else if (!a.empty() && a[0] != '-' && vstPath.empty()) {
      vstPath = a;
    } else {
      std::printf("Unknown option: %s\n", a.c_str());
      printUsage(argv[0]);
      return 2;
    }
  }

#if defined(_WIN32)
  if (argc == 1) {
    DWORD pids[4] = {};
    if (GetConsoleProcessList(pids, 4) == 1) {
      doGui = true;
    }
  }
#endif

  if (doSelfTest || (!doDescribe && !doInteractive && !doGui && inWav.empty() && outWav.empty() &&
                     presetIdx < 0 && paramOverrides.empty())) {
    const int rc = runSelfTest(exePath, vstPath);
    if (!doDescribe && !doInteractive && !doGui && inWav.empty() && outWav.empty()) {
      std::printf("\nTip: pass --describe, --interactive, --out test.wav, or (on Windows) --gui.\n");
    }
    return rc;
  }

  const auto discovered = discoverPlugins(exePath, vstPath);
  const fs::path explicitP = fs::u8path(vstPath);
  const std::string wantFmt =
      hasExtension(explicitP, ".clap") ? "CLAP" : (hasExtension(explicitP, ".lv2") ? "LV2" : "VST3");
  const auto* desc = pickDescription(discovered, wantFmt);
  if (!desc) {
    std::printf("error: no plugin found (pass --vst <path/to/VibreitVST3.vst3>)\n");
    return 1;
  }

  std::unique_ptr<sonore::host::HostedPlugin> plugin = sonore::host::loadPlugin(*desc);
  if (!plugin || !plugin->isValid()) {
    std::printf("error: failed to load '%s'\n", desc->path.c_str());
    return 1;
  }

  if (presetIdx >= 0 && !plugin->loadPreset(presetIdx)) {
    std::printf("warning: preset %d could not be loaded\n", presetIdx);
  }
  for (const auto& kv : paramOverrides) {
    if (!plugin->setParameterValue(kv.first, kv.second)) {
      std::printf("warning: parameter %d out of range\n", kv.first);
    }
  }

  if (doDescribe) {
    plugin->prepare(48000.0, blockSize, 2);
    printDescription(*plugin);
    plugin->release();
    if (!doInteractive && !doGui && outWav.empty()) return 0;
  }

  if (doGui) {
#if defined(_WIN32)
    return runWindowsGuiHost(*plugin);
#else
    std::printf("GUI hosting with --gui is built for Windows Win32 WebView2; running --interactive instead.\n");
    return runInteractive(*plugin, blockSize);
#endif
  }

  if (doInteractive) {
    return runInteractive(*plugin, blockSize);
  }

  return runRender(*plugin, inWav, outWav, blockSize);
}
