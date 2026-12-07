#!/usr/bin/env python3
"""Generate the deterministic 20-case semantic preservation suite."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
rng = random.Random(2026)
CASES = []


def add_case(case_id, tag, lines, description):
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASE_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "INIT 4 4", "ADD A SQ 1", "PLACE A 0 0 0", "QUERY BOARD",
    "QUERY PIECE A", "QUERY TOP 2", "STATS", "QUIT", "STATS",
], "Initialization, one placement, board/piece/top queries and quit.")

add_case("02_smoke_workflow", "smoke", [
    "INIT 6 5", "ADD A L 1", "ADD B T 1", "PLACE A 0 0 0",
    "PLACE B 3 0 0", "QUERY FREE", "QUERY HINT", "UNDO 1",
    "QUERY BOARD", "STATS",
], "Two distinct polyominoes, hint search, undo and aggregate report.")

add_case("03_func_init_add", "functional", [
    "INIT 7 6", "ADD sq2 SQ 2", "ADD line1 LN 2", "ADD ell L 1",
    "ADD tee T 2", "ADD zed Z 1", "QUERY PIECE sq2", "QUERY PIECE zed",
    "QUERY TOP 2", "REMOVE tee", "QUERY PIECE tee", "STATS",
], "All five shape families, scaled sizes and inventory removal.")

add_case("04_func_place_move", "functional", [
    "INIT 5 5", "ADD A SQ 1", "PLACE A 0 0 0", "PLACE A 1 1 0",
    "QUERY BOARD", "QUERY TOP 3", "PLACE A 3 2 1", "QUERY PIECE A",
    "QUERY FREE", "UNDO 2", "QUERY BOARD", "STATS",
], "Placement update, self-overlap avoidance and double rollback.")

add_case("05_func_overlap_bounds", "functional", [
    "INIT 5 4", "ADD A SQ 1", "ADD B LN 1", "PLACE A 0 0 0",
    "PLACE B 0 0 0", "PLACE B 3 0 0", "PLACE B 4 0 0",
    "PLACE A 4 3 0", "QUERY BOARD", "UNDO 2", "QUERY BOARD",
    "QUERY FREE", "STATS",
], "Overlap rejection, edge bounds and recovery of prior placements.")

add_case("06_func_undo_chain", "functional", [
    "INIT 6 6", "ADD A SQ 1", "ADD B L 1", "PLACE A 0 0 0",
    "PLACE B 2 0 0", "REMOVE A", "UNDO 1", "UNDO 1", "UNDO 1",
    "QUERY BOARD", "UNDO 3", "QUERY BOARD", "QUERY TOP 4",
    "UNDO 9", "STATS",
], "LIFO replay across add, place and remove plus over-deep undo.")

add_case("07_func_query_board", "functional", [
    "INIT 8 7", "ADD a LN 1", "ADD b L 2", "ADD c T 1",
    "PLACE a 0 0 0", "PLACE b 4 0 0", "PLACE c 1 4 1",
    "QUERY BOARD", "QUERY HINT", "QUERY FREE", "QUERY TOP 5",
    "STATS",
], "Board rendering plus mixed rotations and free-space inspection.")

add_case("08_func_rank_top", "functional", [
    "INIT 9 6", "ADD z9 SQ 1", "ADD a1 SQ 1", "ADD m5 SQ 1",
    "ADD big LN 2", "PLACE z9 0 0 0", "PLACE a1 2 0 0",
    "PLACE m5 4 0 0", "PLACE big 0 3 0", "QUERY TOP 2",
    "QUERY TOP 4", "QUERY TOP 9", "REMOVE big", "QUERY TOP 3",
    "QUERY HINT", "STATS",
], "Coverage-descending ranking with lexicographic tie breaks and K clipping.")

add_case("09_func_free_components", "functional", [
    "INIT 9 7", "ADD a SQ 1", "ADD b L 1", "ADD c LN 1",
    "PLACE a 0 0 0", "PLACE b 6 0 0", "PLACE c 0 5 0",
    "QUERY FREE", "QUERY BOARD", "REMOVE a", "QUERY FREE",
    "REMOVE b", "QUERY FREE", "STATS",
], "Four-neighbour BFS with multiple free components and largest area.")

add_case("10_func_stats_median", "functional", [
    "INIT 10 8", "ADD p1 SQ 1", "ADD p2 LN 1", "ADD p3 T 1",
    "ADD p4 L 2", "PLACE p1 0 0 0", "PLACE p2 2 0 0",
    "PLACE p3 5 0 0", "PLACE p4 0 3 0", "STATS", "REMOVE p4",
    "STATS", "REMOVE p2", "STATS", "UNDO 4", "STATS",
], "Integer fill basis points, mean hundredths and lower median counts.")

add_case("11_edge_empty", "boundary", ["", "   ", "\t", "  \r", ""],
         "Empty and whitespace-only input must be silent success.")

add_case("12_edge_thresholds", "boundary", [
    "INIT 1 40", "ADD one LN 1", "PLACE one 0 0 1", "QUERY FREE",
    "QUERY HINT", "INIT 40 1", "ADD wide LN 1", "PLACE wide 0 0 0",
    "PLACE wide 37 0 0", "PLACE wide 38 0 0", "QUERY TOP 1",
    "ADD five LN 5", "PLACE five 15 0 0", "QUERY PIECE five",
    "STATS",
], "Exact minimum/maximum dimensions, edge origins and size-five scaling.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "INIT 0 0", "INIT -1 4", "INIT 4 -1", "ADD bad SQ 0",
    "ADD neg LN -2", "INIT 4 4", "ADD A SQ 1", "PLACE A -1 0 0",
    "PLACE A 0 -1 0", "PLACE A 3 3 0", "PLACE A 0 0 -1",
    "UNDO 0", "UNDO -2", "QUERY TOP 0", "QUERY TOP -3",
    "PLACE A 0 0 0", "STATS",
], "Zero, negative and extreme values followed by a valid recovery.")

add_case("14_edge_single_and_ties", "boundary", [
    "INIT 1 1", "QUERY BOARD", "QUERY FREE", "QUERY TOP 1",
    "STATS", "QUERY HINT", "INIT 6 4", "ADD b SQ 1", "ADD a SQ 1",
    "ADD c SQ 1", "PLACE c 0 0 0", "PLACE b 2 0 0",
    "PLACE a 4 0 0", "QUERY TOP 3", "QUERY TOP 1", "STATS",
], "Single-cell board and equal-score ranking ties resolved by identifier.")

add_case("15_cf_early_exits", "control_flow", [
    "INIT 3 3", "ADD A SQ 1", "PLACE A 0 0 0", "PLACE A 2 2 0",
    "QUERY TOP 1", "", "QUIT", "BOGUS", "STATS", "ADD late LN 1",
], "Guard-clause recovery followed by an early EOF-style quit exit.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "INIT 7 7", "ADD a SQ 1", "ADD b T 1", "ADD c LN 1",
    "ADD d L 1", "PLACE a 0 0 0", "PLACE b 2 0 0", "PLACE c 5 0 1",
    "PLACE c 5 0 0", "PLACE c 0 6 0", "PLACE d 2 2 1",
    "PLACE d 2 2 2", "QUERY HINT", "QUERY FREE", "UNDO 3",
    "QUERY BOARD", "QUERY TOP 2", "STATS", "REMOVE a", "QUERY HINT",
], "Alternating successes and skips exercise scan, continue and short-circuit paths.")

add_case("17_err_syntax_args", "error_handling", [
    "INIT 4 4", "INIT", "INIT 5", "INIT x 4", "INIT 5 y",
    "BOGUS", "ADD", "ADD bad-id? SQ 1", "ADD ok XX 1",
    "ADD ok SQ x", "ADD ok SQ 1 extra", "PLACE ok 0 0",
    "PLACE ok 0 0 0 extra", "QUERY", "QUERY BOARD extra",
    "QUERY NOPE", "QUERY TOP", "QUERY TOP x", "STATS extra",
    "UNDO x", "QUIT extra", "STATS",
], "Unknown commands, token counts, integer syntax and query arity.")

add_case("18_err_domain_recovery", "error_handling", [
    "INIT 5 5", "ADD A SQ 1", "ADD A SQ 1", "ADD B LN 1",
    "PLACE C 0 0 0", "PLACE A 4 4 0", "PLACE A 0 0 0",
    "PLACE B 0 0 0", "PLACE B 2 0 0", "REMOVE C", "REMOVE B",
    "UNDO 1", "QUERY BOARD", "QUERY HINT", "PLACE A 1 1 0",
    "QUERY FREE", "UNDO 3", "QUERY BOARD", "STATS",
], "Duplicate, absent, bounds, overlap and delete errors followed by recovery.")

lines = ["INIT 20 20"]
for i in range(200):
    lines.append("ADD P%03d SQ 1" % i)
for i in range(100):
    lines.append("PLACE P%03d %d %d 0" % (i, (i % 10) * 2, (i // 10) * 2))
for i in range(60):
    lines.append("QUERY TOP 5")
    lines.append("STATS")
    lines.append("QUERY FREE")
for i in range(10):
    lines.append("QUERY HINT")
    lines.append("QUERY PIECE P120")
add_case("19_stress_scale", "stress", lines,
         "501-command full-board scale test with ranking, stats and hint scans.")

lines = ["INIT 15 15", "ADD seed1 SQ 1", "PLACE seed1 0 0 0",
         "ADD seed2 LN 1", "PLACE seed2 3 0 0", "ADD seed3 T 1",
         "PLACE seed3 7 0 0", "ADD seed4 L 1", "PLACE seed4 11 0 2"]
known = ["seed1", "seed2", "seed3", "seed4"]
next_id = 0
while len(lines) < 600:
    choice = rng.random()
    if choice < 0.29:
        if rng.random() < 0.18:
            lines.append("ADD broken? SQ %d" % rng.randint(1, 5))
        else:
            block_id = "C%03d" % next_id
            next_id += 1
            shape = rng.choice(["SQ", "LN", "L", "T", "Z"])
            size = rng.randint(1, 5)
            lines.append("ADD %s %s %d" % (block_id, shape, size))
            known.append(block_id)
    elif choice < 0.59:
        block_id = rng.choice(known)
        x = rng.randint(-2, 16)
        y = rng.randint(-2, 16)
        rot = rng.randint(-1, 4)
        lines.append("PLACE %s %d %d %d" % (block_id, x, y, rot))
    elif choice < 0.69:
        block_id = rng.choice(known)
        lines.append("REMOVE " + block_id)
    elif choice < 0.79:
        lines.append("UNDO %d" % rng.randint(1, 7))
    elif choice < 0.86:
        lines.append("QUERY TOP %d" % rng.randint(1, 8))
    elif choice < 0.92:
        lines.append("QUERY FREE")
    elif choice < 0.97:
        lines.append("STATS")
    else:
        lines.append("QUERY HINT")
add_case("20_stress_adversarial_churn", "stress", lines,
         "599 deterministic interleaved add/place/remove/undo/query operations.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p320_pattern_block_challenge",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                   encoding="utf-8")
print("generated", len(CASES), "cases")
