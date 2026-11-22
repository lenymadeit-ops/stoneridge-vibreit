// Stoneridge Vibreit - Shared Control Widgets (Stoneridge Family Parity)
(function (root) {
  'use strict';

  function createParamStore(sonoreBridge) {
    const s = sonoreBridge;
    const cat = root.VIBREIT_CATALOG || { PARAMS: [] };
    const count = Math.max(cat.PARAMS.length, (s && s.params && s.params.length) || 0, 64);
    const values = new Float32Array(count);
    const paramSubs = Array.from({ length: count }, () => new Set());
    const anySubs = new Set();
    let onCommitHook = null;

    function meta(idx) {
      if (cat.PARAMS[idx]) return cat.PARAMS[idx];
      if (s && s.params && s.params[idx]) return s.params[idx];
      return { idx, id: 'p' + idx, label: 'Param ' + idx, unit: '', min: 0, max: 1, default: 0, step: 0, names: [] };
    }

    for (let i = 0; i < count; i++) {
      const m = meta(i);
      const raw = s && typeof s.get === 'function' ? s.get(i) : undefined;
      values[i] = Number.isFinite(raw) ? raw : m.default;
    }

    function notify(idx, v) {
      if (paramSubs[idx]) paramSubs[idx].forEach((fn) => { try { fn(v, idx); } catch (_) {} });
      anySubs.forEach((fn) => { try { fn(idx, v); } catch (_) {} });
    }

    function get(idx) {
      return idx >= 0 && idx < count ? values[idx] : 0;
    }

    function set(idx, val) {
      if (idx < 0 || idx >= count) return;
      const m = meta(idx);
      let clamped = Math.max(m.min, Math.min(m.max, Number(val)));
      if (!Number.isFinite(clamped)) clamped = m.default;
      if (m.step > 1) {
        const stepSize = (m.max - m.min) / (m.step - 1);
        clamped = m.min + Math.round((clamped - m.min) / stepSize) * stepSize;
      }
      if (Math.abs(values[idx] - clamped) < 1e-6) return;
      values[idx] = clamped;
      if (s && typeof s.set === 'function') s.set(idx, clamped);
      notify(idx, clamped);
    }

    function begin(idx) {
      if (s && typeof s.begin === 'function') s.begin(idx);
    }

    function end(idx) {
      if (s && typeof s.end === 'function') s.end(idx);
    }

    function snapshot() {
      return new Float32Array(values);
    }

    function applySnapshot(snap) {
      if (!snap) return;
      for (let i = 0; i < count && i < snap.length; i++) {
        begin(i);
        set(i, snap[i]);
        end(i);
      }
    }

    function commitEdit(desc, beforeSnap, afterSnap) {
      if (typeof onCommitHook === 'function') {
        onCommitHook(desc, beforeSnap, afterSnap);
      }
    }

    function setDiscrete(idx, val, desc) {
      const before = snapshot();
      begin(idx);
      set(idx, val);
      end(idx);
      const after = snapshot();
      if (Math.abs(after[idx] - before[idx]) > 1e-6) {
        commitEdit(desc || ('Set ' + meta(idx).label), before, after);
      }
    }

    function attach(bridge) {
      if (!bridge || typeof bridge.on !== 'function') return;
      bridge.on((map) => {
        if (!map) return;
        for (let i = 0; i < count; i++) {
          const m = meta(i);
          const raw = map[i] !== undefined ? map[i] : map[m.id];
          if (raw !== undefined && Number.isFinite(raw) && Math.abs(raw - values[i]) > 1e-5) {
            values[i] = raw;
            notify(i, raw);
          }
        }
      });
    }

    function norm(idx, v) {
      if (s && typeof s.toNormalised === 'function') {
        return s.toNormalised(idx, v === undefined ? get(idx) : v);
      }
      const m = meta(idx);
      const span = m.max - m.min;
      return span > 0 ? Math.max(0, Math.min(1, ((v === undefined ? get(idx) : v) - m.min) / span)) : 0;
    }

    function fromNorm(idx, t) {
      if (s && typeof s.fromNormalised === 'function') {
        return s.fromNormalised(idx, t);
      }
      const m = meta(idx);
      const c = Math.max(0, Math.min(1, Number(t) || 0));
      return m.min + c * (m.max - m.min);
    }

    function format(idx, v) {
      if (s && typeof s.format === 'function') {
        return s.format(idx, v === undefined ? get(idx) : v);
      }
      const m = meta(idx);
      const val = v === undefined ? get(idx) : v;
      if (m.names && m.names.length) {
        const k = Math.max(0, Math.min(m.names.length - 1, Math.round(val - m.min)));
        return m.names[k];
      }
      if (m.unit === 'Hz' && val >= 1000) return (val / 1000).toFixed(2) + ' kHz';
      if (m.unit === 's') return val.toFixed(val >= 10 ? 1 : 2) + ' s';
      return val.toFixed(Math.abs(m.max - m.min) >= 100 ? 0 : 1) + (m.unit ? ' ' + m.unit : '');
    }

    function openContextMenu(idx, x, y) {
      if (s && typeof s.contextMenu === 'function') s.contextMenu(idx, x, y);
    }

    return {
      count, meta, attach, get, set, begin, end, setDiscrete, commitEdit,
      snapshot, applySnapshot, norm, fromNorm, format, openContextMenu,
      subscribeParam(idx, fn) { if (paramSubs[idx]) paramSubs[idx].add(fn); return () => paramSubs[idx] && paramSubs[idx].delete(fn); },
      subscribeAny(fn) { anySubs.add(fn); return () => anySubs.delete(fn); },
      setCommitHook(fn) { onCommitHook = fn; }
    };
  }

  // Event-Driven Dirty-Flag Dial Scheduler (0% idle CPU)
  const activeDials = new Set();
  const dirtyDials = new Set();
  let rafId = null;

  function flushDirtyDials() {
    rafId = null;
    if (dirtyDials.size === 0) return;
    if (typeof document !== 'undefined' && document.hidden) return;
    const batch = Array.from(dirtyDials);
    dirtyDials.clear();
    for (let i = 0; i < batch.length; ++i) batch[i].paint(0);
  }

  function markDialDirty(dial) {
    if (!activeDials.has(dial)) return;
    dirtyDials.add(dial);
    if (!rafId && typeof root.requestAnimationFrame === 'function') {
      rafId = root.requestAnimationFrame(flushDirtyDials);
    }
  }

  let dragTooltipEl = null;
  const knobCapCache = new Map();
  function getKnobCapSprite(size, dpr, useLightInkTrack) {
    const key = `${size}_${dpr}_${useLightInkTrack ? 1 : 0}`;
    if (knobCapCache.has(key)) return knobCapCache.get(key);
    const c = document.createElement('canvas');
    const px = Math.round(size * dpr);
    c.width = px;
    c.height = px;
    const gctx = c.getContext('2d');
    if (gctx) {
      gctx.scale(dpr, dpr);
      const cx = size * 0.5;
      const cy = size * 0.5;
      const knobR = size * 0.305;
      const trackR = size * 0.405;
      const startAng = Math.PI * 0.75;
      const sweepTotal = Math.PI * 1.5;

      // Static ambient skirt
      const skirtG = gctx.createRadialGradient(cx, cy, knobR * 0.35, cx, cy, knobR * 1.45);
      if (useLightInkTrack) {
        skirtG.addColorStop(0, 'rgba(126, 200, 239, 0.16)');
        skirtG.addColorStop(1, 'rgba(126, 200, 239, 0)');
      } else {
        skirtG.addColorStop(0, 'rgba(10, 13, 20, 0.24)');
        skirtG.addColorStop(0.55, 'rgba(24, 30, 42, 0.10)');
        skirtG.addColorStop(1, 'rgba(10, 14, 22, 0)');
      }
      gctx.fillStyle = skirtG;
      gctx.beginPath();
      gctx.arc(cx, cy, knobR * 1.45, 0, Math.PI * 2);
      gctx.fill();

      // Track background
      gctx.lineCap = 'round';
      gctx.lineWidth = size >= 46 ? 2.6 : 2.1;
      gctx.strokeStyle = useLightInkTrack ? 'rgba(255, 255, 255, 0.14)' : 'rgba(110, 125, 148, 0.28)';
      gctx.beginPath();
      gctx.arc(cx, cy, trackR, startAng, startAng + sweepTotal);
      gctx.stroke();

      // Tactile Obsidian Cap
      const capGrad = gctx.createRadialGradient(cx - knobR * 0.28, cy - knobR * 0.32, knobR * 0.08, cx, cy, knobR);
      capGrad.addColorStop(0, '#2a3240');
      capGrad.addColorStop(0.55, '#11151d');
      capGrad.addColorStop(1, '#06080b');
      gctx.fillStyle = capGrad;
      gctx.beginPath();
      gctx.arc(cx, cy, knobR, 0, Math.PI * 2);
      gctx.fill();
    }
    knobCapCache.set(key, c);
    return c;
  }

  function showDragTooltip(x, y, label, valText) {
    if (typeof document === 'undefined' || !document.body) return;
    if (!dragTooltipEl) {
      dragTooltipEl = document.createElement('div');
      dragTooltipEl.className = 'dial-drag-tooltip';
      document.body.appendChild(dragTooltipEl);
    }
    dragTooltipEl.textContent = label + ': ' + valText;
    dragTooltipEl.style.display = 'block';
    const vw = root.innerWidth || 1280;
    const vh = root.innerHeight || 800;
    dragTooltipEl.style.left = Math.max(8, Math.min(vw - 165, x + 14)) + 'px';
    dragTooltipEl.style.top = Math.max(8, Math.min(vh - 34, y - 28)) + 'px';
  }

  function hideDragTooltip() {
    if (dragTooltipEl) dragTooltipEl.style.display = 'none';
  }

  function createSmokyDial(store, opts) {
    const {
      paramIdx,
      label,
      size = 44,
      darkOled = false,
      accent = '#7ec8ef',
      compactVal = false,
      onChange = null
    } = opts;

    const unit = document.createElement('div');
    unit.className = 'dial-unit' + (darkOled ? ' dark-oled' : '');

    const canvas = document.createElement('canvas');
    canvas.className = 'dial-canvas';
    canvas.style.width = size + 'px';
    canvas.style.height = size + 'px';

    const lblEl = document.createElement('div');
    lblEl.className = 'dial-lbl smoky-text';
    lblEl.textContent = label || store.meta(paramIdx).label;

    const valEl = document.createElement('div');
    valEl.className = 'dial-val';
    const meta = store.meta(paramIdx);
    const canType = !meta.readOnly && !(meta.names && meta.names.length);
    if (canType) {
      valEl.classList.add('editable');
      valEl.title = 'Click to type exact value';
    }

    unit.appendChild(canvas);
    unit.appendChild(lblEl);
    unit.appendChild(valEl);

    const seed = (paramIdx * 1.6180339 + 0.37) % 6.283185;
    const isBipolar = meta.min < 0 && meta.max > 0;
    let isHovered = false;
    let isDragging = false;
    let dragStartY = 0;
    let dragStartNorm = 0;
    let dragStartVal = store.get(paramIdx);
    let dragBeforeSnap = null;
    let wasConnected = false;

    function updateText() {
      const v = store.get(paramIdx);
      let txt = store.format(paramIdx, v);
      if (compactVal) {
        txt = txt.replace(' kHz', 'k').replace(' Hz', '').replace(' dB', 'dB').replace(' ms', 'ms');
      }
      valEl.textContent = txt;
      if (typeof onChange === 'function') onChange(v);
    }

    if (canType) {
      valEl.addEventListener('click', (e) => {
        e.stopPropagation();
        if (valEl.querySelector('input')) return;
        const inp = document.createElement('input');
        inp.type = 'number';
        inp.className = 'dial-inline-input';
        inp.min = String(meta.min);
        inp.max = String(meta.max);
        inp.step = meta.step > 0 ? String((meta.max - meta.min) / Math.max(1, meta.step - 1)) : 'any';
        const curV = store.get(paramIdx);
        inp.value = String(Math.abs(curV) >= 100 ? Math.round(curV) : Number(curV.toFixed(2)));
        valEl.textContent = '';
        valEl.appendChild(inp);
        inp.focus();
        inp.select();

        let done = false;
        const finishType = (commit) => {
          if (done) return;
          done = true;
          const typed = parseFloat(inp.value);
          inp.remove();
          if (commit && Number.isFinite(typed)) {
            const clamped = Math.max(meta.min, Math.min(meta.max, typed));
            store.setDiscrete(paramIdx, clamped, 'Type ' + meta.label);
          }
          updateText();
        };
        inp.addEventListener('keydown', (ke) => {
          ke.stopPropagation();
          if (ke.key === 'Enter') { ke.preventDefault(); finishType(true); }
          else if (ke.key === 'Escape') { ke.preventDefault(); finishType(false); }
        });
        inp.addEventListener('blur', () => finishType(true));
        inp.addEventListener('click', (ce) => ce.stopPropagation());
      });
    }

    function paint(timeSec) {
      if (!canvas.isConnected) {
        if (wasConnected) { activeDials.delete(dialHandle); dirtyDials.delete(dialHandle); }
        return;
      }
      wasConnected = true;
      const dpr = Math.min(2, Math.max(1, root.devicePixelRatio || 1));
      const px = Math.round(size * dpr);
      if (canvas.width !== px || canvas.height !== px) {
        canvas.width = px;
        canvas.height = px;
      }
      const ctx = canvas.getContext('2d');
      if (!ctx) return;

      const isObsidianTheme = typeof document !== 'undefined' &&
        document.documentElement.getAttribute('data-theme') === 'obsidian';
      const useLightInkTrack = darkOled || isObsidianTheme;

      ctx.save();
      ctx.scale(dpr, dpr);
      ctx.clearRect(0, 0, size, size);

      const cx = size * 0.5;
      const cy = size * 0.5;
      const knobR = size * 0.305;
      const trackR = size * 0.405;
      const startAng = Math.PI * 0.75;
      const sweepTotal = Math.PI * 1.5;
      const n = store.norm(paramIdx);
      const angle = startAng + n * sweepTotal;

      // Blit cached static skirt + track + obsidian cap sprite
      const sprite = getKnobCapSprite(size, dpr, useLightInkTrack);
      ctx.drawImage(sprite, 0, 0, size, size);

      if (isHovered || isDragging) {
        const swirlBoost = isDragging ? 2.1 : 1.45;
        const theta = seed + timeSec * 0.75 * swirlBoost;
        const sx = cx + Math.cos(theta) * (knobR * 0.18);
        const sy = cy + Math.sin(theta * 1.17) * (knobR * 0.18);
        const plumeR = knobR * 1.38;
        const g = ctx.createRadialGradient(sx, sy, knobR * 0.4, sx, sy, plumeR);
        g.addColorStop(0, useLightInkTrack ? 'rgba(126, 200, 239, 0.20)' : 'rgba(10, 14, 22, 0.22)');
        g.addColorStop(1, 'rgba(10, 14, 22, 0)');
        ctx.fillStyle = g;
        ctx.beginPath();
        ctx.arc(sx, sy, plumeR, 0, Math.PI * 2);
        ctx.fill();
      }

      // Active Value Arc
      ctx.lineCap = 'round';
      ctx.lineWidth = size >= 46 ? 2.6 : 2.1;
      ctx.strokeStyle = useLightInkTrack ? accent : '#0a0d13';
      ctx.beginPath();
      if (isBipolar) {
        const zeroNorm = store.norm(paramIdx, 0);
        const zeroAng = startAng + zeroNorm * sweepTotal;
        ctx.arc(cx, cy, trackR, Math.min(zeroAng, angle), Math.max(zeroAng, angle));
      } else if (n > 0.002) {
        ctx.arc(cx, cy, trackR, startAng, angle);
      }
      ctx.stroke();

      ctx.strokeStyle = isDragging || isHovered ? 'rgba(255, 255, 255, 0.45)' : 'rgba(255, 255, 255, 0.16)';
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.arc(cx, cy, knobR - 0.5, 0, Math.PI * 2);
      ctx.stroke();

      // Pointer line
      ctx.strokeStyle = useLightInkTrack ? accent : '#f5f8fc';
      ctx.lineWidth = size >= 46 ? 2.1 : 1.75;
      ctx.beginPath();
      ctx.moveTo(cx + Math.cos(angle) * (knobR * 0.28), cy + Math.sin(angle) * (knobR * 0.28));
      ctx.lineTo(cx + Math.cos(angle) * (knobR * 0.88), cy + Math.sin(angle) * (knobR * 0.88));
      ctx.stroke();

      ctx.restore();
    }

    const dialHandle = {
      el: unit,
      paint,
      destroy() {
        activeDials.delete(dialHandle);
        dirtyDials.delete(dialHandle);
        unsub();
      }
    };

    const unsub = store.subscribeParam(paramIdx, () => {
      updateText();
      markDialDirty(dialHandle);
    });
    updateText();
    activeDials.add(dialHandle);
    paint(0);

    canvas.addEventListener('pointerenter', () => { isHovered = true; markDialDirty(dialHandle); });
    canvas.addEventListener('pointerleave', () => { isHovered = false; markDialDirty(dialHandle); });
    canvas.addEventListener('pointerdown', (e) => {
      if (e.button === 2) return;
      e.preventDefault();
      e.stopPropagation();
      isDragging = true;
      dragStartY = e.clientY;
      dragStartNorm = store.norm(paramIdx);
      dragStartVal = store.get(paramIdx);
      dragBeforeSnap = store.snapshot();
      if (canvas.setPointerCapture) { try { canvas.setPointerCapture(e.pointerId); } catch (_) {} }
      store.begin(paramIdx);
      showDragTooltip(e.clientX, e.clientY, lblEl.textContent, store.format(paramIdx));
    });
    canvas.addEventListener('pointermove', (e) => {
      if (!isDragging) return;
      const dy = dragStartY - e.clientY;
      const rangePx = e.shiftKey ? 480 : 145;
      const nextNorm = Math.max(0, Math.min(1, dragStartNorm + dy / rangePx));
      store.set(paramIdx, store.fromNorm(paramIdx, nextNorm));
      showDragTooltip(e.clientX, e.clientY, lblEl.textContent, store.format(paramIdx));
    });

    function finishDrag(e) {
      if (!isDragging) return;
      isDragging = false;
      hideDragTooltip();
      if (e && canvas.releasePointerCapture) { try { canvas.releasePointerCapture(e.pointerId); } catch (_) {} }
      store.end(paramIdx);
      const afterVal = store.get(paramIdx);
      if (dragBeforeSnap && Math.abs(afterVal - dragStartVal) > 1e-6) {
        store.commitEdit(meta.label, dragBeforeSnap, store.snapshot());
      }
      dragBeforeSnap = null;
    }

    canvas.addEventListener('pointerup', finishDrag);
    canvas.addEventListener('pointercancel', finishDrag);
    canvas.addEventListener('dblclick', (e) => {
      e.preventDefault();
      e.stopPropagation();
      store.setDiscrete(paramIdx, meta.default, 'Reset ' + meta.label);
    });
    canvas.addEventListener('wheel', (e) => {
      e.preventDefault();
      e.stopPropagation();
      const prevSnap = store.snapshot();
      const stepDelta = meta.step > 0 ? (1 / Math.max(1, meta.step - 1)) : (e.shiftKey ? 0.004 : 0.02);
      const dir = e.deltaY < 0 ? 1 : -1;
      const nextNorm = Math.max(0, Math.min(1, store.norm(paramIdx) + dir * stepDelta));
      store.begin(paramIdx);
      store.set(paramIdx, store.fromNorm(paramIdx, nextNorm));
      store.end(paramIdx);
      const nextSnap = store.snapshot();
      if (Math.abs(nextSnap[paramIdx] - prevSnap[paramIdx]) > 1e-6) {
        store.commitEdit(meta.label, prevSnap, nextSnap);
      }
    }, { passive: false });
    canvas.addEventListener('contextmenu', (e) => {
      e.preventDefault();
      e.stopPropagation();
      store.openContextMenu(paramIdx, e.clientX, e.clientY);
    });

    return dialHandle;
  }

  function createSegmentedPills(store, paramIdx, labelsOverride) {
    const meta = store.meta(paramIdx);
    const names = labelsOverride || meta.names || [];
    const wrap = document.createElement('div');
    wrap.className = 'insp-modes-row';
    const buttons = [];

    names.forEach((name, idx) => {
      const btn = document.createElement('button');
      btn.type = 'button';
      btn.className = 'seg-pill-btn';
      btn.textContent = name;
      btn.addEventListener('click', (e) => {
        e.stopPropagation();
        store.setDiscrete(paramIdx, idx, meta.label + ' -> ' + name);
      });
      btn.addEventListener('contextmenu', (e) => {
        e.preventDefault();
        e.stopPropagation();
        store.openContextMenu(paramIdx, e.clientX, e.clientY);
      });
      wrap.appendChild(btn);
      buttons.push(btn);
    });

    function sync(val) {
      const activeIdx = Math.round(val - meta.min);
      buttons.forEach((b, idx) => b.classList.toggle('active', idx === activeIdx));
    }
    const unsub = store.subscribeParam(paramIdx, sync);
    sync(store.get(paramIdx));

    return { el: wrap, destroy() { unsub(); } };
  }

  root.VIBREIT_WIDGETS = {
    createParamStore,
    createSmokyDial,
    createSegmentedPills,
    _activeDialCount() { return activeDials.size; }
  };

  if (typeof module !== 'undefined' && module.exports) {
    module.exports = root.VIBREIT_WIDGETS;
  }
})(typeof globalThis !== 'undefined' ? globalThis : window);
