#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases and manifest."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p234_video_editor"
RNG = random.Random(2026)


def stress_scale():
    lines = []
    for i in range(250):
        cid = f"c{i}"
        kind = "V" if i % 3 else "A"
        lines.append(f"ADD {cid} {i * 400} {90 + (i % 7) * 30} {kind} {-450 + (i % 19) * 50}")
    for j in range(360):
        cid = f"c{(j * 37) % 250}"
        if j % 9 == 0:
            lines.append(f"TRIM {cid} {120 + (j % 11) * 25}")
        elif j % 9 == 1:
            lines.append(f"EFFECT {cid} {['none', 'blur', 'sepia', 'mono', 'vivid'][j % 5]} {(j * 317) % 10001}")
        elif j % 9 == 2:
            lines.append(f"AUDIO {cid} {-3000 + (j * 101) % 6001}")
        elif j % 9 == 3:
            lines.append(f"OVERLAY {cid} {(j * 7) % 65}")
        elif j % 9 == 4:
            low = max(0, (j % 80) * 1200)
            lines.append(f"QUERY {low} {low + 2400}")
        elif j % 9 == 5:
            lines.append(f"RANK {5 + (j % 20)}")
        elif j % 9 == 6:
            lines.append("STATS")
        elif j % 9 == 7:
            lines.append(f"EXPORT {max(0, (j % 60) * 1600)} {max(0, (j % 60) * 1600) + 5000}")
        else:
            lines.append(f"UNDO")
    return "\n".join(lines)


def stress_churn():
    lines = []
    for i in range(180):
        kind = "A" if i % 5 == 0 else "V"
        lines.append(f"ADD s{i} {i * 600} {150 + (i % 9) * 40} {kind} {-2500 + (i % 21) * 250}")
    for j in range(420):
        current = f"s{(j * 23) % 300}"
        mode = j % 12
        if mode == 0:
            lines.append(f"TRIM {current} {50 + (j % 13) * 37}")
        elif mode == 1:
            lines.append(f"EFFECT {current} {['vivid', 'mono', 'none', 'blur', 'sepia'][j % 5]} {(j * 719) % 10001}")
        elif mode == 2:
            lines.append(f"AUDIO {current} {-3000 + (j * 333) % 6001}")
        elif mode == 3:
            lines.append(f"OVERLAY {current} {(j * 13) % 65}")
        elif mode == 4:
            low = max(0, (j % 100) * 1000)
            lines.append(f"QUERY {low} {low + 3000}")
        elif mode == 5:
            lines.append(f"RANK {3 + (j % 30)}")
        elif mode == 6:
            lines.append("STATS")
        elif mode == 7:
            low = max(0, (j % 70) * 1400)
            lines.append(f"EXPORT {low} {low + 4200}")
        elif mode == 8:
            lines.append("UNDO")
        elif mode == 9:
            pair = (j * 17) % 178
            lines.append(f"MERGE s{pair} s{pair + 1} m{j}")
        elif mode == 10:
            lines.append(f"ADD fresh{j} {j * 900} {100 + j % 500} V {j % 2000}")
        else:
            lines.append(f"TRIM missing{j} {10 + j}")
    return "\n".join(lines)


