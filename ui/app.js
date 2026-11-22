// Stoneridge Vibreit v2.0.0 - Unified Workstation Controller (Pure 7-bit ASCII strings)
(function (root) {
  'use strict';

  function initApp() {
    const bridge = root.sonore;
    const cat = root.VIBREIT_CATALOG || { SPACES: [], PARAMS: [], PRESETS: [] };
    const widgets = root.VIBREIT_WIDGETS;
    const vis = root.VIBREIT_VIS;
    if (!bridge || !widgets || !vis) return;

    const store = widgets.createParamStore(bridge);
    store.attach(bridge);

    const defaultInitSnap = new Float32Array(store.count);
    for (let i = 0; i < store.count; i++) defaultInitSnap[i] = store.meta(i).default;

    let curPresetIdx = 0; // -1 = Deselected (Init / Manual state)
    let prePresetSnap = new Float32Array(defaultInitSnap);
    let activeTab = 'space';
    let oledViewMode = 't60';
    let liveFftEnabled = false;
    let abSlot = 'A';
    let snapA = store.snapshot();
    let snapB = store.snapshot();
    let undoStack = [];
    let redoStack = [];
    let favorites = new Set();
    let spaceFilter = -1;
    let catFilter = 'ALL';
    let lockMask = 0;
    let toastTimer = null;

    function showToast(msg) {
      const el = document.getElementById('uiToast');
      if (!el) return;
      el.textContent = msg;
      el.classList.add('visible');
      if (toastTimer) clearTimeout(toastTimer);
      toastTimer = setTimeout(() => el.classList.remove('visible'), 2200);
    }

    try {
      const savedFavs = root.localStorage && JSON.parse(root.localStorage.getItem('vibreit_favs') || '[]');
      if (Array.isArray(savedFavs)) favorites = new Set(savedFavs);
      const savedTheme = root.localStorage && root.localStorage.getItem('vibreit_theme');
      if (savedTheme === 'obsidian') document.documentElement.setAttribute('data-theme', 'obsidian');
      const savedEco = root.localStorage && root.localStorage.getItem('vibreit_eco');
      if (savedEco === '1') {
        document.documentElement.setAttribute('data-eco', 'true');
        store.set(31, 1);
      }
      lockMask = parseInt((root.localStorage && root.localStorage.getItem('vibreit_lock_mask')) || '0', 10) || 0;
    } catch (_) {}

    // Clear visual & functional update for ECO Mode
    function updateEcoVisualState(announce) {
      const isEco = store.get(31) >= 0.5;
      document.documentElement.setAttribute('data-eco', isEco ? 'true' : 'false');
      const ecoBtn = document.getElementById('ecoBtn');
      const ecoLbl = document.getElementById('ecoBtnLabel');
      const ecoBadge = document.getElementById('ecoBadge');
      if (ecoBtn) ecoBtn.classList.toggle('active', isEco);
      if (ecoLbl) ecoLbl.textContent = isEco ? 'ECO: ON' : 'ECO';
      if (ecoBadge) ecoBadge.style.display = isEco ? 'inline-block' : 'none';
      if (isEco) {
        liveFftEnabled = false;
        document.getElementById('liveFftBtn').classList.remove('active');
      }
      if (announce) {
        showToast(isEco
          ? 'ECO MODE ON - Mist, Shimmer & Background FFT Paused (-40% CPU)'
          : 'ECO MODE OFF - Full Acoustic & Visual Engine Active');
      }
      if (blueprint) blueprint.paint();
    }

    // Undo / Redo
    store.setCommitHook((desc, before, after) => {
      undoStack.push({ desc, before, after });
      if (undoStack.length > 50) undoStack.shift();
      redoStack = [];
      refreshHeaderButtons();
    });

    function performUndo() {
      if (!undoStack.length) return;
      const item = undoStack.pop();
      redoStack.push(item);
      store.applySnapshot(item.before);
      refreshHeaderButtons();
    }

    function performRedo() {
      if (!redoStack.length) return;
      const item = redoStack.pop();
      undoStack.push(item);
      store.applySnapshot(item.after);
      refreshHeaderButtons();
    }

    function refreshHeaderButtons() {
      document.getElementById('undoBtn').disabled = undoStack.length === 0;
      document.getElementById('redoBtn').disabled = redoStack.length === 0;
      document.getElementById('deltaBtn').classList.toggle('active', store.get(24) >= 0.5);
      document.getElementById('autoGainBtn').classList.toggle('active', store.get(25) >= 0.5);
      document.getElementById('lockBtn').classList.toggle('active', lockMask !== 0);
      document.getElementById('lockBtn').textContent = lockMask !== 0 ? 'LOCK: ON' : 'LOCK';
      const clearBtn = document.getElementById('presetClearBtn');
      if (clearBtn) clearBtn.disabled = curPresetIdx < 0;
    }

    function getLockedSet() {
      const lockedGroups = (root.VIBREIT_HOST && root.VIBREIT_HOST.LOCK_GROUPS) || [
        [21, 22, 23, 24, 25, 26, 27],
        [19, 32, 33, 34, 35, 51, 52, 53],
        [28, 29, 36, 37, 38, 39, 40, 41, 42],
        [54, 55, 56, 57]
      ];
      const lockedSet = new Set();
      for (let b = 0; b < lockedGroups.length; b++) {
        if ((lockMask & (1 << b)) !== 0) lockedGroups[b].forEach((pi) => lockedSet.add(pi));
      }
      return lockedSet;
    }

    // Deselect active preset & restore Init/Pre-Preset state
    function deselectPreset() {
      if (curPresetIdx < 0) return;
      const before = store.snapshot();
      const lockedSet = getLockedSet();
      const targetSnap = prePresetSnap || defaultInitSnap;
      for (let i = 0; i < targetSnap.length && i < store.count; i++) {
        if (lockedSet.has(i)) continue;
        store.begin(i);
        store.set(i, targetSnap[i]);
        store.end(i);
      }
      curPresetIdx = -1;
      document.getElementById('presetCatPill').textContent = 'INIT';
      document.getElementById('presetNameLabel').textContent = 'Default Acoustic Space';
      document.getElementById('presetCountLabel').textContent = `--/${cat.PRESETS.length}`;
      store.commitEdit('Deselect Preset (Revert to Init)', before, store.snapshot());
      refreshHeaderButtons();
      blueprint.paint();
      showToast('Preset Deselected - Reverted to Default Acoustic Space');
    }

    // Preset Loading honoring section locks; clicking already-selected preset deselects it
    function loadPresetSafe(idx, allowToggleDeselect) {
      if (allowToggleDeselect && idx === curPresetIdx && curPresetIdx >= 0) {
        deselectPreset();
        return;
      }
      const p = cat.PRESETS[idx];
      if (!p) return;
      if (curPresetIdx < 0) {
        prePresetSnap = store.snapshot();
      }
      const before = store.snapshot();
      const lockedSet = getLockedSet();

      if (typeof bridge.loadPreset === 'function' && bridge.isWasmDemo) {
        if (typeof bridge.setLockMask === 'function') bridge.setLockMask(lockMask);
        bridge.loadPreset(idx);
      } else {
        for (let i = 0; i < p.values.length && i < store.count; i++) {
          if (lockedSet.has(i)) continue;
          store.begin(i);
          store.set(i, p.values[i]);
          store.end(i);
        }
      }
      curPresetIdx = idx;
      if (abSlot === 'A') snapA = store.snapshot(); else snapB = store.snapshot();
      document.getElementById('presetCatPill').textContent = p.cat.toUpperCase();
      document.getElementById('presetNameLabel').textContent = p.name;
      document.getElementById('presetCountLabel').textContent = `${idx + 1}/${cat.PRESETS.length}`;
      store.commitEdit('Load Preset ' + p.name, before, store.snapshot());
      refreshHeaderButtons();
      blueprint.paint();
    }

    // Build 5-Space Ribbon
    const spaceRibbon = document.getElementById('spaceRibbon');
    const spaceCards = [];
    cat.SPACES.forEach((sp) => {
      const btn = document.createElement('button');
      btn.type = 'button';
      btn.className = 'space-card';
      btn.title = sp.desc;
      btn.innerHTML = `<div class="space-title">${sp.name.toUpperCase()}</div><div class="space-tag">${sp.tag}</div>`;
      btn.addEventListener('click', () => {
        store.setDiscrete(0, sp.idx, 'Space -> ' + sp.name);
        blueprint.paint();
      });
      spaceRibbon.appendChild(btn);
      spaceCards.push(btn);
    });
    function syncSpaceRibbon(v) {
      const idx = Math.round(v);
      spaceCards.forEach((c, i) => c.classList.toggle('active', i === idx));
    }
    store.subscribeParam(0, syncSpaceRibbon);
    syncSpaceRibbon(store.get(0));

    // Responsive Bottom Shaper Buttons below OLED canvas
    const shaperBar = document.getElementById('shaperBottomBar');
    const shaperLabels = ['Natural', '80s Gated', 'Reverse', 'Pump', 'Euclidean'];
    const shaperBtns = [];
    shaperLabels.forEach((lbl, idx) => {
      const b = document.createElement('button');
      b.type = 'button';
      b.className = 'shaper-mode-btn';
      b.textContent = lbl;
      b.title = 'Tail Groove Shaper: ' + lbl;
      b.addEventListener('click', () => {
        store.setDiscrete(56, idx, 'Tail Groove -> ' + lbl);
        if (idx > 0 && store.get(57) < 10) {
          store.setDiscrete(57, 65, 'Tail Groove Depth 65%');
        }
      });
      shaperBar.appendChild(b);
      shaperBtns.push(b);
    });
    function syncShaperBar() {
      const cur = Math.round(store.get(56));
      shaperBtns.forEach((b, i) => b.classList.toggle('active', i === cur));
    }
    store.subscribeParam(56, syncShaperBar);
    syncShaperBar();

    // Helper: create card with dials & pills inside inspector
    const deckDials = [];
    function clearDeckDials() {
      while (deckDials.length) deckDials.pop().destroy();
    }

    function addCard(parent, title, paramIdxs, pillIdxs) {
      const card = document.createElement('div');
      card.className = 'deck-card';
      const hdr = document.createElement('div');
      hdr.className = 'deck-card-title';
      hdr.textContent = title;
      card.appendChild(hdr);

      if (paramIdxs && paramIdxs.length) {
        const row = document.createElement('div');
        row.className = 'insp-knobs-row';
        paramIdxs.forEach((pi) => {
          const d = widgets.createSmokyDial(store, { paramIdx: pi, size: 42, compactVal: true });
          row.appendChild(d.el);
          deckDials.push(d);
        });
        card.appendChild(row);
      }
      if (pillIdxs && pillIdxs.length) {
        pillIdxs.forEach((pi) => {
          const p = widgets.createSegmentedPills(store, pi);
          card.appendChild(p.el);
          deckDials.push(p);
        });
      }
      parent.appendChild(card);
      return card;
    }

    function renderInspectorTab() {
      clearDeckDials();
      const deck = document.getElementById('inspectorDeck');
      deck.innerHTML = '';

      if (activeTab === 'space') {
        addCard(deck, 'ENCLOSURE GEOMETRY & REFLECTIONS', [1, 4, 6, 7], [5]);
        addCard(deck, 'ISO 9613-1 ATMOSPHERE & STAGE', [36, 37, 38, 3], [39]);
        addCard(deck, 'DUAL-SPACE COUPLED APERTURE', [44, 2], [43, 45]);
        addCard(deck, 'FREEZE & SOUND-ON-SOUND OVERDUB', [30], [20]);
      } else if (activeTab === 'tone') {
        addCard(deck, '4-BAND MODAL DAMPING (T60 RATIO)', [8, 9, 10, 11], []);
        addCard(deck, '4-BAND ERB CORTICAL CLARITY UNMASKER', [19, 33, 34], [32, 35]);
        addCard(deck, 'TRANSIENT / SUSTAIN SEND SPLIT & DE-ESSER', [51, 52, 53], []);
        addCard(deck, 'ANALOG STAGE & FILTERING', [14, 15, 16, 17], []);
      } else if (activeTab === 'spatial') {
        addCard(deck, 'BINAURAL ASW / LEV & PINNA ELEVATION', [40, 41, 42, 18], []);
        addCard(deck, 'PITCH-LOCKED SYMPATHETIC & SHIMMER', [46, 50], [47, 48, 49]);
        addCard(deck, 'MODULATION & SUB-BASS SAFE ANCHOR', [12, 13, 29], [28]);
        addCard(deck, 'TEMPO SYNC & TAIL GROOVE SCULPTOR', [57], [54, 55, 56]);
      } else {
        addCard(deck, '4 GLOBAL PERFORMANCE MACROS (50% NEUTRAL)', [58, 59, 60, 61], []);
        addCard(deck, 'LIVE PUNCH-IN PADS & FREEZE OVERDUB', [30, 63], [62]);

        const xyCard = document.createElement('div');
        xyCard.className = 'deck-card';
        xyCard.innerHTML = `<div class="deck-card-title"><span>2D XY SPACE / CLARITY VECTOR</span><span>SPACE X / CLARITY Y</span></div>
          <div id="xyPadBox" class="xy-pad-box"><div id="xyPuck" class="xy-puck"></div></div>`;
        deck.appendChild(xyCard);

        const xyBox = document.getElementById('xyPadBox');
        const xyPuck = document.getElementById('xyPuck');
        const syncPuck = () => {
          xyPuck.style.left = store.get(58) + '%';
          xyPuck.style.top = (100 - store.get(59)) + '%';
        };
        syncPuck();
        deckDials.push({ destroy: store.subscribeParam(58, syncPuck) });
        deckDials.push({ destroy: store.subscribeParam(59, syncPuck) });

        let xyDrag = false, xyBefore = null;
        const moveXy = (e) => {
          const r = xyBox.getBoundingClientRect();
          const x = Math.max(0, Math.min(100, ((e.clientX - r.left) / r.width) * 100));
          const y = Math.max(0, Math.min(100, (1 - (e.clientY - r.top) / r.height) * 100));
          store.set(58, x);
          store.set(59, y);
        };
        xyBox.addEventListener('pointerdown', (e) => {
          xyDrag = true; xyBefore = store.snapshot();
          store.begin(58); store.begin(59);
          if (xyBox.setPointerCapture) try { xyBox.setPointerCapture(e.pointerId); } catch (_) {}
          moveXy(e);
        });
        xyBox.addEventListener('pointermove', (e) => { if (xyDrag) moveXy(e); });
        xyBox.addEventListener('pointerup', () => {
          if (!xyDrag) return;
          xyDrag = false; store.end(58); store.end(59);
          if (xyBefore) store.commitEdit('XY Perform Pad', xyBefore, store.snapshot());
        });

        addCard(deck, 'COUPLED & SHIMMER QUICK ACCESS', [44, 50, 2, 21], []);
      }
    }

    // Master Column
    const masterKnobs = document.getElementById('masterKnobs');
    [22, 23, 21, 18].forEach((pi) => {
      masterKnobs.appendChild(widgets.createSmokyDial(store, { paramIdx: pi, size: 42, compactVal: true }).el);
    });
    const masterPills = document.getElementById('masterPills');
    masterPills.appendChild(widgets.createSegmentedPills(store, 26).el);
    masterPills.appendChild(widgets.createSegmentedPills(store, 27).el);

    // Quick Strip below OLED
    const quickStrip = document.getElementById('quickStripKnobs');
    [2, 3, 19, 44].forEach((pi) => {
      quickStrip.appendChild(widgets.createSmokyDial(store, { paramIdx: pi, size: 38, compactVal: true }).el);
    });

    // OLED Blueprint & Meter
    const blueprint = vis.createBlueprintDisplay(
      document.getElementById('blueprintCanvas'),
      store,
      () => ({ viewMode: oledViewMode, liveFft: liveFftEnabled, ecoMode: store.get(31) >= 0.5 })
    );
    const meter = vis.createStereoMeter(document.getElementById('masterMeterCanvas'));

    let uiSyncScheduled = false;
    let ecoNeedsSync = false;
    function scheduleUiSync() {
      if (uiSyncScheduled) return;
      uiSyncScheduled = true;
      root.requestAnimationFrame(() => {
        uiSyncScheduled = false;
        if (ecoNeedsSync) {
          ecoNeedsSync = false;
          updateEcoVisualState(false);
        }
        blueprint.paint();
        updateTelemetryDisplay();
        refreshHeaderButtons();
      });
    }

    store.subscribeAny((idx) => {
      if (idx === 31) ecoNeedsSync = true;
      scheduleUiSync();
    });

    function updateTelemetryDisplay() {
      const t = root.VIBREIT_HOST ? root.VIBREIT_HOST.getAcousticTelemetry(store) : null;
      if (!t) return;
      document.getElementById('tRt60').textContent = t.rt60.toFixed(2) + ' s';
      document.getElementById('tEdt').textContent = t.edt.toFixed(2) + ' s';
      document.getElementById('tC80').textContent = (t.c80 >= 0 ? '+' : '') + t.c80.toFixed(1) + ' dB';
      document.getElementById('tD50').textContent = Math.round(t.d50) + '%';
      document.getElementById('tIacc').textContent = t.iacc.toFixed(2);
      document.getElementById('tGr').textContent = (t.gr || 0).toFixed(1) + ' dB';
      const noteNames = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'];
      const noteTxt = t.detectedNote >= 0 ? noteNames[t.detectedNote % 12] + Math.floor(t.detectedNote / 12 - 1) : 'AUTO';
      document.getElementById('pitchPill').textContent = t.detectedHz > 20 ? `KEY: ${noteTxt} (${Math.round(t.detectedHz)} Hz)` : 'KEY: ' + noteTxt;
    }

    if (typeof bridge.onLevel === 'function') {
      let lastMeterMs = 0;
      bridge.onLevel(() => {
        if (typeof document !== 'undefined' && document.hidden) return;
        const now = (typeof performance !== 'undefined' && performance.now) ? performance.now() : Date.now();
        if (now - lastMeterMs < 42) return; // <= 24 FPS UI meter cadence
        lastMeterMs = now;
        meter.update(bridge.level, bridge.vu, bridge.gr);
      });
    }

    // Preset Browser Modal (Click active preset again to deselect!)
    function renderPresetBrowser() {
      const query = (document.getElementById('browserSearch').value || '').toLowerCase();
      const grid = document.getElementById('presetGrid');
      grid.innerHTML = '';
      cat.PRESETS.forEach((p) => {
        if (spaceFilter >= 0 && p.space !== spaceFilter) return;
        if (catFilter === 'FAV' && !favorites.has(p.idx)) return;
        if (catFilter !== 'ALL' && catFilter !== 'FAV' && p.cat !== catFilter) return;
        if (query && !p.name.toLowerCase().includes(query) && !p.cat.toLowerCase().includes(query)) return;

        const isSelected = (p.idx === curPresetIdx);
        const row = document.createElement('button');
        row.type = 'button';
        row.className = 'preset-item' + (isSelected ? ' active' : '');
        row.title = isSelected ? 'Click again to deselect preset' : 'Select preset ' + p.name;
        row.innerHTML = `<div><div class="preset-item-name">${p.name}</div><div class="preset-item-meta">${cat.SPACES[p.space].name} | ${p.cat}${isSelected ? ' (ACTIVE - CLICK TO DESELECT)' : ''}</div></div>`;
        const star = document.createElement('span');
        star.className = 'fav-star' + (favorites.has(p.idx) ? ' on' : '');
        star.textContent = favorites.has(p.idx) ? '*' : '+';
        star.title = 'Toggle Favorite';
        star.addEventListener('click', (e) => {
          e.stopPropagation();
          if (favorites.has(p.idx)) favorites.delete(p.idx); else favorites.add(p.idx);
          try { root.localStorage.setItem('vibreit_favs', JSON.stringify(Array.from(favorites))); } catch (_) {}
          renderPresetBrowser();
        });
        row.appendChild(star);
        row.addEventListener('click', () => {
          loadPresetSafe(p.idx, true);
          renderPresetBrowser();
        });
        grid.appendChild(row);
      });
    }

    // Filter pills inside browser
    const spFilterRow = document.getElementById('spaceFilterRow');
    [{ idx: -1, name: 'All Spaces' }, ...cat.SPACES].forEach((sp) => {
      const b = document.createElement('button');
      b.type = 'button'; b.className = 'seg-pill-btn' + (sp.idx === -1 ? ' active' : '');
      b.textContent = sp.name;
      b.addEventListener('click', () => {
        spaceFilter = sp.idx;
        spFilterRow.querySelectorAll('.seg-pill-btn').forEach((x, k) => x.classList.toggle('active', k - 1 === spaceFilter));
        renderPresetBrowser();
      });
      spFilterRow.appendChild(b);
    });

    const catFilterRow = document.getElementById('catFilterRow');
    ['ALL', 'FAV', 'Orch', 'Vocals', 'Drums', 'Keys', 'Guitars', 'Glue', 'FX'].forEach((c) => {
      const b = document.createElement('button');
      b.type = 'button'; b.className = 'seg-pill-btn' + (c === 'ALL' ? ' active' : '');
      b.textContent = c;
      b.addEventListener('click', () => {
        catFilter = c;
        catFilterRow.querySelectorAll('.seg-pill-btn').forEach((x) => x.classList.toggle('active', x.textContent === c));
        renderPresetBrowser();
      });
      catFilterRow.appendChild(b);
    });

    // Wire Workspace Tabs & OLED Views
    document.querySelectorAll('.insp-tab-btn').forEach((b) => {
      b.addEventListener('click', () => {
        activeTab = b.dataset.tab;
        document.querySelectorAll('.insp-tab-btn').forEach((x) => x.classList.toggle('active', x === b));
        renderInspectorTab();
      });
    });
    document.querySelectorAll('.oled-tab-btn').forEach((b) => {
      b.addEventListener('click', () => {
        oledViewMode = b.dataset.view;
        document.querySelectorAll('.oled-tab-btn').forEach((x) => x.classList.toggle('active', x === b));
        blueprint.paint();
      });
    });

    // Wire Header Controls
    document.getElementById('presetPrevBtn').addEventListener('click', () => {
      const base = curPresetIdx < 0 ? 0 : curPresetIdx;
      loadPresetSafe((base + cat.PRESETS.length - 1) % cat.PRESETS.length, false);
    });
    document.getElementById('presetNextBtn').addEventListener('click', () => {
      const base = curPresetIdx < 0 ? -1 : curPresetIdx;
      loadPresetSafe((base + 1) % cat.PRESETS.length, false);
    });
    document.getElementById('presetClearBtn').addEventListener('click', () => {
      deselectPreset();
      if (document.getElementById('browserModal').style.display !== 'none') renderPresetBrowser();
    });
    document.getElementById('presetOpenBtn').addEventListener('click', () => {
      renderPresetBrowser();
      document.getElementById('browserModal').style.display = 'flex';
    });
    document.getElementById('browserCloseBtn').addEventListener('click', () => { document.getElementById('browserModal').style.display = 'none'; });
    document.getElementById('browserSearch').addEventListener('input', renderPresetBrowser);

    // A/B Compare & Morph
    document.getElementById('abBtnA').addEventListener('click', () => {
      if (abSlot === 'B') snapB = store.snapshot();
      abSlot = 'A'; store.applySnapshot(snapA);
      document.getElementById('abBtnA').classList.add('active');
      document.getElementById('abBtnB').classList.remove('active');
    });
    document.getElementById('abBtnB').addEventListener('click', () => {
      if (abSlot === 'A') snapA = store.snapshot();
      abSlot = 'B'; store.applySnapshot(snapB);
      document.getElementById('abBtnB').classList.add('active');
      document.getElementById('abBtnA').classList.remove('active');
    });
    document.getElementById('abCopyBtn').addEventListener('click', () => {
      if (abSlot === 'A') snapB = store.snapshot(); else snapA = store.snapshot();
      showToast('Copied Slot ' + abSlot + ' to ' + (abSlot === 'A' ? 'B' : 'A'));
    });
    document.getElementById('abMorphSlider').addEventListener('input', (e) => {
      const m = Number(e.target.value) * 0.01;
      store.set(63, Number(e.target.value));
      for (let i = 0; i < snapA.length; i++) {
        if (i === 63) continue;
        if (store.meta(i).step > 1) continue;
        store.set(i, snapA[i] + m * (snapB[i] - snapA[i]));
      }
    });

    document.getElementById('undoBtn').addEventListener('click', performUndo);
    document.getElementById('redoBtn').addEventListener('click', performRedo);
    document.getElementById('deltaBtn').addEventListener('click', () => store.setDiscrete(24, store.get(24) >= 0.5 ? 0 : 1, 'Toggle Delta'));
    document.getElementById('autoGainBtn').addEventListener('click', () => store.setDiscrete(25, store.get(25) >= 0.5 ? 0 : 1, 'Toggle Auto-Gain'));
    document.getElementById('liveFftBtn').addEventListener('click', () => {
      liveFftEnabled = !liveFftEnabled;
      document.getElementById('liveFftBtn').classList.toggle('active', liveFftEnabled);
      if (liveFftEnabled) blueprint.startLiveLoop(); else blueprint.paint();
    });
    document.getElementById('themeBtn').addEventListener('click', () => {
      const next = document.documentElement.getAttribute('data-theme') === 'obsidian' ? 'snow' : 'obsidian';
      document.documentElement.setAttribute('data-theme', next);
      try { root.localStorage.setItem('vibreit_theme', next); } catch (_) {}
      blueprint.paint();
    });
    document.getElementById('ecoBtn').addEventListener('click', () => {
      const next = store.get(31) >= 0.5 ? 0 : 1;
      store.setDiscrete(31, next, 'Toggle Eco Mode');
      try { root.localStorage.setItem('vibreit_eco', next ? '1' : '0'); } catch (_) {}
      updateEcoVisualState(true);
    });

    // Lock Modal
    document.getElementById('lockBtn').addEventListener('click', () => {
      document.querySelectorAll('#lockModal input[data-lockbit]').forEach((cb) => {
        const bit = Number(cb.dataset.lockbit);
        cb.checked = (lockMask & (1 << bit)) !== 0;
      });
      document.getElementById('lockModal').style.display = 'flex';
    });
    document.getElementById('lockCloseBtn').addEventListener('click', () => { document.getElementById('lockModal').style.display = 'none'; });
    document.querySelectorAll('#lockModal input[data-lockbit]').forEach((cb) => {
      cb.addEventListener('change', () => {
        const bit = Number(cb.dataset.lockbit);
        if (cb.checked) lockMask |= (1 << bit); else lockMask &= ~(1 << bit);
        if (typeof bridge.setLockMask === 'function') bridge.setLockMask(lockMask);
        try { root.localStorage.setItem('vibreit_lock_mask', String(lockMask)); } catch (_) {}
        refreshHeaderButtons();
      });
    });

    // WASM Demo Controls
    if (bridge.isWasmDemo && bridge.demo) {
      document.getElementById('wasmDemoBar').style.display = 'inline-flex';
      const playBtn = document.getElementById('demoPlayBtn');
      playBtn.addEventListener('click', async () => {
        const playing = await bridge.demo.toggle();
        playBtn.classList.toggle('playing', playing);
        playBtn.innerHTML = playing ? '&#9632; STOP' : '&#9654; DEMO';
        if (playing) blueprint.startLiveLoop();
      });
      document.getElementById('demoSrcSelect').addEventListener('change', (e) => bridge.demo.setSource(e.target.value));
      document.getElementById('demoBpmInput').addEventListener('change', (e) => bridge.demo.setBpm(e.target.value));
    }

    root.addEventListener('keydown', (e) => {
      if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'z') { e.preventDefault(); performUndo(); }
      else if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'y') { e.preventDefault(); performRedo(); }
      else if (e.key === 'Escape') {
        document.getElementById('browserModal').style.display = 'none';
        document.getElementById('lockModal').style.display = 'none';
      }
    });

    renderInspectorTab();
    updateEcoVisualState(false);
    refreshHeaderButtons();
    updateTelemetryDisplay();
    blueprint.paint();
    meter.paint();
  }

  if (root.sonore) {
    if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', initApp, { once: true });
    else initApp();
  } else {
    root.addEventListener('sonore:ready', initApp, { once: true });
  }
})(typeof globalThis !== 'undefined' ? globalThis : window);
