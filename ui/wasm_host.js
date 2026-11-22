// Stoneridge Vibreit - Dual-Mode WASM / WebAudio Demo & Lock-Safe Bridge
(function (root) {
  'use strict';

  // If running inside native VST3/CLAP/Standalone WebView2 host, enhance bridge cleanly
  if (root.sonore) {
    root.VIBREIT_HOST = {
      isWasm: false,
      getAcousticTelemetry(store) {
        const decay = store ? store.get(2) : 2.2;
        const lm = store ? store.get(9) : 1.05;
        const hm = store ? store.get(10) : 0.85;
        const er = store ? store.get(6) * 0.01 : 0.65;
        const rt60 = Math.max(0.12, decay * 0.5 * (lm + hm));
        const edt = Math.max(0.08, rt60 * (0.78 + 0.18 * (1 - er)));
        const c80 = Math.max(-12, Math.min(18, 8.5 - 6.2 * Math.log10(Math.max(0.15, rt60)) + 3.2 * (er - 0.5)));
        const d50 = Math.max(5, Math.min(98, 100 / (1 + Math.exp(-0.42 * c80))));
        const width = store ? store.get(18) * 0.01 : 1.0;
        const lev = store ? store.get(41) * 0.01 : 0.0;
        const iacc = Math.max(0.05, Math.min(0.95, 0.52 - 0.18 * (width - 1) - 0.16 * lev));
        return {
          rt60, edt, c80, d50, iacc,
          gr: typeof root.sonore.gr === 'number' ? root.sonore.gr : 0,
          detectedHz: 0,
          detectedNote: -1,
          dryFeatures: null
        };
      }
    };
    return;
  }

  function skewForCentre(minVal, maxVal, centre) {
    const span = maxVal - minVal;
    if (!(span > 0)) return 1.0;
    const frac = (centre - minVal) / span;
    if (!(frac > 0 && frac < 1)) return 1.0;
    return Math.log(0.5) / Math.log(frac);
  }

  const cat = root.VIBREIT_CATALOG || { PARAMS: [], PRESETS: [] };
  const PARAM_SPECS = cat.PARAMS.map((p) => {
    let skew = 1.0;
    if (p.id === 'decay') skew = skewForCentre(0.15, 25.0, 2.5);
    else if (p.id === 'predelay') skew = skewForCentre(0.0, 250.0, 35.0);
    else if (p.id === 'damp_air' || p.id === 'hpf' || p.id === 'lpf') skew = 0.35;
    else if (p.id === 'size') skew = 0.80;
    else if (p.id === 'mod_rate') skew = 0.40;
    else if (p.id === 'cortical_release' || p.id === 'sub_anchor_hz') skew = 0.50;
    return {
      id: p.id, label: p.label, unit: p.unit || '', min: p.min, max: p.max,
      default: p.default, step: p.step || 0, group: p.group || 'General',
      names: p.names && p.names.length ? p.names : null,
      skew
    };
  });

  const STORAGE_KEY = 'stoneridge_vibreit_wasm_state_v2';
  const params = PARAM_SPECS.map((s) => Object.assign({ value: s.default, readOnly: false }, s));
  const paramById = Object.create(null);
  params.forEach((p, idx) => { paramById[p.id] = idx; });

  const stateBag = { vibreit_theme: 'snow', vibreit_eco: '0', vibreit_locks: '0' };
  let lockedSectionMask = 0;

  try {
    const raw = root.localStorage && root.localStorage.getItem(STORAGE_KEY);
    if (raw) {
      const saved = JSON.parse(raw);
      if (saved && Array.isArray(saved.values)) {
        for (let i = 0; i < params.length && i < saved.values.length; i++) {
          params[i].value = snapPlain(i, saved.values[i]);
        }
      }
      if (saved && saved.stateBag) {
        Object.assign(stateBag, saved.stateBag);
        lockedSectionMask = parseInt(stateBag.vibreit_locks || '0', 10) || 0;
      }
    }
  } catch (_) {}

  let persistTimer = null;
  function schedulePersist() {
    if (persistTimer) return;
    persistTimer = setTimeout(() => {
      persistTimer = null;
      try {
        if (root.localStorage) {
          root.localStorage.setItem(STORAGE_KEY, JSON.stringify({
            values: params.map((p) => p.value),
            stateBag
          }));
        }
      } catch (_) {}
    }, 180);
  }

  function resolveParamIdx(ref) {
    if (typeof ref === 'number') return (ref >= 0 && ref < params.length) ? Math.floor(ref) : -1;
    if (typeof ref === 'string') {
      if (Object.prototype.hasOwnProperty.call(paramById, ref)) return paramById[ref];
      const n = Number(ref);
      if (Number.isInteger(n) && n >= 0 && n < params.length) return n;
    }
    return -1;
  }

  function snapPlain(idx, val) {
    const p = params[idx];
    if (!p) return 0;
    let v = Number(val);
    if (!Number.isFinite(v)) return p.default;
    if (v < p.min) v = p.min;
    if (v > p.max) v = p.max;
    if (p.step > 1) {
      const stepSize = (p.max - p.min) / (p.step - 1);
      v = p.min + Math.round((v - p.min) / stepSize) * stepSize;
      v = Math.max(p.min, Math.min(p.max, v));
    }
    return v;
  }

  function valuesMap() {
    const out = {};
    for (let i = 0; i < params.length; i++) {
      out[i] = params[i].value;
      out[params[i].id] = params[i].value;
    }
    return out;
  }

  // Real-Time In-Place Radix-2 FFT + 256-bin Log Spectrum
  const FFT_SIZE = 1024;
  const fftRingIn = new Float32Array(FFT_SIZE);
  const fftRingOut = new Float32Array(FFT_SIZE);
  let fftWritePos = 0;
  const fftHann = new Float32Array(FFT_SIZE);
  for (let i = 0; i < FFT_SIZE; i++) fftHann[i] = 0.5 * (1 - Math.cos((2 * Math.PI * i) / (FFT_SIZE - 1)));
  const fftRe = new Float32Array(FFT_SIZE);
  const fftIm = new Float32Array(FFT_SIZE);

  function computeLogSpectrum256(ring, writePos, sr) {
    for (let i = 0; i < FFT_SIZE; i++) {
      fftRe[i] = ring[(writePos + i) % FFT_SIZE] * fftHann[i];
      fftIm[i] = 0;
    }
    let j = 0;
    for (let i = 0; i < FFT_SIZE; i++) {
      if (i < j) {
        const tr = fftRe[i]; fftRe[i] = fftRe[j]; fftRe[j] = tr;
      }
      let m = FFT_SIZE >> 1;
      while (m >= 1 && j >= m) { j -= m; m >>= 1; }
      j += m;
    }
    for (let size = 2; size <= FFT_SIZE; size <<= 1) {
      const half = size >> 1;
      const step = -2 * Math.PI / size;
      const wStepR = Math.cos(step), wStepI = Math.sin(step);
      for (let i = 0; i < FFT_SIZE; i += size) {
        let wR = 1, wI = 0;
        for (let k = 0; k < half; k++) {
          const i0 = i + k, i1 = i0 + half;
          const tR = wR * fftRe[i1] - wI * fftIm[i1];
          const tI = wR * fftIm[i1] + wI * fftRe[i1];
          fftRe[i1] = fftRe[i0] - tR; fftIm[i1] = fftIm[i0] - tI;
          fftRe[i0] += tR; fftIm[i0] += tI;
          const nextR = wR * wStepR - wI * wStepI;
          wI = wR * wStepI + wI * wStepR;
          wR = nextR;
        }
      }
    }
    const bins = new Float32Array(256);
    const scale = 2.0 / FFT_SIZE;
    const nyquist = sr * 0.5;
    for (let b = 0; b < 256; b++) {
      const hz = 20 * Math.pow(1000, b / 255);
      const exactBin = Math.max(1, Math.min(FFT_SIZE / 2 - 2, (hz / nyquist) * (FFT_SIZE / 2)));
      const b0 = Math.floor(exactBin);
      const frac = exactBin - b0;
      const m0 = Math.hypot(fftRe[b0], fftIm[b0]) * scale;
      const m1 = Math.hypot(fftRe[b0 + 1], fftIm[b0 + 1]) * scale;
      const db = 20 * Math.log10(Math.max(1e-5, m0 + frac * (m1 - m0)));
      bins[b] = Math.max(0, Math.min(1, (db + 90) / 90));
    }
    return bins;
  }

  // Wasm state & callbacks
  let wasmReady = false, wasmExports = null, wasmSampleRate = 48000;
  let wasmF32 = null, wasmInPtr = 0, wasmOutPtr = 0, wasmParamsPtr = 0, wasmMaxFrames = 128;
  let audioCtx = null, scriptNode = null, isPlaying = false;
  let demoSource = 'vocal', demoBpm = 118, beatPos = 0, samplePhaseSec = 0;
  let loadedFileBuffer = null, fileReadCursor = 0;
  let rngState = 0x9E3779B9;
  let curLevel = 0, curDb = -100, curVu = 0, curGr = 0, curCpu = 0, curCpuPeak = 0, curXruns = 0;
  let lastSpecIn = null, lastSpecOut = null, fftSampleAccum = 0;

  // Live Input Feature Profiler (for Feature #7 Acoustic Match & ADAPT TO MIX)
  const dryStats = { rms: 0, peak: 0, crest: 1, lowRatio: 0.3, highRatio: 0.25, centroidNorm: 0.5 };

  const changeCbs = new Set(), levelCbs = new Set(), vuCbs = new Set(), grCbs = new Set(), specCbs = new Set(), cpuCbs = new Set(), stateCbs = new Set();

  function refreshWasmViews() {
    if (wasmExports && wasmExports.memory) wasmF32 = new Float32Array(wasmExports.memory.buffer);
  }

  function syncAllParamsToWasm() {
    if (!wasmExports || !wasmParamsPtr) return;
    refreshWasmViews();
    const base = wasmParamsPtr >> 2;
    for (let i = 0; i < params.length; i++) wasmF32[base + i] = params[i].value;
  }

  async function loadWasmModule(targetSr) {
    if (wasmExports) return true;
    try {
      const resp = await fetch('vibreit.wasm');
      if (!resp.ok) return false;
      const bytes = await resp.arrayBuffer();
      const { instance } = await WebAssembly.instantiate(bytes, {
        wasi_snapshot_preview1: {
          proc_exit: () => {}, fd_close: () => 0, fd_seek: () => 0,
          fd_write: () => 0, clock_time_get: () => 0
        },
        env: { emscripten_notify_memory_growth: () => refreshWasmViews() }
      });
      wasmExports = instance.exports;
      wasmSampleRate = targetSr || 48000;
      wasmExports.sonore_init(wasmSampleRate);
      wasmInPtr = wasmExports.sonore_in_ptr();
      wasmOutPtr = wasmExports.sonore_out_ptr();
      wasmParamsPtr = wasmExports.sonore_params_ptr();
      wasmMaxFrames = wasmExports.sonore_max_frames ? wasmExports.sonore_max_frames() : 128;
      refreshWasmViews();
      syncAllParamsToWasm();
      wasmReady = true;
      return true;
    } catch (_) { return false; }
  }

  function nextWhiteNoise() {
    rngState = (Math.imul(rngState, 1664525) + 1013904223) >>> 0;
    return (((rngState >>> 8) & 0xFFFF) / 32768.0) - 1.0;
  }

  function generateDemoFrame(L, R, N, sr) {
    const bps = demoBpm / 60.0;
    if (demoSource === 'file' && loadedFileBuffer) {
      const cL = loadedFileBuffer.getChannelData(0);
      const cR = loadedFileBuffer.numberOfChannels > 1 ? loadedFileBuffer.getChannelData(1) : cL;
      for (let i = 0; i < N; i++) {
        L[i] = cL[fileReadCursor % cL.length] * 0.72;
        R[i] = cR[fileReadCursor % cR.length] * 0.72;
        fileReadCursor = (fileReadCursor + 1) % cL.length;
      }
      return;
    }
    for (let i = 0; i < N; i++) {
      const t = samplePhaseSec;
      const bar = (t * bps) % 4.0;
      const q = bar % 1.0;
      let sL = 0, sR = 0;

      if (demoSource === 'vocal') {
        const phraseEnv = (bar < 2.2) ? Math.sin((bar / 2.2) * Math.PI) : 0.0;
        const vib = Math.sin(2 * Math.PI * 5.2 * t) * 4.0;
        const f0 = (bar < 1.0 ? 293.66 : 329.63) + vib;
        const phr = 0.24 * phraseEnv * (Math.sin(2 * Math.PI * f0 * t) + 0.55 * Math.sin(2 * Math.PI * f0 * 2 * t) + 0.30 * Math.sin(2 * Math.PI * f0 * 3 * t));
        const air = 0.03 * phraseEnv * nextWhiteNoise();
        sL = phr + air; sR = phr - 0.5 * air;
      } else if (demoSource === 'drum') {
        const kEnv = Math.exp(-q * 12.0);
        const kick = 0.52 * kEnv * Math.sin(2 * Math.PI * (52 + 125 * Math.exp(-q * 36)) * t);
        const snareOn = (Math.abs(bar - 1.0) < 0.25 || Math.abs(bar - 3.0) < 0.25);
        const snP = snareOn ? (bar % 1.0) : 1.0;
        const snare = snareOn ? (0.34 * Math.exp(-snP * 18) * (nextWhiteNoise() * 0.65 + Math.sin(2 * Math.PI * 195 * t) * 0.5)) : 0;
        const hat = (q > 0.48 && q < 0.58) ? 0.08 * Math.exp(-(q - 0.48) * 40) * nextWhiteNoise() : 0;
        sL = kick + snare + hat; sR = kick + snare * 0.9 - hat;
      } else if (demoSource === 'piano') {
        const step = Math.floor(bar * 2) % 8;
        const notes = [261.63, 329.63, 392.00, 493.88, 440.00, 392.00, 329.63, 293.66];
        const env = Math.exp(-((bar * 2) % 1.0) * 4.5);
        const f = notes[step];
        sL = 0.28 * env * (Math.sin(2 * Math.PI * f * t) + 0.42 * Math.sin(4 * Math.PI * f * t) + 0.16 * Math.sin(6 * Math.PI * f * t));
        sR = 0.28 * env * (Math.sin(2 * Math.PI * (f * 1.001) * t) + 0.38 * Math.sin(4 * Math.PI * f * t));
      } else if (demoSource === 'synth') {
        const padEnv = 0.55 + 0.45 * Math.sin(0.5 * Math.PI * bar);
        sL = 0.14 * padEnv * (Math.sin(2 * Math.PI * 220 * t) + 0.8 * Math.sin(2 * Math.PI * 329.63 * t) + 0.6 * Math.sin(2 * Math.PI * 493.88 * t));
        sR = 0.14 * padEnv * (Math.sin(2 * Math.PI * 220.9 * t) + 0.8 * Math.sin(2 * Math.PI * 328.9 * t) + 0.6 * Math.sin(2 * Math.PI * 494.7 * t));
      } else { // guitar
        const st = Math.floor(bar * 2) % 4;
        const freqs = [196.0, 246.94, 293.66, 392.0];
        const env = Math.exp(-((bar * 2) % 1.0) * 6.5);
        const f = freqs[st];
        sL = 0.30 * env * (Math.sin(2 * Math.PI * f * t) + 0.45 * Math.sin(4 * Math.PI * f * t));
        sR = 0.28 * env * (Math.sin(2 * Math.PI * (f * 1.002) * t) + 0.40 * Math.sin(4 * Math.PI * f * t));
      }
      L[i] = sL; R[i] = sR;
      samplePhaseSec += 1.0 / sr;
      beatPos = t * bps;
    }
  }

  function processAudioBlock(ev) {
    const outL = ev.outputBuffer.getChannelData(0);
    const outR = ev.outputBuffer.getChannelData(1);
    const N = outL.length;
    const sr = ev.outputBuffer.sampleRate || 48000;
    if (!isPlaying) { outL.fill(0); outR.fill(0); return; }

    const t0 = performance.now();
    const dryL = new Float32Array(N), dryR = new Float32Array(N);
    generateDemoFrame(dryL, dryR, N, sr);

    // Track dry input profile for Live Acoustic Match (F#7)
    let drySq = 0, dryPk = 0;
    for (let i = 0; i < N; i++) {
      const m = 0.5 * (dryL[i] + dryR[i]);
      drySq += m * m;
      const a = Math.abs(m);
      if (a > dryPk) dryPk = a;
    }
    const blockRms = Math.sqrt(drySq / N);
    dryStats.rms = 0.9 * dryStats.rms + 0.1 * blockRms;
    dryStats.peak = 0.9 * dryStats.peak + 0.1 * dryPk;
    dryStats.crest = dryStats.rms > 1e-4 ? dryStats.peak / dryStats.rms : 1.0;

    if (wasmReady && wasmExports) {
      refreshWasmViews();
      let off = 0;
      while (off < N) {
        const chunk = Math.min(wasmMaxFrames, N - off);
        if (wasmExports.sonore_set_transport) {
          wasmExports.sonore_set_transport(demoBpm, beatPos + (off / sr) * (demoBpm / 60), 1);
        }
        const inBase = wasmInPtr >> 2;
        const outBase = wasmOutPtr >> 2;
        for (let i = 0; i < chunk; i++) {
          wasmF32[inBase + i] = dryL[off + i];
          wasmF32[inBase + wasmMaxFrames + i] = dryR[off + i];
        }
        wasmExports.sonore_process(chunk);
        for (let i = 0; i < chunk; i++) {
          outL[off + i] = wasmF32[outBase + i];
          outR[off + i] = wasmF32[outBase + wasmMaxFrames + i];
        }
        off += chunk;
      }
    } else {
      outL.set(dryL); outR.set(dryR);
    }

    let pkOut = 0, sumSqOut = 0;
    for (let i = 0; i < N; i++) {
      const mOut = 0.5 * (outL[i] + outR[i]);
      const mIn = 0.5 * (dryL[i] + dryR[i]);
      fftRingIn[fftWritePos] = mIn;
      fftRingOut[fftWritePos] = mOut;
      fftWritePos = (fftWritePos + 1) % FFT_SIZE;
      const a = Math.max(Math.abs(outL[i]), Math.abs(outR[i]));
      if (a > pkOut) pkOut = a;
      sumSqOut += mOut * mOut;
    }
    fftSampleAccum += N;

    curCpu = Math.min(1.5, (performance.now() - t0) / Math.max(0.5, (N / sr) * 1000));
    if (curCpu > curCpuPeak) curCpuPeak = curCpu;
    if (curCpu > 1.0) curXruns++;
    curLevel = Math.min(1, pkOut);
    curDb = pkOut > 1e-6 ? 20 * Math.log10(pkOut) : -100;
    const rmsDb = Math.sqrt(sumSqOut / Math.max(1, N)) > 1e-6 ? 20 * Math.log10(Math.sqrt(sumSqOut / Math.max(1, N))) : -90;
    curVu = Math.max(0, Math.min(1, (rmsDb + 20) / 23));
    curGr = wasmExports && wasmExports.sonore_gain_reduction ? wasmExports.sonore_gain_reduction() : 0;

    levelCbs.forEach((cb) => { try { cb(curLevel, curDb); } catch (_) {} });
    vuCbs.forEach((cb) => { try { cb(curVu); } catch (_) {} });
    grCbs.forEach((cb) => { try { cb(curGr); } catch (_) {} });
    cpuCbs.forEach((cb) => { try { cb(curCpu, curCpuPeak, curXruns); } catch (_) {} });

    if (fftSampleAccum >= 1536) {
      fftSampleAccum = 0;
      lastSpecOut = computeLogSpectrum256(fftRingOut, fftWritePos, sr);
      lastSpecIn = computeLogSpectrum256(fftRingIn, fftWritePos, sr);
      // Update spectral centroid estimate from dry spectrum
      let weighted = 0, tot = 1e-6;
      for (let b = 0; b < 256; b++) { weighted += (b / 255) * lastSpecIn[b]; tot += lastSpecIn[b]; }
      dryStats.centroidNorm = weighted / tot;
      specCbs.forEach((cb) => { try { cb(lastSpecOut, lastSpecIn, sr); } catch (_) {} });
    }
  }

  async function ensureAudioGraph() {
    if (audioCtx) {
      if (audioCtx.state === 'suspended') { try { await audioCtx.resume(); } catch (_) {} }
      return audioCtx;
    }
    const Ctx = root.AudioContext || root.webkitAudioContext;
    if (!Ctx) return null;
    audioCtx = new Ctx();
    if (audioCtx.state === 'suspended') { try { await audioCtx.resume(); } catch (_) {} }
    if (!wasmExports) await loadWasmModule(audioCtx.sampleRate);
    else if (wasmSampleRate !== audioCtx.sampleRate) {
      wasmSampleRate = audioCtx.sampleRate;
      wasmExports.sonore_init(wasmSampleRate);
    }
    scriptNode = audioCtx.createScriptProcessor(1024, 2, 2);
    scriptNode.onaudioprocess = processAudioBlock;
    scriptNode.connect(audioCtx.destination);
    return audioCtx;
  }

  const demoApi = {
    isPlaying: () => isPlaying,
    async play() { await ensureAudioGraph(); isPlaying = true; return true; },
    stop() {
      isPlaying = false; curLevel = 0; curDb = -100; curVu = 0; curGr = 0;
      levelCbs.forEach((cb) => { try { cb(0, -100); } catch (_) {} });
      vuCbs.forEach((cb) => { try { cb(0); } catch (_) {} });
      grCbs.forEach((cb) => { try { cb(0); } catch (_) {} });
    },
    async toggle() { return isPlaying ? (demoApi.stop(), false) : demoApi.play(); },
    setBpm(b) { demoBpm = Math.max(50, Math.min(220, Number(b) || 118)); },
    getBpm: () => demoBpm,
    setSource(src) { demoSource = src || 'vocal'; },
    getSource: () => demoSource,
    async loadFile(file) {
      if (!file) return false;
      const ctx = await ensureAudioGraph();
      if (!ctx) return false;
      loadedFileBuffer = await ctx.decodeAudioData(await file.arrayBuffer());
      fileReadCursor = 0; demoSource = 'file';
      if (!isPlaying) await demoApi.play();
      return true;
    },
    getBeatPos: () => beatPos
  };

  // Parameter Lock Section Map (DOM Pitfall #5 fix: locked groups never overwritten on preset load)
  const LOCK_GROUPS = [
    [21, 22, 23, 24, 25, 26, 27],               // bit 0: Output & Mix
    [19, 32, 33, 34, 35, 51, 52, 53],           // bit 1: Cortical Clarity & Conditioning
    [28, 29, 36, 37, 38, 39, 40, 41, 42],       // bit 2: Stage, Atmosphere & Spatial
    [54, 55, 56, 57]                            // bit 3: Tempo & Groove
  ];

  const bridge = {
    name: 'Vibreit',
    vendor: 'Stoneridge',
    isWasmDemo: true,
    params,
    presets: (cat.PRESETS || []).map((p) => p.name),
    demo: demoApi,

    get(ref) { const idx = resolveParamIdx(ref); return idx >= 0 ? params[idx].value : undefined; },
    set(ref, value) {
      const idx = resolveParamIdx(ref);
      if (idx < 0 || params[idx].readOnly) return;
      const v = snapPlain(idx, value);
      params[idx].value = v;
      syncAllParamsToWasm();
      schedulePersist();
      const map = valuesMap();
      changeCbs.forEach((cb) => { try { cb(map, idx, v); } catch (_) {} });
    },
    begin() {},
    end() {},
    on(cb) { if (typeof cb === 'function') changeCbs.add(cb); },
    onLevel(cb) { if (typeof cb === 'function') levelCbs.add(cb); },
    onVU(cb) { if (typeof cb === 'function') vuCbs.add(cb); },
    onGR(cb) { if (typeof cb === 'function') grCbs.add(cb); },
    onSpectrum(cb) { if (typeof cb === 'function') specCbs.add(cb); },
    onCpu(cb) { if (typeof cb === 'function') cpuCbs.add(cb); },
    get level() { return curLevel; },
    get db() { return curDb; },
    get vu() { return curVu; },
    get gr() { return curGr; },
    get spectrumFrame() { return lastSpecOut ? { out: lastSpecOut, in: lastSpecIn, sr: wasmSampleRate } : null; },
    get sampleRate() { return wasmSampleRate; },
    get cpu() { return curCpu; },
    get cpuPeak() { return curCpuPeak; },
    get xruns() { return curXruns; },

    loadPreset(idx) {
      const p = (cat.PRESETS || [])[idx];
      if (!p || !Array.isArray(p.values)) return;
      const lockedSet = new Set();
      for (let b = 0; b < LOCK_GROUPS.length; b++) {
        if ((lockedSectionMask & (1 << b)) !== 0) {
          LOCK_GROUPS[b].forEach((pi) => lockedSet.add(pi));
        }
      }
      for (let i = 0; i < params.length; i++) {
        if (lockedSet.has(i)) continue;
        const raw = i < p.values.length ? p.values[i] : params[i].default;
        params[i].value = snapPlain(i, raw);
      }
      syncAllParamsToWasm();
      schedulePersist();
      const map = valuesMap();
      changeCbs.forEach((cb) => { try { cb(map, -1, 0); } catch (_) {} });
    },

    format(ref, value) {
      const idx = resolveParamIdx(ref);
      if (idx < 0) return '';
      const p = params[idx];
      const v = value === undefined ? p.value : Number(value);
      if (p.names && p.names.length) {
        const k = Math.max(0, Math.min(p.names.length - 1, Math.round(v - p.min)));
        return p.names[k] || String(v);
      }
      if (p.unit === 'Hz' && v >= 1000) return (v / 1000).toFixed(2) + ' kHz';
      if (p.unit === 's') return v.toFixed(v >= 10 ? 1 : 2) + ' s';
      return v.toFixed(Math.abs(p.max - p.min) >= 100 ? 0 : 1) + (p.unit ? ' ' + p.unit : '');
    },

    toNormalised(ref, value) {
      const idx = resolveParamIdx(ref);
      if (idx < 0) return 0;
      const p = params[idx];
      const span = p.max - p.min;
      if (!(span > 0)) return 0;
      const lin = Math.max(0, Math.min(1, ((value === undefined ? p.value : Number(value)) - p.min) / span));
      return (p.step > 1 || Math.abs(p.skew - 1) < 1e-5) ? lin : Math.pow(lin, p.skew);
    },

    fromNormalised(ref, norm) {
      const idx = resolveParamIdx(ref);
      if (idx < 0) return 0;
      const p = params[idx];
      const t = Math.max(0, Math.min(1, Number(norm) || 0));
      const span = p.max - p.min;
      if (!(span > 0)) return p.min;
      const unskewed = (p.step > 1 || Math.abs(p.skew - 1) < 1e-5) ? t : Math.pow(t, 1 / p.skew);
      return snapPlain(idx, p.min + unskewed * span);
    },

    get state() { return Object.assign({}, stateBag); },
    onState(cb) { if (typeof cb === 'function') { stateCbs.add(cb); try { cb(Object.assign({}, stateBag)); } catch (_) {} } },
    setStateKey(k, val) {
      stateBag[k] = String(val);
      if (k === 'vibreit_locks') lockedSectionMask = parseInt(val, 10) || 0;
      schedulePersist();
      const copy = Object.assign({}, stateBag);
      stateCbs.forEach((cb) => { try { cb(copy); } catch (_) {} });
    },
    setLockMask(mask) { bridge.setStateKey('vibreit_locks', String(mask | 0)); }
  };

  root.sonore = bridge;
  root.VIBREIT_HOST = {
    isWasm: true,
    LOCK_GROUPS,
    getAcousticTelemetry(store) {
      const decay = store ? store.get(2) : 2.2;
      return {
        rt60: wasmExports && wasmExports.sonore_rt60 ? wasmExports.sonore_rt60() : decay,
        edt: wasmExports && wasmExports.sonore_edt ? wasmExports.sonore_edt() : decay * 0.85,
        c80: wasmExports && wasmExports.sonore_c80 ? wasmExports.sonore_c80() : 2.4,
        d50: wasmExports && wasmExports.sonore_d50 ? wasmExports.sonore_d50() : 58,
        iacc: wasmExports && wasmExports.sonore_iacc ? wasmExports.sonore_iacc() : 0.28,
        gr: curGr,
        detectedHz: wasmExports && wasmExports.sonore_detected_hz ? wasmExports.sonore_detected_hz() : 0,
        detectedNote: wasmExports && wasmExports.sonore_detected_note ? wasmExports.sonore_detected_note() : -1,
        dryFeatures: { ...dryStats }
      };
    }
  };

  const fireReady = () => { try { root.dispatchEvent(new CustomEvent('sonore:ready')); } catch (_) {} };
  if (typeof document !== 'undefined' && document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', fireReady, { once: true });
  } else {
    setTimeout(fireReady, 0);
  }
})(typeof globalThis !== 'undefined' ? globalThis : window);