TEST_CASES = [
    ("01_smoke_basic", "smoke", """ADD intro 0 4000 V 0
EFFECT intro sepia 2500
OVERLAY intro 2
QUERY 0 5000
RANK 2
STATS
EXPORT 0 4000
""" , "Basic import, effect, query, rank and export."),
    ("02_smoke_workflow", "functional", """ADD v1 0 1000 V 100
ADD v2 1000 500 V 300
MERGE v1 v2 vx
EFFECT vx vivid 4000
OVERLAY vx 3
ADD a1 1500 800 A -1200
AUDIO a1 500
QUERY 0 2400
STATS
""", "End-to-end timeline workflow."),
    ("03_func_add_trim", "functional", """ADD a 0 1000 V 0
ADD b 1200 600 A -400
TRIM a 1600
TRIM b 300
QUERY 0 2000
STATS
RANK 2
""", "Add and trim state transitions."),
    ("04_func_effects_audio", "functional", """ADD v 0 2400 V 800
EFFECT v blur 1000
AUDIO v -3000
EFFECT v mono 10000
ADD a 2500 1700 A 3000
EFFECT a sepia 5000
AUDIO a 0
QUERY 0 4500
RANK 2
STATS
""", "Filter intensities and signed audio adjustments."),
    ("05_func_overlay_cap", "functional", """ADD x 0 500 V 0
OVERLAY x 64
OVERLAY x 1
ADD y 600 500 A 0
OVERLAY y 32
OVERLAY y 32
RANK 2
STATS
""", "Overlay updates, cap and aggregate count."),
    ("06_func_merge_weighted", "functional", """ADD p 0 300 V -900
EFFECT p mono 3000
OVERLAY p 1
ADD q 300 700 V 300
EFFECT q vivid 0
MERGE p q pq
QUERY 0 1000
RANK 1
STATS
""", "Contiguous merge with duration-weighted fields."),
    ("07_func_undo_chain", "functional", """ADD u 0 900 V 100
TRIM u 500
EFFECT u vivid 6000
OVERLAY u 4
AUDIO u -700
UNDO
AUDIO u 0
UNDO
UNDO
UNDO
QUERY 0 1000
STATS
UNDO
QUERY 0 1000
""", "Snapshot undo chain and replay."),
    ("08_func_query_ranges", "functional", """ADD a 0 200 V 0
ADD b 200 300 V 0
ADD c 600 100 A 0
QUERY 0 0
QUERY 199 200
QUERY 500 700
QUERY 900 1000
EXPORT 0 1000
""", "Closed-interval scans and empty ranges."),
    ("09_func_rank_ties", "functional", """ADD z 0 1000 V 0
ADD a 0 1000 V 0
ADD m 1000 1000 A 0
ADD b 1000 1000 V 0
RANK 4
ADD n 2000 500 V 0
EFFECT n vivid 10000
RANK 2
""", "Multi-key sort with score and ID tie breaks."),
    ("10_func_export_stats", "functional", """ADD a 0 100 V 100
ADD b 100 200 A -300
ADD c 300 300 V 500
ADD d 600 400 A 700
EFFECT c sepia 4000
OVERLAY d 3
STATS
EXPORT 100 600
EXPORT 0 1000
RANK 4
""", "Even-count median, averages and export cost."),
    ("11_edge_empty", "boundary", "\n   \n\t\n", "Empty and whitespace-only input."),
    ("12_edge_thresholds", "boundary", """ADD top 1000000 1000000 V 3000
EFFECT top vivid 10000
OVERLAY top 64
TRIM top 1000000
QUERY 1000000 1000000
EXPORT 1000000 1000000
ADD bad 1000001 1 V 0
ADD bad2 0 1000001 V 0
ADD bad3 0 1 V 3001
EFFECT top blur 10001
OVERLAY top 65
RANK 1000000
""", "Exact inclusive limits and just-over-limit errors."),
    ("13_edge_zero_neg_extremes", "boundary", """ADD z 0 1 A -3000
ADD n 1 2 V -2999
AUDIO z -3000
AUDIO n 3000
STATS
RANK 2
QUERY 0 0
EXPORT 0 3
""", "Zero start, one-millisecond clips and negative gain."),
    ("14_edge_single_ties", "boundary", """ADD only 7 333 V -1
RANK 9
QUERY 7 7
STATS
ADD t1 20 100 V 0
ADD t2 20 100 V 0
ADD t3 20 100 V 0
RANK 2
UNDO
UNDO
RANK 5
""", "Single entity, repeated ties and small-K clamping."),
    ("15_cf_early_exits", "control_flow", """ADD early 0 100 V 0
RANK 1
QUIT
ADD late 100 100 V 0
THIS IS NOT EXECUTED
""", "QUIT stops the loop before later commands."),
    ("16_cf_loop_continue_break", "control_flow", "\n".join([
        "ADD c0 0 100 V 0",
        "",
        "BADCOMMAND 1 2",
        "ADD c1 100 200 A -50",
        "   ",
        "EFFECT nope vivid 10",
        "EFFECT c1 mono 9000",
        "OVERLAY c0 1",
        "QUERY 0 500",
        "TRIM ghost 10",
        "TRIM c1 120",
        "AUDIO c0 -300",
        "RANK 3",
        "STATS",
        "QUIT",
        "STATS",
    ]) + "\n", "Blank lines, invalid lines and recovery inside the loop."),
    ("17_cf_alternating_state", "control_flow", """ADD a 0 700 V 1
UNDO
ADD a 0 800 V 2
TRIM a 650
UNDO
EFFECT a sepia 7000
UNDO
OVERLAY a 9
UNDO
ADD b 900 300 A -10
AUDIO b -3000
UNDO
QUERY 0 1000
STATS
""", "Alternating mutation and rollback guards."),
    ("18_err_syntax_args", "error_handling", """NOPE
ADD
ADD a 0 100
ADD a x 100 V 0
ADD a 0 100 Q 0
ADD a 0 100 V nope
TRIM a
TRIM a 0
EFFECT a blur
EFFECT a glow 10
AUDIO a 3001
OVERLAY a -1
QUERY 10 5
RANK 0
EXPORT x y
""", "Unknown commands, arity and malformed domain arguments."),
    ("19_err_domain_recovery", "error_handling", """ADD keep 0 500 V 0
TRIM missing 100
EFFECT missing blur 100
AUDIO missing 10
OVERLAY missing 1
ADD keep 1 200 V 0
EFFECT keep vivid 9000
TRIM keep 300
AUDIO keep -500
OVERLAY keep 2
QUERY 0 600
STATS
RANK 1
EXPORT 0 500
""", "Missing-ID errors followed by valid state recovery."),
    ("20_err_merge_limits", "error_handling", """ADD a 0 100 V 0
ADD b 101 100 V 0
ADD c 100 100 A 0
ADD d 200 100 V 0
MERGE a b m1
MERGE a c m2
MERGE a a m3
MERGE a d m3
MERGE a d m4
MERGE a d a
ADD big 1000000 1000000 V 0
RANK 4
STATS
""", "Non-contiguous, kind, duplicate and self merge failures."),
    ("21_stress_scale", "stress", stress_scale() + "\n", "650-command deterministic scale workload."),
    ("22_stress_churn", "stress", stress_churn() + "\n", "600-command interleaved churn with undo and errors."),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, content, description in TEST_CASES:
        with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write(content)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print(f"generated {len(TEST_CASES)} cases")


if __name__ == "__main__":
    main()
