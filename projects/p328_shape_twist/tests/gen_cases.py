#!/usr/bin/env python3
"""Deterministic case generator for the Shape Twist engine (20 cases)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TASK_ID = "p328_shape_twist"


def build(rows):
    return "\n".join(rows) + "\n"


def init(w, h, mask):
    return "INIT %d %d %s" % (w, h, mask)


def piece(pid, kind, rot, flip):
    return "PIECE %s %s %d %d" % (pid, kind, rot, flip)


def place(pid, x, y):
    return "PLACE %s %d %d" % (pid, x, y)


def query(x1, y1, x2, y2):
    return "QUERY %d %d %d %d" % (x1, y1, x2, y2)


def case_smoke_basic():
    return build([
        init(4, 4, "FULL"),
        piece("a", "S", 0, 0),
        place("a", 0, 0),
        "STATS",
        "RANK 3",
        "QUERY 0 0 3 3",
        "QUIT",
    ])


def case_smoke_workflow():
    return build([
        init(5, 5, "RING"),
        piece("t0", "T", 0, 0),
        piece("c0", "C", 0, 0),
        place("t0", 0, 0),
        place("c0", 1, 1),
        "STATS",
        "UNDO",
        "STATS",
        "RANK 2",
        "QUIT",
    ])


def case_masks():
    rows = []
    for mask in ("FULL", "RING", "DIAG", "CORNER", "HALF"):
        rows.append(init(6, 6, mask))
        rows.append("STATS")
        rows.append(query(0, 0, 5, 5))
    rows.append(init(7, 3, "HALF"))
    rows.append("STATS")
    rows.append("QUIT")
    return build(rows)


def case_orientations():
    rows = [init(8, 8, "FULL")]
    for rot in range(4):
        rows.append(piece("t%d" % rot, "T", rot, 0))
    for rot in range(4):
        rows.append(piece("f%d" % rot, "T", rot, 1))
    rows.append(piece("sq", "S", 3, 1))
    rows.append(piece("ci", "C", 2, 0))
    rows.append("RANK 12")
    rows.append("STATS")
    rows.append("QUIT")
    return build(rows)


def case_place_cover():
    rows = [
        init(6, 6, "FULL"),
        piece("s", "S", 0, 0),
        place("s", 0, 0),
        piece("t", "T", 0, 0),
        place("t", 2, 0),
        piece("c", "C", 0, 0),
        place("c", 3, 3),
        "STATS",
        query(0, 0, 1, 1),
        query(2, 2, 4, 3),
        "QUIT",
    ]
    return build(rows)


def case_failure_paths():
    rows = [
        init(4, 4, "FULL"),
        piece("t", "T", 0, 0),
        place("t", -1, 0),
        place("t", 3, 3),
        place("t", 0, 0),
        piece("s1", "S", 0, 0),
        piece("s2", "S", 0, 0),
        place("s1", 0, 0),
        place("s2", 1, 1),
        place("s2", 2, 2),
        "STATS",
        "UNDO 1",
        place("s2", 2, 2),
        "QUIT",
    ]
    return build(rows)


def case_undo_replay():
    rows = [
        init(5, 5, "FULL"),
        piece("a", "S", 0, 0),
        piece("b", "C", 0, 0),
        place("a", 0, 0),
        "STATS",
        place("b", 0, 2),
        "STATS",
        "UNDO 2",
        "STATS",
        "UNDO 1",
        place("b", 0, 1),
        "STATS",
        "QUERY 0 0 4 4",
        "QUIT",
    ]
    return build(rows)


def case_query_ranges():
    rows = [
        init(5, 5, "FULL"),
        piece("s", "S", 0, 0),
        place("s", 0, 0),
        piece("t", "T", 0, 0),
        place("t", 1, 1),
        query(0, 0, 0, 0),
        query(4, 4, 4, 4),
        query(0, 0, 4, 4),
        query(2, 0, 3, 0),
        query(1, 1, 3, 3),
        query(2, 2, 2, 2),
        "QUIT",
    ]
    return build(rows)


def case_rank_ties():
    rows = [
        init(8, 8, "FULL"),
        piece("z9", "S", 0, 0),
        piece("aa", "S", 0, 0),
        piece("a0", "S", 0, 0),
        piece("t1", "T", 1, 0),
        piece("m5", "C", 0, 0),
        "RANK 10",
        place("aa", 0, 0),
        "RANK 10",
        "QUIT",
    ]
    return build(rows)


def case_stats_aggregate():
    rows = [
        init(9, 9, "FULL"),
        piece("s1", "S", 0, 0),
        piece("s2", "S", 1, 1),
        piece("t1", "T", 2, 1),
        piece("c1", "C", 3, 0),
        piece("c2", "C", 0, 1),
        place("s1", 0, 0),
        place("c1", 3, 3),
        place("t1", 6, 0),
        "STATS",
        "RANK 2",
        "STATS",
        "QUIT",
    ]
    return build(rows)


def case_empty():
    return "\n\n   \n\t\n\r\n\n"


def case_thresholds():
    rows = [
        init(1, 1, "FULL"),
        piece("s", "S", 0, 0),
        "RANK 1",
        place("s", 0, 0),
        init(40, 1, "FULL"),
        piece("w", "S", 0, 0),
        place("w", 0, 0),
        init(4, 4, "CORNER"),
        piece("c", "C", 3, 1),
        piece("t", "T", 3, 1),
        piece("q", "T", 2, 0),
        "RANK 1",
        "RANK 5",
        place("t", 0, 0),
        query(0, 0, 0, 0),
        query(3, 0, 3, 0),
        "QUIT",
    ]
    return build(rows)


def case_extremes():
    rows = [
        init(1, 1, "FULL"),
        piece("x", "C", 0, 0),
        place("x", -5, -5),
        place("x", 0, 0),
        "RANK 1",
        "UNDO 0",
        "UNDO -5",
        "UNDO 99",
        "RANK 0",
        "RANK -3",
        "STATS",
        query(0, 0, 0, 0),
        place("x", 9999999, 0),
        "QUIT",
    ]
    return build(rows)


def case_single_tie():
    rows = [
        init(1, 1, "FULL"),
        piece("x", "T", 0, 0),
        "RANK 3",
        place("x", 0, 0),
        init(2, 2, "FULL"),
        piece("z", "S", 0, 0),
        piece("m", "S", 0, 0),
        piece("a", "S", 0, 0),
        place("z", 0, 0),
        "RANK 3",
        "UNDO",
        "RANK 3",
        "STATS",
        "QUIT",
    ]
    return build(rows)


def case_early_exits():
    rows = [
        "STATS",
        query(0, 0, 0, 0),
        "UNDO",
        "RANK 1",
        "PLACE ghost 0 0",
        init(4, 4, "RING"),
        piece("r", "T", 0, 0),
        place("r", 0, 0),
        "STATS",
        "QUIT",
        "STATS",
    ]
    return build(rows)


def case_loop_control():
    rows = [init(6, 6, "FULL")]
    for step in range(10):
        pid = "p%d" % step
        rows.append(piece(pid, ("S", "T", "C")[step % 3], step % 4, step % 2))
        rows.append(place(pid, step % 5, (step * 2) % 5))
        if step % 3 == 0:
            rows.append("UNDO")
        if step % 4 == 0:
            rows.append(query(step % 5, 0, 4, 4))
    rows.append(init(6, 4, "HALF"))
    rows.append(piece("x", "S", 0, 0))
    rows.append(place("x", 3, 0))
    rows.append("STATS")
    rows.append("QUIT")
    return build(rows)


def case_syntax():
    rows = [
        init(4, 4, "FULL"),
        "INIT",
        "INIT 4",
        "INIT 4 4",
        "INIT 4 4 FULL extra",
        "INIT x 4 FULL",
        "INIT 0 4 FULL",
        "INIT 4 4 BOGUS",
        "PIECE a@b S 0 0",
        "PIECE a S 0",
        "PIECE a Q 0 0",
        "PIECE a S 0 0 1",
        "PIECE ok S 4 0",
        "PIECE ok S 0 2",
        "PLACE",
        "PLACE ok 0",
        "PLACE ok x 0",
        "FLIP ok 0 0",
        piece("ok", "S", 0, 0),
        place("ok", 0, 0),
        "STATS",
        "QUIT",
    ]
    return build(rows)


def case_domain():
    rows = [
        init(6, 6, "FULL"),
        piece("a", "S", 0, 0),
        piece("a", "T", 1, 1),
        place("ghost", 0, 0),
        place("a", 1, 1),
        place("a", 0, 0),
        place("a", 0, 0),
        "UNDO 5",
        query(4, 4, 2, 2),
        query(5, 5, 6, 6),
        "RANK 0",
        piece("b", "S", 0, 0),
        place("b", 3, 3),
        "STATS",
        "UNDO",
        place("b", 3, 3),
        "STATS",
        "QUIT",
    ]
    return build(rows)


def case_stress_scale():
    rng = random.Random(2026)
    rows = [init(10, 10, "FULL")]
    kinds = ["S", "T", "C"]
    count = 0
    while len(rows) < 620:
        pid = "s%03d" % count
        rows.append(piece(pid, kinds[count % 3], rng.randrange(0, 4), rng.randrange(0, 2)))
        count += 1
        if count % 3 == 0:
            rows.append(place(pid, rng.randrange(-1, 12), rng.randrange(-1, 12)))
        if len(rows) % 7 == 0:
            rows.append(query(rng.randrange(0, 6), rng.randrange(0, 6), 9, 9))
        if len(rows) % 37 == 0:
            rows.append("RANK 4")
        if len(rows) % 13 == 0:
            rows.append("STATS")
        if len(rows) % 17 == 0:
            rows.append("UNDO 2")
    rows.append("STATS")
    rows.append("RANK 10")
    rows.append("QUIT")
    return build(rows)


def case_stress_churn():
    rng = random.Random(2026)
    rows = []
    board = 9
    rows.append(init(board, board, "FULL"))
    counter = 0
    while len(rows) < 560:
        counter += 1
        roll = rng.randrange(0, 100)
        if roll < 30:
            pid = "k%03d" % counter
            rows.append(piece(pid, ("S", "T", "C")[counter % 3], rng.randrange(0, 4), rng.randrange(0, 2)))
        elif roll < 55:
            target = "k%03d" % rng.randrange(1, max(counter, 2))
            rows.append(place(target, rng.randrange(-1, board + 1), rng.randrange(-1, board + 1)))
        elif roll < 68:
            rows.append("UNDO %d" % rng.randrange(0, 4))
        elif roll < 78:
            rows.append(query(rng.randrange(0, board), rng.randrange(0, board), board - 1, board - 1))
        elif roll < 88:
            rows.append("RANK %d" % rng.randrange(1, 8))
        elif roll < 95:
            rows.append("STATS")
        else:
            board = 6 + (counter % 4)
            rows.append(init(board, board, ("FULL", "RING", "HALF", "CORNER")[counter % 4]))
        if len(rows) % 41 == 0:
            rows.append("STATS")
    rows.append("RANK 5")
    rows.append("QUIT")
    return build(rows)


CASES = [
    ("01_smoke_basic", "smoke", "Init, one square placement, stats, rank, full query.",
     case_smoke_basic()),
    ("02_smoke_workflow", "smoke", "Ring board with triangle and circle, undo and re-rank.",
     case_smoke_workflow()),
    ("03_func_masks", "functional", "All five silhouette masks with stats and full-range queries.",
     case_masks()),
    ("04_func_orientations", "functional", "Every rotation and flip of all three shape kinds ranked.",
     case_orientations()),
    ("05_func_place_cover", "functional", "Sequential placements increasing covered silhouette cells.",
     case_place_cover()),
    ("06_func_failure_paths", "functional", "Bounds, misfit, occupied and duplicate-anchor failures with recovery.",
     case_failure_paths()),
    ("07_func_undo_replay", "functional", "Multi-step undo restores coverage, then re-place and query.",
     case_undo_replay()),
    ("08_func_query_ranges", "functional", "Single cell, border, interior and full-board range scans.",
     case_query_ranges()),
    ("09_func_rank_ties", "functional", "Identical fit counts resolved by ascending identifier.",
     case_rank_ties()),
    ("10_func_stats_aggregate", "functional", "Mixed kinds, placed ratio, mean footprint and history depth.",
     case_stats_aggregate()),
    ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output and exit code zero.",
     case_empty()),
    ("12_edge_thresholds", "boundary", "Extreme board ratios, rot 3/4 and flip 0/1/2 boundaries.",
     case_thresholds()),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative and oversized integers across commands.",
     case_extremes()),
    ("14_edge_single_and_ties", "boundary", "One-cell boards, zero-fit pieces and identifier ties.",
     case_single_tie()),
    ("15_cf_early_exits", "control_flow", "Guard clauses reject pre-init commands, QUIT stops the stream.",
     case_early_exits()),
    ("16_cf_loop_continue_break", "control_flow", "Alternating successes and failures with periodic undo and re-init.",
     case_loop_control()),
    ("17_err_syntax_args", "error_handling", "Bad arity, bad integers, bad ids, bad kinds, unknown command, recovery.",
     case_syntax()),
    ("18_err_domain_recovery", "error_handling", "Duplicate ids, unknown pieces, deep undo, bad rects, then recovery.",
     case_domain()),
    ("19_stress_scale", "stress", "620 deterministic mixed commands on a full 10x10 silhouette.",
     case_stress_scale()),
    ("20_stress_adversarial_churn", "stress", "Interleaved add, place, undo, query, rank, stats and re-init.",
     case_stress_churn()),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, description, content in CASES:
        in_name = cid + ".in"
        out_name = cid + ".out"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(content)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
