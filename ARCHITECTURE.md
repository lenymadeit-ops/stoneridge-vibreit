# Architecture — Stoneridge Vibreit v2.0.0

## Directory Structure

- `dsp/` — Faust `.dsp` late reverb archetypes & shared `bio_common.lib` paraunitary scatter primitives (`make -scal -ftz 0`).
- `src/dsp/generated/` — Checked-in Faust C++ headers (`ShoeboxHallDsp.h`, `StudioChamberDsp.h`, `SteelPlateDsp.h`, `SpringTankDsp.h`, `CathedralTankDsp.h`) so CI/WASM require zero Faust dependency.
- `src/stoneridge_dsp.h` — Product-agnostic Stoneridge Audio DSP primitives (`stoneridge::SoftKneeLimiter`, `stoneridge::RmsAutoGain`, `stoneridge::evalMasterCurve`, `stoneridge::euclideanGate`) shared across DOM and Vibreit.
- `src/dsp/VibreitAcoustics.h` — Product acoustic physics modules (`CorticalClarityUnmasker`, `Iso9613Atmosphere`, `BinauralEnvelopmentSculptor`, `SympatheticTailResonator`, `HarmonicShimmerStage`, `SendConditioningStage`, `TailEnvelopeSculptor`, `Iso3382Telemetry`).
- `src/dsp/TrueStereoErSynthesizer.h` & `src/dsp/ErRebuildDispatcher.h` — Lock-free background 4-channel (LL/LR/RL/RR) early reflection IR builder (inline synchronous fallback under `__EMSCRIPTEN__`).
- `src/dsp/ReverbEngineRouter.h` — Real-time zero-allocation audio routing across 64 parameters (`0..63`), dual-space coupled aperture, 50 ms click-free Space crossfading, and telemetry publication.
- `src/vibreit_params.h` & `src/presets/VibreitPresets.h` — Frozen v1.0 compatibility (`0..21`), extended Stoneridge workstation parameters (`22..63`), and 165 calibrated factory presets.
- `ui/` — Self-contained offline Snow Porcelain / Obsidian Night HTML5 workstation UI mirroring Stoneridge DOM design tokens.
- `tests/` — `vibreit_dsp_test.cpp` (64-param & multi-rate verification), `VibreitRt` (malloc real-time safety check), `VibreitVstHost` (hosted VST3/CLAP/LV2 self-test), `vibreit_audit_main.cpp`, and `BenchmarkReverb.cpp`.

## Real-Time Guarantees

- All buffers (`coupledIn/Out`, `erIn/Out`, `lateIn/Out`, `shimmer` ring buffers, ER convolution partitions) are pre-allocated exclusively in `prepare()`.
- Audio-thread processing uses lock-free atomics for ER rebuild requests and ISO 3382 telemetry snapshots, `sonore::ScopedNoDenormals`, and bypassed fast paths (`<= 0.005f` threshold checks) when optional stages are disabled.
- Verified with `VibreitRt` (`sonore_add_rt_test`) and ASan/UBSan CI.
