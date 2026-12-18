# Stoneridge Vibreit v2.0.0

**Vibreit** is Stoneridge Audio's flagship physical-modeling reverberation workstation built on the [Sonore SDK](https://github.com/SonorieAI/sonore-sdk) and Faust acoustic DSP kernels, sharing the **Snow Porcelain / Obsidian Night** workstation design language of the **Stoneridge Audio Suite**.

---

## Stoneridge Audio Suite (Repository Grouping)

All Stoneridge plugins follow a unified naming convention (`stoneridge-<product>`), repository topic (`stoneridge-audio`), and cross-linked suite architecture:

| Plugin | Website & Live Demo | Category | Formats |
| :--- | :--- | :--- | :--- |
| **[Stoneridge DOM v2.0](https://stoneridgeaudio.netlify.app/)** | [Live Browser WASM Studio](https://stoneridgeaudio.netlify.app/try) &bull; [Free 29-Language Windows Demo](https://stoneridgeaudio.netlify.app/downloads) &bull; [750 Presets](https://stoneridgeaudio.netlify.app/presets) | 12-Engine Multi-Band Rhythmic / Spectral Shaper | VST3, CLAP, Standalone, WASM |
| **Stoneridge Vibreit** | `lenymadeit-ops/stoneridge-vibreit` | 5-Archetype Acoustic Reverb Workstation | VST3, CLAP, AU, LV2, Standalone, WASM |

**Free Browser Mixing Tools by Stoneridge Audio**: [BPM Delay & Pre-Delay Calculator](https://stoneridgeaudio.netlify.app/tools/bpm-delay-reverb-calculator) | [808 Key-to-Frequency Sine Generator](https://stoneridgeaudio.netlify.app/tools/808-key-frequency-chart) | [Streaming LUFS Headroom Calculator](https://stoneridgeaudio.netlify.app/tools/dbfs-lufs-headroom-calculator) | [3-Band Crossover Planner](https://stoneridgeaudio.netlify.app/tools/crossover-frequency-planner) | [Official Manual & Support](https://stoneridgeaudio.netlify.app/manual)

> **Tip for GitHub Organization / Grouping**: All repositories under `lenymadeit-ops` tagged with topic `stoneridge-audio` (or hosted inside a dedicated `stoneridge-audio` GitHub organization + pinned Star List / Profile README) appear as one cohesive Stoneridge Audio Suite.

---

## 5 Pure Physical Archetypes

1. **Shoebox Hall** — Symmetrical golden-ratio concert stage with Allen-Berkley 3D early reflections & air attenuation.
2. **Studio Chamber** — Asymmetric plaster studio room with dense modal buildup and warm midrange clarity.
3. **Steel Plate** — Hybrid 48-mode AVX2 Kirchhoff-Love flexural eigenmodes (< 820 Hz) + 16-stage dispersive wave tank (> 820 Hz).
4. **Spring Tank** — Helical coil chirp dispersion cascade + mechanical tank drip reflections.
5. **Cathedral Tank** — Expansive gothic stone vault with colossal multi-second sub/low-mid weight.

## 10 Groundbreaking Workstation Capabilities (`64` Parameters, `165` Calibrated Presets)

1. **4-Band ERB Cortical Clarity Unmasker**: Dynamic Bark-band ducking with vocal-formant protection (`950 Hz – 3.8 kHz`) and external DAW sidechain support.
2. **Psychoacoustic Stage & ISO 9613-1 Atmosphere**: Temperature (`-10..45 °C`), relative humidity (`5..100%`) molar air attenuation, stage pan, and DRR link.
3. **Split Early ASW / Late LEV Envelopment + Pinna Elevation**: Independent early width, late binaural allpass decorrelation, 7.4 kHz pinna elevation notch, and Sub-Bass Safe Anchor.
4. **Colorless Scattering & Dual-Space Coupled Aperture**: Offline-optimized paraunitary FDN reflections + simultaneous Parallel/Cascade doorway coupling between any two Spaces.
5. **Pitch-Locked Sympathetic Tail & Harmonic Shimmer**: Auto YIN pitch follower / manual scale lock driving complex harmonic resonators + zero-allocation `+12 st / +7 st` shimmer.
6. **Transient / Sustain Send Split & Send De-Esser**: Route sharp drum/plucked attacks differently to Early Reflections vs. Late Tank while controlling sibilant `6.8 kHz` sends.
7. **Live Acoustic Space Match & `ADAPT TO MIX`**: Profiles incoming audio spectral tilt/crest against 165 calibrated acoustic fingerprints with one-click mix adaptation.
8. **Tempo-Locked Decay & Tail Groove Sculptor**: Beat-locked Pre-Delay/Decay plus `80s Gated`, `Reverse Bloom`, `Rhythm Pump`, and `Euclidean Chop` tail shaping.
9. **Interactive OLED Acoustic Blueprint**: Draggable 5-band `T60(f)` curve + live FFT overlay, draggable 2D Stage/ER Echogram, Tail Groove view, and live ISO 3382 meters (`RT60`, `EDT`, `C80`, `D50`, `IACC`, `GR`).
10. **Performance Workstation Engine**: 4 neutral-50% Macros, 2D XY Pad, 5 Punch-In Pads (`Swell`, `Wash`, `Kill`, `Freeze`), Continuous A/B Morph, Freeze Sound-on-Sound Overdub, `Δ Delta`, Auto-Gain, Safety Ceiling, Post-Reverb 3-Band Solo, and `ECO` mode.

---

## Build & Verify

Pre-generated C++ Faust kernels live under `src/dsp/generated/`, so standard C++ builds work with **no Faust installation required**:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DVIBREIT_FETCH_SONORE_SDK=ON
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure
py scripts/audit_dsp.py
```

Look for detailed architecture notes in `ARCHITECTURE.md` and licensing/legal notices in `THIRD_PARTY_NOTICES.md`.
