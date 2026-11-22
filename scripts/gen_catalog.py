#!/usr/bin/env python3
"""Generate ui/catalog.js directly from src/vibreit_params.h and src/presets/VibreitPresets.h."""

import json
import math
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parent.parent


def parse_string_arrays(src: str):
    arrays = {}
    for m in re.finditer(
        r"static const char\* const (\w+)\[\d+\]\s*=\s*\{([^}]+)\};",
        src,
        re.MULTILINE | re.DOTALL,
    ):
        items = re.findall(r'"([^"]+)"', m.group(2))
        arrays[m.group(1)] = items
    return arrays


def parse_params(src: str, arrays):
    block = src.split("kParamTable[SONORE_NUM_PARAMS]")[1].split("};")[0]
    params = []
    for line in block.splitlines():
        line = line.strip()
        if not line.startswith("{"):
            continue
        m = re.match(
            r'\{\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*"([^"]*)"\s*,\s*'
            r"([-0-9.f]+)\s*,\s*([-0-9.f]+)\s*,\s*([-0-9.f]+)\s*,\s*(\d+)\s*,\s*"
            r'"([^"]*)"\s*,\s*(\w+)\s*,\s*(\d+)',
            line,
        )
        if not m:
            raise ValueError(f"Cannot parse ParamInfo line: {line}")
        pid, label, unit = m.group(1), m.group(2), m.group(3)
        pmin = float(m.group(4).rstrip("f"))
        pmax = float(m.group(5).rstrip("f"))
        pdef = float(m.group(6).rstrip("f"))
        step = int(m.group(7))
        group = m.group(8)
        arr_name = m.group(9)
        names = arrays.get(arr_name, []) if arr_name != "nullptr" else []
        params.append(
            {
                "idx": len(params),
                "id": pid,
                "label": label,
                "unit": unit,
                "min": pmin,
                "max": pmax,
                "default": pdef,
                "step": step,
                "group": group,
                "names": names,
            }
        )
    assert len(params) == 64, f"Expected 64 params, parsed {len(params)}"
    return params


def compute_fingerprint(v):
    """6D normalized acoustic descriptor vector [0..1] for Feature #7 Live Acoustic Match."""
    decay_norm = min(1.0, math.log10(max(0.15, v[2]) / 0.15) / math.log10(25.0 / 0.15))
    bright_norm = min(1.0, max(0.0, (math.log2(max(1200.0, v[11]) / 1200.0)) / math.log2(18000.0 / 1200.0)))
    density_norm = min(1.0, max(0.0, v[7] / 100.0))
    width_norm = min(1.0, max(0.0, (0.6 * v[18] + 0.4 * v[40]) / 200.0))
    envelop_norm = min(1.0, max(0.0, 0.5 * (v[4] / 100.0) + 0.5 * (v[41] / 100.0)))
    clarity_norm = min(1.0, max(0.0, (v[19] / 100.0) * 0.5 + ((v[16] - 20.0) / 580.0) * 0.35 + (1.0 - decay_norm) * 0.15))
    return [
        round(bright_norm, 3),
        round(decay_norm, 3),
        round(density_norm, 3),
        round(width_norm, 3),
        round(envelop_norm, 3),
        round(clarity_norm, 3),
    ]


def parse_presets(src: str):
    meta_block = src.split("kPresetMeta[kNumPresets]")[1].split("};")[0]
    metas = re.findall(r'\{\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*(\d+)\s*\}', meta_block)

    vals_block = src.split("kPresetValues[kNumPresets][64]")[1].split("};")[0]
    val_rows = re.findall(r"\{\s*([0-9.\-f,\s]+)\s*\}", vals_block)
    assert len(metas) == 165 and len(val_rows) == 165, f"{len(metas)} / {len(val_rows)}"

    presets = []
    for idx, ((name, cat, sp_s), raw_vals) in enumerate(zip(metas, val_rows)):
        vals = [round(float(x.strip().rstrip("f")), 4) for x in raw_vals.split(",")]
        assert len(vals) == 64
        presets.append(
            {
                "idx": idx,
                "name": name,
                "cat": cat,
                "space": int(sp_s),
                "fp": compute_fingerprint(vals),
                "values": vals,
            }
        )
    return presets


def main():
    p_src = (ROOT / "src" / "vibreit_params.h").read_text(encoding="utf-8")
    pr_src = (ROOT / "src" / "presets" / "VibreitPresets.h").read_text(encoding="utf-8")
    arrays = parse_string_arrays(p_src)
    params = parse_params(p_src, arrays)
    presets = parse_presets(pr_src)

    spaces = [
        {"idx": 0, "name": "Shoebox Hall",   "tag": "Symmetrical Orchestra Hall", "desc": "Balanced concert geometry, silky air absorption & wide Decca tree image"},
        {"idx": 1, "name": "Studio Chamber", "tag": "Asymmetric Plaster Chamber", "desc": "Dense early room modes, rich midrange presence & vocal intimacy"},
        {"idx": 2, "name": "Steel Plate",    "tag": "48-Mode Kirchhoff Steel",    "desc": "Instant transient excitation, metallic dispersion & bright mix sit"},
        {"idx": 3, "name": "Spring Tank",    "tag": "Helical Chirp & Drip",       "desc": "Vintage mechanical coil suspension with signature dispersive chirp"},
        {"idx": 4, "name": "Cathedral Tank", "tag": "Expansive Stone Vault",      "desc": "Soaring reverberant sustain, subterranean sub weight & celestial tail"},
    ]

    catalog_obj = {
        "BRAND": "Stoneridge",
        "PLUGIN": "Vibreit",
        "VERSION": "2.0.0",
        "SPACES": spaces,
        "PARAMS": params,
        "PRESETS": presets,
    }

    js_lines = [
        "// Auto-generated from src/vibreit_params.h & src/presets/VibreitPresets.h via scripts/gen_catalog.py",
        "(function (root) {",
        "  'use strict';",
        f"  root.VIBREIT_CATALOG = {json.dumps(catalog_obj, separators=(',', ':'))};",
        "  if (typeof module !== 'undefined' && module.exports) {",
        "    module.exports = root.VIBREIT_CATALOG;",
        "  }",
        "})(typeof globalThis !== 'undefined' ? globalThis : window);",
        "",
    ]
    out_path = ROOT / "ui" / "catalog.js"
    out_path.write_text("\n".join(js_lines), encoding="utf-8")
    print(f"Generated {out_path} ({len(params)} params, {len(presets)} presets)")


if __name__ == "__main__":
    main()
