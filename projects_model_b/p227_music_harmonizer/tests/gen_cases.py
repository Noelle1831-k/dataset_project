#!/usr/bin/env python3
"""Generate the deterministic 20-case Model-B harmonizer test corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
STYLES = ("CLASSIC", "JAZZ", "FOLK", "CINEMA")


def note_text(count, seed):
    """Build a stable comma-separated MIDI motif without floats."""
    local = random.Random(seed)
    return ",".join(str(local.randrange(0, 128)) for _ in range(count))


def stress_scale():
    """Six hundred forty protocol commands exercising volume paths."""
    lines = []
    ids = [f"t{index:02d}" for index in range(40)]
    for index, track_id in enumerate(ids):
        style = STYLES[index % len(STYLES)]
        key = index % 12
        level = (index * 17) % 101
        motif = note_text(1 + index % 8, 1000 + index)
        lines.append(f"LOAD id={track_id} key={key} style={style} level={level} notes={motif}")
    for step in range(600):
        track_id = ids[(step * 7 + step // 11) % len(ids)]
        if step % 7 == 0:
            lines.append(f"HARMONIZE id={track_id} level={(step * 13) % 101}")
        elif step % 7 == 1:
            lines.append(f"UPDATE id={track_id} key={(step + 3) % 12} style={STYLES[step % 4]}")
        elif step % 7 == 2:
            lines.append(f"FILTER key={step % 12} level_min={step % 30} sort=score top=6")
        elif step % 7 == 3:
            lines.append(f"REPORT id={track_id}")
        elif step % 7 == 4:
            lines.append(f"FILTER style={STYLES[step % 4]} sort=level top=4")
        elif step % 7 == 5:
            lines.append(f"REPORT")
        else:
            lines.append(f"FILTER sort=key level_max={(step * 3) % 101}")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleave creation, edits, removals, rollback, and aggregate queries."""
    lines = []
    for cycle in range(24):
        track_id = f"churn{cycle:02d}"
        style = STYLES[cycle % len(STYLES)]
        motif = note_text(2 + cycle % 5, 3000 + cycle)
        lines.append(f"LOAD id={track_id} key={cycle % 12} style={style} "
                     f"level={(cycle * 9) % 101} notes={motif}")
        lines.append(f"UPDATE id={track_id} level={(cycle * 11 + 5) % 101} "
                     f"notes={note_text(1 + cycle % 4, 4000 + cycle)}")
        lines.append("FILTER sort=score top=5")
        if cycle % 3 == 0:
            lines.append(f"HARMONIZE id={track_id} style={STYLES[(cycle + 1) % 4]}")
        if cycle % 4 == 0 and cycle > 0:
            lines.append(f"REMOVE id=churn{cycle - 4:02d}")
        if cycle % 5 == 0:
            version = max(0, (cycle // 2) * 3)
            lines.append(f"ROLLBACK version={version}")
        lines.append("REPORT")
    lines.append("EXIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Load one track, list it, and summarize it.",
     ["LOAD id=alpha key=0 style=CLASSIC level=40 notes=60,62,64",
      "FILTER", "REPORT", "EXIT"]),
    ("02_smoke_workflow", "smoke", "Two-track create/edit/filter/remove workflow.",
     ["LOAD id=alpha key=0 style=CLASSIC level=40 notes=60,62,64",
      "LOAD id=beta key=9 style=JAZZ level=75 notes=55,57,59,62",
      "HARMONIZE id=alpha level=70", "UPDATE id=beta key=7",
      "FILTER sort=score", "REPORT", "REMOVE id=alpha", "EXIT"]),
    ("03_func_load_harmonize", "functional", "Every style is loaded and recomputed.",
     [f"LOAD id=s{i} key={i} style={STYLES[i]} level={i * 24} notes={40 + i},63,86"
      for i in range(4)] +
     [f"HARMONIZE id=s{i} level={80 - i * 10}" for i in range(4)] +
     ["FILTER sort=score", "REPORT", "EXIT"]),
    ("04_func_update_style", "functional", "UPDATE changes keys, motifs, and style.",
     ["LOAD id=u1 key=2 style=FOLK level=20 notes=48,50",
      "LOAD id=u2 key=6 style=CINEMA level=60 notes=72,74,76",
      "UPDATE id=u1 style=JAZZ level=55 notes=59,61,63,65",
      "UPDATE id=u2 key=11 notes=120,124",
      "UPDATE id=u1 notes=64", "FILTER sort=key", "REPORT id=u1", "EXIT"]),
    ("05_func_remove_report", "functional", "Removal updates state and global counts.",
     ["LOAD id=r1 key=1 style=CLASSIC level=10 notes=60",
      "LOAD id=r2 key=1 style=CLASSIC level=10 notes=61",
      "REPORT", "REMOVE id=r1", "REPORT", "REPORT id=r2",
      "REMOVE id=r2", "REPORT", "EXIT"]),
    ("06_func_filter_sort", "functional", "All filter predicates and sort modes.",
     ["LOAD id=f1 key=0 style=JAZZ level=0 notes=60,62",
      "LOAD id=f2 key=0 style=JAZZ level=50 notes=64,66",
      "LOAD id=f3 key=5 style=FOLK level=100 notes=68,70",
      "FILTER key=0", "FILTER style=JAZZ level_min=50",
      "FILTER sort=score top=2", "FILTER sort=level top=2",
      "FILTER sort=key", "FILTER top=0", "EXIT"]),
    ("07_func_rollback_chain", "functional", "Branch rollback, replay, and truncation.",
     ["LOAD id=a key=0 style=CLASSIC level=0 notes=60",
      "UPDATE id=a level=30", "LOAD id=b key=4 style=JAZZ level=40 notes=67",
      "UPDATE id=b notes=70,72", "ROLLBACK version=1", "REPORT",
      "LOAD id=c key=8 style=CINEMA level=90 notes=80",
      "ROLLBACK version=2", "REPORT", "ROLLBACK version=0",
      "REPORT", "LOAD id=d key=1 style=FOLK level=5 notes=2", "EXIT"]),
    ("08_func_leaderboard_ties", "functional", "Score ordering and ascending id ties.",
     ["LOAD id=zeta key=0 style=CLASSIC level=33 notes=60",
      "LOAD id=alpha key=0 style=CLASSIC level=33 notes=60",
      "LOAD id=mid key=0 style=CLASSIC level=33 notes=60",
      "FILTER sort=score", "FILTER sort=score top=2",
      "FILTER sort=id top=3", "REPORT", "EXIT"]),
    ("09_func_cross_state", "functional", "Chained commands share registry and version state.",
     ["LOAD id=x key=3 style=FOLK level=12 notes=50,52,54",
      "HARMONIZE id=x style=JAZZ level=45",
      "FILTER style=JAZZ", "UPDATE id=x notes=90,91,92,93",
      "FILTER level_min=40 sort=level", "REPORT id=x",
      "REMOVE id=x", "ROLLBACK version=3", "REPORT id=x", "EXIT"]),
    ("10_func_report_aggregate", "functional", "Global rollups span multiple styles.",
     ["LOAD id=m1 key=0 style=CLASSIC level=100 notes=0,127",
      "LOAD id=m2 key=7 style=JAZZ level=60 notes=45,55,65",
      "LOAD id=m3 key=11 style=CINEMA level=0 notes=120",
      "HARMONIZE id=m2 level=100", "REPORT", "REPORT id=m2",
      "REPORT id=m1", "FILTER level_max=50", "EXIT"]),
    ("11_edge_empty", "boundary", "Empty registry and absent ids stay graceful.",
     ["", "   ", "REPORT", "FILTER", "REMOVE id=none",
      "REPORT id=none", "FILTER key=0", "EXIT"]),
    ("12_edge_thresholds", "boundary", "Inclusive level boundaries around voice changes.",
     [f"LOAD id=v{level} key=2 style=JAZZ level={level} notes=61,63"
      for level in (0, 29, 30, 59, 60, 89, 90, 100)] +
     ["FILTER level_min=30 level_max=60",
      "FILTER level_min=60 level_max=60",
      "FILTER level_min=29 level_max=30 sort=level",
      "FILTER level_min=90 level_max=89",
      "FILTER level_max=0", "REPORT", "EXIT"]),
    ("13_edge_zero_neg_extremes", "boundary", "MIDI endpoints force clipping and tension.",
     ["LOAD id=low key=0 style=FOLK level=0 notes=0,1,2,3",
      "LOAD id=high key=11 style=CINEMA level=100 notes=124,125,126,127",
      "LOAD id=mix key=11 style=JAZZ level=100 notes=0,127",
      "FILTER sort=score", "REPORT", "REPORT id=low", "REPORT id=high",
      "FILTER top=0", "EXIT"]),
    ("14_edge_single_and_ties", "boundary", "Single entity, equal scores, id tie-breaks.",
     ["LOAD id=b key=0 style=CLASSIC level=0 notes=60",
      "LOAD id=a key=0 style=CLASSIC level=0 notes=60",
      "LOAD id=c key=0 style=CLASSIC level=0 notes=60",
      "FILTER sort=score top=1", "FILTER sort=id top=1",
      "REPORT", "REPORT id=b", "EXIT"]),
    ("15_cf_early_exits", "control_flow", "Exit halts immediately despite trailing lines.",
     ["LOAD id=e key=0 style=CLASSIC level=5 notes=60",
      "EXIT", "LOAD id=after key=1 style=JAZZ level=10 notes=62",
      "REPORT", "REMOVE id=e"]),
    ("16_cf_loop_continue_break", "control_flow", "Blank/malformed lines continue; QUIT breaks.",
     ["", "LOAD id=q key=2 style=FOLK level=20 notes=50",
      "   ", "BOGUS id=q", "FILTER sort=score",
      "UPDATE id=q", "REPORT id=q", "HARMONIZE id=q level=25",
      "FILTER top=1", "QUIT", "REPORT", "REMOVE id=q"]),
    ("17_err_syntax_args", "error_handling", "Syntax/type failures followed by recovery.",
     ["LOAD id=z key=0 style=CLASSIC level=0",
      "LOAD id=z key=12 style=CLASSIC level=0 notes=60",
      "LOAD id=z key=0 style=UNKNOWN level=0 notes=60",
      "LOAD id=z key=0 style=CLASSIC level=0 notes=60,abc",
      "LOAD id=z id=dup key=0 style=CLASSIC level=0 notes=60",
      "UPDATE id=z", "UPDATE id=z key=1 key=2",
      "FILTER sort=bogus", "ROLLBACK version=x",
      "REPORT id=z extra=1", "LOAD id=ok key=0 style=JAZZ level=30 notes=60,64",
      "REPORT id=ok", "EXIT"]),
    ("18_err_domain_recovery", "error_handling", "Domain failures preserve prior state.",
     ["LOAD id=d key=1 style=FOLK level=10 notes=62",
      "LOAD id=d key=1 style=FOLK level=10 notes=62",
      "REMOVE id=missing", "REPORT id=missing",
      "ROLLBACK version=99", "ROLLBACK version=abc",
      "FILTER level_min=80 level_max=20",
      "HARMONIZE id=missing level=50",
      "UPDATE id=d notes=0,1,2,3",
      "FILTER sort=score", "ROLLBACK version=0", "REPORT",
      "LOAD id=recover key=7 style=CINEMA level=99 notes=127",
      "REPORT id=recover", "EXIT"]),
    ("19_stress_scale", "stress", "Forty tracks and six hundred mixed operations.",
     stress_scale()),
    ("20_stress_adversarial_churn", "stress", "Interleaved churn, rollback, and queries.",
     stress_churn()),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in CASES:
        relative = f"cases/{case_id}.in"
        target = ROOT / relative
        target.write_text("\n".join(lines) + "\n", encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": relative,
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p227_music_harmonizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
