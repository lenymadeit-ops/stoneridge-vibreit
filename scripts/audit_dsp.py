#!/usr/bin/env python3
"""
Stoneridge Vibreit v2.0 Automated DSP & 165-Preset Loudness Calibration Harness.
Executes the compiled VibreitAudit probe binary across sample rates and verifies:
  - 100% finite outputs, DC offset < 0.015, Peak ceiling <= -0.3 dBFS
  - Inter-preset RMS loudness spread <= 6.5 dB across all 165 factory presets

Usage:
  py scripts/audit_dsp.py
  py scripts/audit_dsp.py --calibrate [--apply]
"""

import argparse
import pathlib
import re
import statistics
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent


def find_audit_exe():
    candidates = [
        ROOT / "build" / "Release" / "VibreitAudit.exe",
        ROOT / "build" / "VibreitAudit.exe",
        ROOT / "build" / "VibreitAudit",
        ROOT / "build" / "Release" / "VibreitAudit",
    ]
    for p in candidates:
        if p.exists():
            return p
    raise FileNotFoundError(f"VibreitAudit executable not found under {ROOT / 'build'}")


def run_probe(exe: pathlib.Path, sr: float = 48000.0):
    res = subprocess.run([str(exe), "--sr", str(sr)], capture_output=True, text=True, check=True)
    lines = res.stdout.splitlines()
    in_block = False
    rows = []
    for ln in lines:
        if ln.strip() == "PRESETS_BEGIN":
            in_block = True
            continue
        if ln.strip() == "PRESETS_END":
            break
        if in_block and ln.strip():
            parts = ln.split("\t")
            rows.append(
                {
                    "idx": int(parts[0]),
                    "name": parts[1],
                    "rms_db": float(parts[2]),
                    "peak_db": float(parts[3]),
                    "dc": float(parts[4]),
                    "corr": float(parts[5]),
                    "finite": int(parts[6]) == 1,
                }
            )
    assert len(rows) == 165, f"Expected 165 preset audit rows, got {len(rows)}"
    return rows


def calibrate_presets(rows, apply_changes: bool):
    rms_list = [r["rms_db"] for r in rows]
    med_rms = statistics.median(rms_list)
    preset_path = ROOT / "src" / "presets" / "VibreitPresets.h"
    src_text = preset_path.read_text(encoding="utf-8")

    # Find each `{ v0, v1, ..., v63 }` row and update index 23 (out_gain)
    vals_start = src_text.index("inline const float kPresetValues")
    head = src_text[:vals_start]
    tail = src_text[vals_start:]

    def fmt_val(v):
        if abs(v - round(v)) < 1e-4:
            return f"{int(round(v)):3d}"
        return f"{v:6.2f}f"

    row_pattern = re.compile(r"\{([^{}]+)\}")
    trims = []
    idx = 0

    def repl(m):
        nonlocal idx
        if idx >= 165:
            return m.group(0)
        parts = [float(x.strip().rstrip("f")) for x in m.group(1).split(",")]
        if len(parts) == 64:
            delta_db = med_rms - rows[idx]["rms_db"]
            new_out = max(-12.0, min(12.0, parts[23] + delta_db))
            # Soft peak backoff if peak is near 0 dBFS
            if rows[idx]["peak_db"] + (new_out - parts[23]) > -0.6:
                new_out -= (rows[idx]["peak_db"] + (new_out - parts[23]) + 0.6)
            new_out = round(max(-12.0, min(12.0, new_out)), 2)
            trims.append((idx, rows[idx]["name"], parts[23], new_out))
            parts[23] = new_out
            idx += 1
            return "{" + ", ".join(fmt_val(v) for v in parts) + "}"
        return m.group(0)

    # Only replace inside the kPresetValues brace block
    array_end = tail.index("};")
    body = row_pattern.sub(repl, tail[:array_end])
    new_text = head + body + tail[array_end:]

    print(f"Computed calibration relative to median {med_rms:.2f} dBFS across 165 presets.")
    if apply_changes:
        assert idx == 165, f"Updated {idx} rows instead of 165"
        preset_path.write_text(new_text, encoding="utf-8")
        print(f"Applied out_gain trims to {preset_path}")
    else:
        for i, nm, old_g, new_g in trims[:10]:
            print(f"  [{i:3d}] {nm:30s}: {old_g:+.2f} -> {new_g:+.2f} dB")
        print("Re-run with `--calibrate --apply` to write trims to src/presets/VibreitPresets.h")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--calibrate", action="store_true", help="Compute out_gain trims across 165 presets")
    ap.add_argument("--apply", action="store_true", help="Write calibrated out_gain trims into VibreitPresets.h")
    args = ap.parse_args()

    exe = find_audit_exe()
    rows = run_probe(exe, 48000.0)

    if args.calibrate:
        calibrate_presets(rows, args.apply)
        return 0

    rms_vals = [r["rms_db"] for r in rows]
    spread = max(rms_vals) - min(rms_vals)
    max_peak = max(r["peak_db"] for r in rows)
    max_dc = max(r["dc"] for r in rows)
    non_finite = [r["name"] for r in rows if not r["finite"]]

    print(f"Audited {len(rows)} presets @ 48 kHz:")
    print(f"  RMS Range : {min(rms_vals):.2f} .. {max(rms_vals):.2f} dBFS (spread = {spread:.2f} dB, limit <= 6.50 dB)")
    print(f"  Max Peak  : {max_peak:.2f} dBFS (limit <= -0.30 dBFS)")
    print(f"  Max DC    : {max_dc:.6f} (limit < 0.015)")

    failed = False
    if non_finite:
        print("FAIL non-finite presets:", non_finite)
        failed = True
    if max_peak > -0.29:
        print(f"FAIL max peak {max_peak:.2f} dBFS exceeds -0.30 dBFS ceiling")
        failed = True
    if spread > 6.50:
        print(f"FAIL RMS spread {spread:.2f} dB exceeds 6.50 dB budget")
        failed = True
    if max_dc >= 0.015:
        print(f"FAIL DC offset {max_dc:.6f} exceeds 0.015")
        failed = True

    if failed:
        return 1
    print("PASS: All 165 presets calibrated & within broadcast/commercial limits.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
