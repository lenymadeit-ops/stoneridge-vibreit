// Stoneridge Vibreit - Interactive OLED Acoustic Blueprint & Stereo Meters (0% idle CPU)
(function (root) {
  'use strict';

  function createBlueprintDisplay(canvas, store, getUiState) {
    let dragNode = -1; // t60: 0=sub, 1=lmid, 2=hmid, 3=air, 4=decay | stage: 0=sourceXY
    let beforeSnap = null;
    let rafId = null;
    let cachedW = canvas.clientWidth || 360;
    let cachedH = canvas.clientHeight || 195;
    let bgCacheCanvas = null;
    let bgCacheKey = '';

    if (typeof ResizeObserver !== 'undefined') {
      const ro = new ResizeObserver((entries) => {
        for (const entry of entries) {
          if (entry.contentRect.width > 0 && entry.contentRect.height > 0) {
            cachedW = entry.contentRect.width;
            cachedH = entry.contentRect.height;
            paint();
          }
        }
      });
      ro.observe(canvas);
    }

    function isHiddenOrEco() {
      const st = getUiState ? getUiState() : {};
      return (typeof document !== 'undefined' && document.hidden) || !!st.ecoMode;
    }

    function computeT60AtHz(hz) {
      const decay = store.get(2);
      const subM = store.get(8);
      const lmidM = store.get(9);
      const hmidM = store.get(10);
      const airHz = store.get(11);
      const tempC = store.get(37);
      const hum = store.get(38);
      const airScale = Math.max(0.45, Math.min(1.25, 1.0 + (hum - 50) * 0.002 - Math.abs(tempC - 20) * 0.004));
      const effAir = airHz * airScale;

      let mult = subM;
      if (hz >= 120 && hz < 450) {
        const t = (hz - 120) / 330;
        mult = subM + t * (lmidM - subM);
      } else if (hz >= 450 && hz < 2600) {
        const t = (hz - 450) / 2150;
        mult = lmidM + t * (hmidM - lmidM);
      } else if (hz >= 2600) {
        const airRoll = 1.0 / (1.0 + Math.pow(hz / Math.max(900, effAir), 1.65));
        mult = hmidM * (0.35 + 0.65 * airRoll);
      }
      return Math.max(0.08, Math.min(25.0, decay * mult));
    }

    function freqToX(hz, w) {
      const norm = Math.log10(Math.max(30, Math.min(18000, hz)) / 30) / Math.log10(18000 / 30);
      return 30 + norm * (w - 48);
    }

    function xToFreq(x, w) {
      const norm = Math.max(0, Math.min(1, (x - 30) / Math.max(1, w - 48)));
      return 30 * Math.pow(18000 / 30, norm);
    }

    function t60ToY(t, h) {
      const maxT = Math.max(3.5, Math.min(25.0, store.get(2) * 2.1));
      const norm = Math.max(0, Math.min(1, t / maxT));
      return h - 22 - norm * (h - 42);
    }

    function getT60Nodes(w, h) {
      return [
        { pIdx: 8,  label: 'SUB',  hz: 85,             val: computeT60AtHz(85),    color: '#7ec8ef' },
        { pIdx: 9,  label: 'LMID', hz: 380,            val: computeT60AtHz(380),   color: '#6ce2b2' },
        { pIdx: 10, label: 'HMID', hz: 1900,           val: computeT60AtHz(1900),  color: '#f2b368' },
        { pIdx: 11, label: 'AIR',  hz: store.get(11),  val: computeT60AtHz(store.get(11)), color: '#ff8a73' },
        { pIdx: 2,  label: 'TAIL', hz: 880,            val: store.get(2),          color: '#ffffff' }
      ].map((n) => ({ ...n, x: freqToX(n.hz, w), y: t60ToY(n.val, h) }));
    }

    function evalTailShape(shape, p) {
      if (shape === 1) return p < 0.36 ? 1.0 : 0.05;
      if (shape === 2) return 0.12 + 0.88 * p * p;
      if (shape === 3) {
        if (p < 0.08) return 1.0 - p / 0.08;
        const u = (p - 0.08) / 0.92;
        return u * u * (3 - 2 * u);
      }
      if (shape === 4) {
        const st = Math.floor(p * 8);
        const within = (p * 8) - st;
        const hit = ((st * 5) % 8) < 5;
        return hit ? (1.0 - 0.65 * within) : 0.08;
      }
      return Math.exp(-p * 2.2);
    }

    function paint() {
      const dpr = Math.min(2, Math.max(1, root.devicePixelRatio || 1));
      const w = Math.max(220, cachedW || canvas.clientWidth || 360);
      const h = Math.max(140, cachedH || canvas.clientHeight || 195);
      if (canvas.width !== Math.round(w * dpr) || canvas.height !== Math.round(h * dpr)) {
        canvas.width = Math.round(w * dpr);
        canvas.height = Math.round(h * dpr);
      }
      const ctx = canvas.getContext('2d');
      if (!ctx) return;

      const st = getUiState ? getUiState() : { viewMode: 't60', liveFft: true };
      const viewMode = st.viewMode || 't60';

      ctx.save();
      ctx.scale(dpr, dpr);

      // Cached static Phosphor OLED Background per (w, h, dpr, ecoMode)
      const cacheKey = `${w}x${h}x${dpr}x${st.ecoMode ? 1 : 0}`;
      if (typeof document !== 'undefined' && bgCacheKey !== cacheKey) {
        if (!bgCacheCanvas) bgCacheCanvas = document.createElement('canvas');
        bgCacheCanvas.width = Math.round(w * dpr);
        bgCacheCanvas.height = Math.round(h * dpr);
        const bctx = bgCacheCanvas.getContext('2d');
        if (bctx) {
          bctx.save();
          bctx.scale(dpr, dpr);
          const bg = bctx.createLinearGradient(0, 0, 0, h);
          bg.addColorStop(0, st.ecoMode ? '#06110e' : '#070b11');
          bg.addColorStop(1, st.ecoMode ? '#091813' : '#0c121b');
          bctx.fillStyle = bg;
          bctx.fillRect(0, 0, w, h);
          if (st.ecoMode) {
            bctx.fillStyle = 'rgba(108, 226, 178, 0.88)';
            bctx.font = '700 8.5px monospace';
            bctx.fillText('ECO LOW-POWER MODE', w - 118, 13);
          }
          bctx.restore();
          bgCacheKey = cacheKey;
        }
      }
      if (bgCacheCanvas && bgCacheKey === cacheKey) {
        ctx.drawImage(bgCacheCanvas, 0, 0, w, h);
      } else {
        ctx.fillStyle = st.ecoMode ? '#07140f' : '#090e15';
        ctx.fillRect(0, 0, w, h);
      }

      if (viewMode === 't60') {
        // Log Hz grid
        ctx.strokeStyle = 'rgba(130, 165, 205, 0.12)';
        ctx.fillStyle = 'rgba(175, 198, 224, 0.45)';
        ctx.font = '600 9px monospace';
        ctx.lineWidth = 1;
        [60, 200, 1000, 4000, 12000].forEach((f) => {
          const x = freqToX(f, w);
          ctx.beginPath(); ctx.moveTo(x, 12); ctx.lineTo(x, h - 20); ctx.stroke();
          ctx.fillText(f >= 1000 ? (f / 1000) + 'k' : String(f), x - 8, h - 6);
        });

        // Live FFT overlay when enabled
        const spec = st.liveFft && root.sonore && root.sonore.spectrumFrame;
        if (spec && spec.out) {
          ctx.beginPath();
          for (let i = 0; i < 256; i++) {
            const x = 30 + (i / 255) * (w - 48);
            const y = (h - 22) - spec.out[i] * (h - 42);
            if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
          }
          ctx.strokeStyle = 'rgba(108, 226, 178, 0.45)';
          ctx.lineWidth = 1.4;
          ctx.stroke();
          ctx.lineTo(w - 18, h - 22); ctx.lineTo(30, h - 22); ctx.closePath();
          ctx.fillStyle = 'rgba(108, 226, 178, 0.08)';
          ctx.fill();
        }

        // 5-band T60(f) acoustic curve
        ctx.beginPath();
        const steps = 72;
        for (let i = 0; i <= steps; i++) {
          const x = 30 + (i / steps) * (w - 48);
          const f = xToFreq(x, w);
          const y = t60ToY(computeT60AtHz(f), h);
          if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
        }
        ctx.strokeStyle = '#7ec8ef';
        ctx.lineWidth = 2.3;
        ctx.stroke();
        ctx.lineTo(w - 18, h - 22); ctx.lineTo(30, h - 22); ctx.closePath();
        const areaG = ctx.createLinearGradient(0, 14, 0, h - 22);
        areaG.addColorStop(0, 'rgba(126, 200, 239, 0.24)');
        areaG.addColorStop(1, 'rgba(126, 200, 239, 0.01)');
        ctx.fillStyle = areaG;
        ctx.fill();

        // Draggable T60 nodes
        const nodes = getT60Nodes(w, h);
        nodes.forEach((n, idx) => {
          ctx.beginPath();
          ctx.arc(n.x, n.y, dragNode === idx ? 6.5 : 4.8, 0, Math.PI * 2);
          ctx.fillStyle = '#090d14';
          ctx.fill();
          ctx.lineWidth = 2;
          ctx.strokeStyle = n.color;
          ctx.stroke();
          ctx.fillStyle = 'rgba(235, 244, 255, 0.85)';
          ctx.font = '700 8.5px monospace';
          ctx.fillText(n.label, n.x - 10, n.y - 8);
        });
      } else if (viewMode === 'stage') {
        const sp = Math.round(store.get(0));
        const sizeNorm = Math.max(0.25, Math.min(2.0, store.get(1) * 0.01));
        const distNorm = store.get(4) * 0.01;
        const panNorm = store.get(36) * 0.01;
        const aperture = store.get(44) * 0.01;
        const mic = Math.round(store.get(5));

        const rw = Math.min(w - 44, (w - 44) * (0.48 + 0.25 * sizeNorm));
        const rh = Math.min(h - 68, (h - 68) * (0.55 + 0.22 * sizeNorm));
        const rx = (w - rw) * 0.5;
        const ry = 12;

        // Room enclosure outline (chamfered/curved feel per space)
        ctx.strokeStyle = 'rgba(126, 200, 239, 0.55)';
        ctx.lineWidth = 1.6;
        ctx.fillStyle = 'rgba(126, 200, 239, 0.06)';
        ctx.fillRect(rx, ry, rw, rh);
        ctx.strokeRect(rx, ry, rw, rh);

        // Coupled room door glow
        if (aperture > 0.01) {
          const apH = rh * (0.25 + 0.55 * aperture);
          ctx.strokeStyle = '#f2b368';
          ctx.lineWidth = 3;
          ctx.beginPath();
          ctx.moveTo(rx + rw, ry + (rh - apH) * 0.5);
          ctx.lineTo(rx + rw, ry + (rh + apH) * 0.5);
          ctx.stroke();
        }

        // Virtual Mic Array
        const mx = rx + rw * 0.5;
        const my = ry + rh * (0.34 + 0.52 * distNorm);
        ctx.fillStyle = '#6ce2b2';
        if (mic === 0) { // Decca Tree
          [[-12, 0], [0, -7], [12, 0]].forEach(([ox, oy]) => {
            ctx.beginPath(); ctx.arc(mx + ox, my + oy, 3.2, 0, Math.PI * 2); ctx.fill();
          });
        } else {
          ctx.beginPath(); ctx.arc(mx - 4, my, 3, 0, Math.PI * 2); ctx.arc(mx + 4, my, 3, 0, Math.PI * 2); ctx.fill();
        }
        ctx.fillStyle = 'rgba(108, 226, 178, 0.85)';
        ctx.font = '700 8.5px monospace';
        ctx.fillText(['DECCA', 'ORTF', 'BLUMLEIN'][mic] || 'MIC', mx + 16, my + 3);

        // Draggable Stereo Sound Source
        const sx = rx + rw * (0.5 + 0.34 * panNorm);
        const sy = ry + rh * 0.22;
        ctx.strokeStyle = 'rgba(255, 255, 255, 0.22)';
        ctx.setLineDash([3, 3]);
        ctx.beginPath(); ctx.moveTo(sx, sy); ctx.lineTo(mx, my); ctx.stroke();
        ctx.setLineDash([]);

        ctx.beginPath(); ctx.arc(sx, sy, 6.2, 0, Math.PI * 2);
        ctx.fillStyle = '#7ec8ef'; ctx.fill();
        ctx.strokeStyle = '#ffffff'; ctx.lineWidth = 1.6; ctx.stroke();
        ctx.fillStyle = '#eef5ff';
        ctx.fillText(sp === 2 ? 'EXCITER' : sp === 3 ? 'COIL IN' : 'SRC', sx + 9, sy + 3);

        // Bottom ER Echogram Stems
        const echY = h - 12;
        const baseX = 24;
        const echW = w - 48;
        ctx.strokeStyle = 'rgba(255, 255, 255, 0.14)';
        ctx.beginPath(); ctx.moveTo(baseX, echY); ctx.lineTo(baseX + echW, echY); ctx.stroke();
        const erMix = store.get(6) * 0.01;
        for (let k = 0; k < 14; k++) {
          const tNorm = (k + 0.5) / 14;
          const x = baseX + tNorm * echW;
          const stemH = (1.0 - 0.62 * tNorm) * (22 + 12 * erMix) * (0.6 + 0.4 * Math.abs(Math.sin((k + 1) * (panNorm + 1.4))));
          ctx.strokeStyle = (k & 1) ? '#f2b368' : '#7ec8ef';
          ctx.lineWidth = 2;
          ctx.beginPath(); ctx.moveTo(x, echY); ctx.lineTo(x, echY - stemH); ctx.stroke();
        }
      } else {
        // GROOVE & TAIL curve view
        const tailShape = Math.round(store.get(56));
        const amt = store.get(57) * 0.01;
        ctx.strokeStyle = 'rgba(130, 165, 205, 0.16)';
        ctx.lineWidth = 1;
        for (let b = 0; b <= 4; b++) {
          const x = 24 + (b / 4) * (w - 48);
          ctx.beginPath(); ctx.moveTo(x, 14); ctx.lineTo(x, h - 22); ctx.stroke();
        }
        ctx.beginPath();
        for (let i = 0; i <= 96; i++) {
          const p = i / 96;
          const v = tailShape === 0 ? Math.exp(-p * 2.2) : (1 - amt + amt * evalTailShape(tailShape, (p * 2) % 1));
          const x = 24 + p * (w - 48);
          const y = (h - 24) - Math.max(0, Math.min(1, v)) * (h - 46);
          if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
        }
        ctx.strokeStyle = '#6ce2b2';
        ctx.lineWidth = 2.4;
        ctx.stroke();
        ctx.fillStyle = '#d8e6f6';
        ctx.font = '700 9.5px monospace';
        const names = ['Natural Exp Decay', '80s Gated Cut', 'Reverse Swell Bloom', 'Sidechain Rhythm Pump', 'Euclidean Chop'];
        ctx.fillText(names[tailShape] || 'Tail Curve', 26, 22);
      }

      ctx.restore();
    }

    canvas.addEventListener('pointerdown', (e) => {
      const rect = canvas.getBoundingClientRect();
      const x = e.clientX - rect.left;
      const y = e.clientY - rect.top;
      const st = getUiState ? getUiState() : { viewMode: 't60' };
      beforeSnap = store.snapshot();

      if ((st.viewMode || 't60') === 't60') {
        const nodes = getT60Nodes(rect.width, rect.height);
        let best = -1, bestDist = 20;
        nodes.forEach((n, idx) => {
          const d = Math.hypot(x - n.x, y - n.y);
          if (d < bestDist) { bestDist = d; best = idx; }
        });
        dragNode = best;
        if (dragNode >= 0) {
          store.begin(nodes[dragNode].pIdx);
          if (canvas.setPointerCapture) try { canvas.setPointerCapture(e.pointerId); } catch (_) {}
        }
      } else if (st.viewMode === 'stage') {
        dragNode = 0;
        store.begin(36);
        store.begin(4);
        if (canvas.setPointerCapture) try { canvas.setPointerCapture(e.pointerId); } catch (_) {}
      }
    });

    canvas.addEventListener('pointermove', (e) => {
      if (dragNode < 0) return;
      const rect = canvas.getBoundingClientRect();
      const x = e.clientX - rect.left;
      const y = e.clientY - rect.top;
      const st = getUiState ? getUiState() : { viewMode: 't60' };

      if ((st.viewMode || 't60') === 't60') {
        const maxT = Math.max(3.5, Math.min(25.0, store.get(2) * 2.1));
        const valNorm = Math.max(0.02, Math.min(1.0, ((rect.height - 22) - y) / Math.max(1, rect.height - 42)));
        const targetT = valNorm * maxT;
        if (dragNode === 4) {
          store.set(2, Math.max(0.15, Math.min(25.0, targetT)));
        } else if (dragNode === 3) {
          store.set(11, Math.max(1200, Math.min(18000, xToFreq(x, rect.width))));
        } else {
          const pIdx = [8, 9, 10][dragNode];
          const ratio = targetT / Math.max(0.15, store.get(2));
          store.set(pIdx, ratio);
        }
        paint();
      } else if (st.viewMode === 'stage') {
        const pan = Math.max(-100, Math.min(100, ((x / Math.max(1, rect.width)) - 0.5) * 260));
        const dist = Math.max(0, Math.min(100, (y / Math.max(1, rect.height - 28)) * 115));
        store.set(36, pan);
        store.set(4, dist);
        paint();
      }
    });

    function endDrag(e) {
      if (dragNode < 0) return;
      if (e && canvas.releasePointerCapture) try { canvas.releasePointerCapture(e.pointerId); } catch (_) {}
      const st = getUiState ? getUiState() : { viewMode: 't60' };
      if ((st.viewMode || 't60') === 't60') {
        const pIdx = [8, 9, 10, 11, 2][dragNode];
        if (pIdx !== undefined) store.end(pIdx);
      } else {
        store.end(36);
        store.end(4);
      }
      if (beforeSnap) store.commitEdit('Edit Blueprint Curve', beforeSnap, store.snapshot());
      dragNode = -1;
      beforeSnap = null;
    }
    canvas.addEventListener('pointerup', endDrag);
    canvas.addEventListener('pointercancel', endDrag);

    function startLiveLoop() {
      if (rafId) return;
      let lastDrawMs = 0;
      const tick = (nowMs) => {
        rafId = null;
        if (isHiddenOrEco()) return;
        const st = getUiState ? getUiState() : {};
        const demoPlaying = !!(root.sonore && root.sonore.demo && root.sonore.demo.isPlaying());
        if (!st.liveFft && !demoPlaying) return;
        if (!lastDrawMs || (nowMs - lastDrawMs) >= 50) { // <= 20 FPS overlay cadence
          lastDrawMs = nowMs;
          paint();
        }
        rafId = root.requestAnimationFrame(tick);
      };
      rafId = root.requestAnimationFrame(tick);
    }

    return { paint, startLiveLoop };
  }

  function createStereoMeter(canvas) {
    let peakVal = 0, vuVal = 0, grVal = 0;
    let drawnPeak = -1, drawnVu = -1, drawnGr = -1;
    let cachedW = canvas.clientWidth || 48;
    let cachedH = canvas.clientHeight || 150;
    let cachedGrad = null;
    let cachedGradH = -1;

    if (typeof ResizeObserver !== 'undefined') {
      const ro = new ResizeObserver((entries) => {
        for (const entry of entries) {
          if (entry.contentRect.width > 0 && entry.contentRect.height > 0) {
            cachedW = entry.contentRect.width;
            cachedH = entry.contentRect.height;
            drawnPeak = -1;
            paint();
          }
        }
      });
      ro.observe(canvas);
    }

    function paint() {
      const dpr = Math.min(2, Math.max(1, root.devicePixelRatio || 1));
      const w = Math.max(36, cachedW || canvas.clientWidth || 48);
      const h = Math.max(90, cachedH || canvas.clientHeight || 150);
      if (canvas.width !== Math.round(w * dpr) || canvas.height !== Math.round(h * dpr)) {
        canvas.width = Math.round(w * dpr);
        canvas.height = Math.round(h * dpr);
        cachedGrad = null;
      }
      const ctx = canvas.getContext('2d');
      if (!ctx) return;

      ctx.save();
      ctx.scale(dpr, dpr);
      ctx.fillStyle = '#070a10';
      ctx.fillRect(0, 0, w, h);

      const barW = Math.floor((w - 14) / 3);
      const barH = h - 22;
      const topY = 8;

      if (!cachedGrad || cachedGradH !== barH) {
        cachedGrad = ctx.createLinearGradient(0, topY, 0, topY + barH);
        cachedGrad.addColorStop(0, '#6ce2b2');
        cachedGrad.addColorStop(1, '#3a86b8');
        cachedGradH = barH;
      }

      const drawBar = (x, norm) => {
        ctx.fillStyle = 'rgba(255, 255, 255, 0.08)';
        ctx.fillRect(x, topY, barW, barH);
        const fillH = Math.max(0, Math.min(1, norm)) * barH;
        if (fillH > 0.5) {
          ctx.fillStyle = cachedGrad;
          ctx.fillRect(x, topY + barH - fillH, barW, fillH);
        }
      };

      const gL = Math.max(vuVal, peakVal * 0.92);
      const gR = Math.max(vuVal * 0.96, peakVal * 0.89);
      const grNorm = Math.min(1, grVal / 24);

      drawBar(4, gL);
      drawBar(6 + barW, gR);
      // GR hangs from top
      ctx.fillStyle = 'rgba(255, 255, 255, 0.08)';
      ctx.fillRect(8 + barW * 2, topY, barW, barH);
      if (grNorm > 0.002) {
        ctx.fillStyle = '#f2b368';
        ctx.fillRect(8 + barW * 2, topY, barW, grNorm * barH);
      }

      ctx.fillStyle = 'rgba(180, 200, 224, 0.72)';
      ctx.font = '700 8px monospace';
      ctx.fillText('L', 6, h - 4);
      ctx.fillText('R', 8 + barW, h - 4);
      ctx.fillText('GR', 7 + barW * 2, h - 4);
      ctx.restore();
      drawnPeak = peakVal;
      drawnVu = vuVal;
      drawnGr = grVal;
    }

    return {
      update(level, vu, gr) {
        const p = level || 0, v = vu || 0, g = gr || 0;
        if (Math.abs(p - drawnPeak) < 0.0015 && Math.abs(v - drawnVu) < 0.0015 && Math.abs(g - drawnGr) < 0.02) {
          return;
        }
        peakVal = p; vuVal = v; grVal = g;
        paint();
      },
      paint
    };
  }

  root.VIBREIT_VIS = { createBlueprintDisplay, createStereoMeter };
  if (typeof module !== 'undefined' && module.exports) {
    module.exports = root.VIBREIT_VIS;
  }
})(typeof globalThis !== 'undefined' ? globalThis : window);
