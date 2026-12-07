#!/usr/bin/env python3
"""Deterministic generator for the Jigsaw Mania semantic-preservation suite."""

import json
import os
import random

SEED = 2026
ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")


def emit(name, tag, lines, description):
    """Write one .in file and return its manifest record."""
    os.makedirs(CASES_DIR, exist_ok=True)
    in_file = "cases/%s.in" % name
    out_file = "cases/%s.out" % name
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(os.path.join(ROOT, in_file), "w", encoding="utf-8") as handle:
        handle.write(body)
    return {
        "id": name,
        "tag": tag,
        "in_file": in_file,
        "out_file": out_file,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def case_smoke_basic():
    lines = [
        "INIT 2 2",
        "PLACE 1 0 0 0",
        "PLACE 4 1 1 0",
        "STATE",
        "STATS",
        "QUIT",
    ]
    return emit("01_smoke_basic", "smoke", lines, "2x2 init, two correct placements, state and stats.")


def case_smoke_workflow():
    lines = [
        "INIT 3 3",
        "PLACE 1 0 0 0",
        "PLACE 5 1 1 0",
        "ROTATE 5 90",
        "HINT 5",
        "HINT 1",
        "UNDO 1",
        "STATE",
        "STATS",
        "QUIT",
    ]
    return emit("02_smoke_workflow", "smoke", lines, "Init, place, rotate, hint and undo round trip.")


def case_func_place_rotate():
    lines = ["INIT 3 3"]
    for pid in range(1, 10):
        row = (pid - 1) // 3
        col = (pid - 1) % 3
        lines.append("PLACE %d %d %d 0" % (pid, row, col))
        if pid % 3 == 0:
            lines.append("ROTATE %d 90" % pid)
            lines.append("ROTATE %d 270" % pid)
    lines.append("STATE")
    lines.append("STATS")
    lines.append("QUERY CORRECT")
    lines.append("QUIT")
    return emit("03_func_place_rotate", "functional", lines, "Every piece placed; rotations cycle back to zero.")


def case_func_undo_replay():
    lines = [
        "INIT 3 3",
        "PLACE 1 0 0 0",
        "PLACE 2 0 1 0",
        "ROTATE 2 90",
        "PLACE 3 0 2 0",
        "HINT 1",
        "UNDO 2",
        "STATE",
        "UNDO 3",
        "STATE",
        "UNDO 1",
        "QUERY PIECE 2",
        "UNDO 5",
        "STATS",
        "QUIT",
    ]
    return emit("04_func_undo_replay", "functional", lines, "Layered undo replay over place, rotate and hint records.")


def case_func_query_kinds():
    lines = [
        "INIT 3 4",
        "PLACE 1 0 0 0",
        "PLACE 7 1 2 0",
        "PLACE 12 2 3 90",
        "PLACE 5 1 1 180",
        "QUERY SLOT 0 0",
        "QUERY SLOT 1 2",
        "QUERY SLOT 2 3",
        "QUERY PIECE 1",
        "QUERY PIECE 12",
        "QUERY CORRECT",
        "QUERY EMPTY",
        "QUERY ROW 1",
        "QUERY COL 2",
        "QUERY NEIGH 1 1",
        "QUERY MISROT",
        "QUIT",
    ]
    return emit("05_func_query_kinds", "functional", lines, "Slot, piece, row, column, neighbour and misrotation queries.")


def case_func_ranking_order():
    lines = [
        "INIT 4 4",
        "PLACE 16 3 3 0",
        "PLACE 2 0 1 0",
        "PLACE 9 2 1 0",
        "PLACE 4 1 0 0",
        "PLACE 12 3 0 90",
        "QUERY ORDER",
        "QUERY TOP 3",
        "QUERY TOP 0",
        "STATS",
        "QUIT",
    ]
    return emit("06_func_ranking_order", "functional", lines, "Composite ordering and top-K rotation ranking with ties.")


def case_func_stats_eff():
    lines = ["INIT 4 4"]
    placed = [1, 2, 3, 5, 8, 13, 16]
    for pid in placed:
        row = (pid - 1) // 4
        col = (pid - 1) % 4
        lines.append("PLACE %d %d %d 0" % (pid, row, col))
    lines.append("PLACE 7 0 1 180")
    lines.append("PLACE 9 1 3 90")
    lines.append("STATS")
    lines.append("QUERY CORRECT")
    lines.append("QUERY EMPTY")
    lines.append("QUIT")
    return emit("07_func_stats_eff", "functional", lines, "Efficiency permille with mixed correct and misrotated pieces.")


def case_func_occupied_move():
    lines = [
        "INIT 2 3",
        "PLACE 1 0 0 0",
        "PLACE 2 0 0 0",
        "PLACE 1 0 1 0",
        "PLACE 2 0 0 0",
        "PLACE 3 0 1 0",
        "QUERY SLOT 0 0",
        "QUERY SLOT 0 1",
        "PLACE 1 1 1 90",
        "STATE",
        "QUERY PIECE 1",
        "QUIT",
    ]
    return emit("08_func_occupied_move", "functional", lines, "Occupied-slot rejection followed by piece relocation.")


def case_func_hint_history():
    lines = [
        "INIT 3 3",
        "PLACE 5 1 1 0",
        "HINT 5",
        "ROTATE 5 90",
        "HINT 5",
        "ROTATE 5 270",
        "HINT 5",
        "UNDO 1",
        "HINT 5",
        "UNDO 4",
        "QUERY PIECE 5",
        "STATS",
        "QUIT",
    ]
    return emit("09_func_hint_history", "functional", lines, "Hints interleaved with rotations and undo budget.")


def case_func_cross_state():
    lines = [
        "INIT 2 2",
        "PLACE 1 0 0 0",
        "PLACE 2 0 1 90",
        "STATE",
        "INIT 4 4",
        "QUERY EMPTY",
        "STATS",
        "PLACE 6 1 1 0",
        "PLACE 11 2 2 0",
        "UNDO 1",
        "STATE",
        "QUIT",
    ]
    return emit("10_func_cross_state", "functional", lines, "Re-init resets state and history across commands.")


def case_edge_empty():
    lines = ["", "   ", "\t", "", "QUIT"]
    return emit("11_edge_empty", "boundary", lines, "Whitespace-only input terminates cleanly with no output lines.")


def case_edge_thresholds():
    lines = [
        "INIT 1 1",
        "PLACE 1 0 0 0",
        "ROTATE 1 90",
        "ROTATE 1 270",
        "PLACE 1 0 0 0",
        "PLACE 1 0 1 0",
        "PLACE 1 1 0 0",
        "QUERY ROW 0",
        "QUERY COL 0",
        "QUERY SLOT 0 0",
        "QUERY TOP 1",
        "QUERY TOP 5",
        "STATS",
        "QUIT",
    ]
    return emit("12_edge_thresholds", "boundary", lines, "Exact boundary comparisons on a 1x1 board.")


def case_edge_zero_neg_extremes():
    lines = [
        "INIT 2 2",
        "PLACE 0 0 0 0",
        "PLACE 1 -1 0 0",
        "PLACE 1 0 -1 0",
        "PLACE 1 0 0 -90",
        "ROTATE 1 -90",
        "ROTATE 1 0",
        "ROTATE 1 360",
        "UNDO 0",
        "UNDO -3",
        "QUERY TOP 0",
        "QUERY MISROT",
        "QUIT",
    ]
    return emit("13_edge_zero_neg_extremes", "boundary", lines, "Zero, negative and extreme numeric argument handling.")


def case_edge_single_and_ties():
    lines = [
        "INIT 1 4",
        "PLACE 1 0 0 0",
        "PLACE 2 0 1 0",
        "PLACE 3 0 2 0",
        "PLACE 4 0 3 0",
        "ROTATE 2 180",
        "ROTATE 3 180",
        "QUERY TOP 2",
        "QUERY TOP 4",
        "STATS",
        "RANKX",
        "QUIT",
    ]
    return emit("14_edge_single_and_ties", "boundary", lines, "Full single row with rotation ties and unknown command.")


def case_cf_early_exits():
    lines = [
        "STATE",
        "STATS",
        "QUERY CORRECT",
        "INIT 2 2",
        "PLACE 9 0 0 0",
        "PLACE 1 0 0 45",
        "PLACE 1 0 0 0",
        "HINT 1",
        "UNDO 1",
        "QUIT",
        "PLACE 2 0 1 0",
        "STATE",
    ]
    return emit("15_cf_early_exits", "control_flow", lines, "Guard clauses, pre-init failures and QUIT early exit.")


def case_cf_loop_continue_break():
    lines = ["INIT 5 5"]
    for pid in range(1, 26, 2):
        row = (pid - 1) // 5
        col = (pid - 1) % 5
        lines.append("PLACE %d %d %d 0" % (pid, row, col))
    for pid in range(2, 26, 4):
        lines.append("ROTATE %d 90" % pid)
        lines.append("HINT %d" % pid)
    lines.append("QUERY MISROT")
    lines.append("QUERY ORDER")
    lines.append("QUERY TOP 7")
    lines.append("UNDO 6")
    lines.append("QUERY CORRECT")
    lines.append("STATS")
    lines.append("QUIT")
    return emit("16_cf_loop_continue_break", "control_flow", lines, "Interleaved scans, skips and a bulk undo burst.")


def case_err_syntax_args():
    lines = [
        "INIT",
        "INIT 2",
        "INIT 2 3 4",
        "INIT x 2",
        "INIT 0 3",
        "BOGUS 1 2",
        "PLACE 1 0 0",
        "PLACE one 0 0 0",
        "PLACE 1 0 0 0",
        "PLACE 1 0",
        "ROTATE",
        "ROTATE 1 x",
        "ROTATE 1 45",
        "HINT",
        "HINT 0",
        "UNDO",
        "UNDO x",
        "INIT 3 3",
        "STATE",
        "QUIT",
    ]
    return emit("17_err_syntax_args", "error_handling", lines, "Malformed arity, types and values before a clean recovery.")


def case_err_domain_recovery():
    lines = [
        "INIT 3 3",
        "PLACE 0 0 0 0",
        "PLACE 10 0 0 0",
        "PLACE 1 0 0 45",
        "PLACE 1 3 0 0",
        "PLACE 1 0 3 0",
        "PLACE 1 0 0 0",
        "PLACE 2 0 0 0",
        "ROTATE 99 90",
        "HINT 42",
        "QUERY PIECE 0",
        "QUERY PIECE 77",
        "QUERY SLOT 9 9",
        "UNDO 1",
        "PLACE 2 0 1 0",
        "ROTATE 2 90",
        "HINT 2",
        "QUERY MISROT",
        "STATE",
        "STATS",
        "QUIT",
    ]
    return emit("18_err_domain_recovery", "error_handling", lines, "Domain failures followed by successful recovery commands.")


def case_stress_scale():
    rng = random.Random(SEED)
    rows = 8
    cols = 8
    total = rows * cols
    lines = ["INIT %d %d" % (rows, cols)]
    counter = 0
    while counter < 600:
        pick = rng.randrange(100)
        if pick < 46:
            pid = rng.randrange(1, total + 1)
            row = rng.randrange(0, rows)
            col = rng.randrange(0, cols)
            rot = rng.choice([0, 0, 90, 180, 270])
            lines.append("PLACE %d %d %d %d" % (pid, row, col, rot))
        elif pick < 66:
            pid = rng.randrange(1, total + 1)
            delta = rng.choice([-270, -180, -90, 90, 180, 270])
            lines.append("ROTATE %d %d" % (pid, delta))
        elif pick < 76:
            pid = rng.randrange(1, total + 1)
            lines.append("HINT %d" % pid)
        elif pick < 86:
            lines.append("UNDO %d" % rng.randrange(1, 4))
        elif pick < 92:
            lines.append("QUERY CORRECT")
        elif pick < 96:
            lines.append("QUERY MISROT")
        elif pick < 99:
            lines.append("STATS")
        else:
            lines.append("QUERY ORDER")
        counter += 1
    lines.append("STATE")
    lines.append("QUIT")
    return emit("19_stress_scale", "stress", lines, "600 deterministic mixed commands on an 8x8 board.")


def case_stress_adversarial_churn():
    rng = random.Random(SEED + 7)
    rows = 6
    cols = 6
    total = rows * cols
    lines = ["INIT %d %d" % (rows, cols)]
    counter = 0
    while counter < 420:
        pick = rng.randrange(100)
        if pick < 40:
            pid = rng.randrange(1, total + 1)
            row = rng.randrange(0, rows)
            col = rng.randrange(0, cols)
            rot = rng.choice([0, 90, 180, 270])
            lines.append("PLACE %d %d %d %d" % (pid, row, col, rot))
        elif pick < 58:
            pid = rng.randrange(1, total + 1)
            lines.append("ROTATE %d %d" % (pid, rng.choice([90, 180, 270])))
        elif pick < 70:
            pid = rng.randrange(1, total + 1)
            lines.append("HINT %d" % pid)
        elif pick < 82:
            lines.append("UNDO %d" % rng.randrange(1, 5))
        elif pick < 88:
            row = rng.randrange(0, rows)
            col = rng.randrange(0, cols)
            lines.append("PLACE %d %d %d 0" % (rng.randrange(1, total + 1), row, col))
        elif pick < 93:
            lines.append("QUERY ROW %d" % rng.randrange(0, rows))
        elif pick < 97:
            lines.append("QUERY PIECE %d" % rng.randrange(1, total + 1))
        else:
            lines.append("STATS")
        counter += 1
    lines.append("STATE")
    lines.append("STATS")
    lines.append("QUIT")
    return emit("20_stress_adversarial_churn", "stress", lines, "420 interleaved place/rotate/hint/undo/query churn commands.")


def case_func_misrot_scan():
    lines = ["INIT 4 4"]
    for pid in (2, 5, 6, 11, 14, 15):
        row = (pid - 1) // 4
        col = (pid - 1) % 4
        lines.append("PLACE %d %d %d 0" % (pid, row, col))
    lines.append("ROTATE 2 180")
    lines.append("ROTATE 6 90")
    lines.append("ROTATE 15 270")
    lines.append("PLACE 9 0 0 0")
    lines.append("QUERY MISROT")
    lines.append("QUERY CORRECT")
    lines.append("QUERY ORDER")
    lines.append("QUIT")
    return emit("21_func_misrot_scan", "functional", lines, "Misrotation scan over home and away placements.")


def case_func_top_rotation():
    lines = ["INIT 5 3"]
    for pid in range(1, 16):
        row = (pid - 1) // 3
        col = (pid - 1) % 3
        lines.append("PLACE %d %d %d 0" % (pid, row, col))
    deltas = {1: 90, 4: 180, 7: 270, 10: 90, 13: 180}
    for pid in sorted(deltas):
        lines.append("ROTATE %d %d" % (pid, deltas[pid]))
    lines.append("QUERY TOP 5")
    lines.append("QUERY ORDER")
    lines.append("QUERY CORRECT")
    lines.append("STATS")
    lines.append("QUIT")
    return emit("22_func_top_rotation", "functional", lines, "Top-K rotation ordering with duplicated rotation values.")


def main():
    records = [
        case_smoke_basic(),
        case_smoke_workflow(),
        case_func_place_rotate(),
        case_func_undo_replay(),
        case_func_query_kinds(),
        case_func_ranking_order(),
        case_func_stats_eff(),
        case_func_occupied_move(),
        case_func_hint_history(),
        case_func_cross_state(),
        case_edge_empty(),
        case_edge_thresholds(),
        case_edge_zero_neg_extremes(),
        case_edge_single_and_ties(),
        case_cf_early_exits(),
        case_cf_loop_continue_break(),
        case_err_syntax_args(),
        case_err_domain_recovery(),
        case_stress_scale(),
        case_stress_adversarial_churn(),
        case_func_misrot_scan(),
        case_func_top_rotation(),
    ]
    manifest = {
        "schema_version": "2.0",
        "task_id": "p260_jigsaw_mania",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    path = os.path.join(ROOT, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases to %s" % (len(records), CASES_DIR))


if __name__ == "__main__":
    main()
