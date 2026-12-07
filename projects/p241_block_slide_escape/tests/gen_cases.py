"""Generate the deterministic 20-case semantic suite for Block Slide Escape."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
CASE_DIR.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)
CASES = []

DIRS = ["U", "D", "L", "R"]


def add(cid, tag, description, lines):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    })


def solve_l1():
    return [
        "INIT 1",
        "BLOCK DEL B2",
        "MOVE D", "MOVE D", "MOVE D", "MOVE D",
        "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    ]


add("01_smoke_basic", "smoke", "Initialise, inspect and quit cleanly.", [
    "INIT 1",
    "STATE",
    "STATE CELL 0 0",
    "QUIT",
])
add("02_smoke_workflow", "smoke", "Move a blocker, inspect it, then undo.", [
    "INIT 1",
    "BLOCK MOVE B2 U 1",
    "STATE BLOCK B2",
    "UNDO 1",
    "STATE BLOCK B2",
    "STATS",
])
add("03_func_init_state", "functional", "All three level presets and initial summaries.", [
    "INIT 1", "STATE",
    "INIT 2", "STATE",
    "INIT 3", "STATE",
    "STATE CELL 6 6",
    "STATE CELL 9 9",
])
add("04_func_block_crud", "functional", "Add, inspect, delete and re-add obstacles.", [
    "INIT 1",
    "BLOCK ADD X1 2 0 1 1",
    "STATE BLOCK X1",
    "STATE CELL 2 0",
    "BLOCK DEL X1",
    "STATE CELL 2 0",
    "BLOCK DEL X1",
    "BLOCK ADD X2 1 3 2 2",
    "STATE BLOCK X2",
    "BLOCK ADD X2 1 3 1 1",
])
add("05_func_slide_rules", "functional", "Exact multi-cell sliding and collision branches.", [
    "INIT 1",
    "BLOCK MOVE B1 D 1",
    "STATE BLOCK B1",
    "BLOCK MOVE B1 D 1",
    "STATE BLOCK B1",
    "BLOCK MOVE B1 R 1",
    "BLOCK MOVE B1 L 2",
    "STATE BLOCK B1",
    "MOVE D",
    "BLOCK MOVE B1 D 3",
    "STATE",
])
add("06_func_escape_rank", "functional", "Clear the exit route and record a completed run.", [
    "INIT 1",
    "BLOCK MOVE B2 U 1",
    "MOVE D", "MOVE D", "MOVE D", "MOVE D",
    "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "STATE",
    "RANK",
    "MOVE R",
])
add("07_func_undo_replay", "functional", "Single and grouped undo including after escape.", [
    "INIT 1",
    "MOVE D", "MOVE D", "MOVE D",
    "BLOCK MOVE B2 U 1",
    "MOVE R", "MOVE R",
    "UNDO 2",
    "STATE BLOCK B2",
    "UNDO 3",
    "STATE",
    "BLOCK MOVE B2 U 1",
    "MOVE D", "MOVE D", "MOVE D", "MOVE D",
    "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "UNDO 2",
    "STATE",
    "MOVE R", "MOVE R",
    "RANK",
])
add("08_func_state_queries", "functional", "Cell and block query states and missing ids.", [
    "INIT 2",
    "STATE CELL 0 0",
    "STATE CELL 0 1",
    "STATE CELL 5 5",
    "STATE CELL -1 0",
    "STATE BLOCK B2",
    "STATE BLOCK Z9",
    "BLOCK ADD P9 3 0 2 1",
    "STATE CELL 3 1",
    "STATE BLOCK P9",
    "STATE",
])
add("09_func_stats_global", "functional", "Global counters survive INIT but undo restores run counters.", [
    "INIT 1",
    "MOVE D", "MOVE R",
    "INIT 2",
    "MOVE D", "MOVE D",
    "UNDO 1",
    "STATS",
    "BOGUS",
    "RANK",
    "STATS",
])
add("10_func_rank_ties", "functional", "Equal action totals tie-break by level then run id.", [
    "INIT 1", "BLOCK DEL B2",
    "MOVE D", "MOVE D", "MOVE D", "MOVE D",
    "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "INIT 1", "BLOCK DEL B2",
    "MOVE D", "MOVE D", "MOVE D", "MOVE D",
    "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "INIT 2",
    "MOVE D", "MOVE D", "MOVE D", "MOVE D", "MOVE D",
    "MOVE R", "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "RANK 2", "RANK 50",
])
add("11_edge_empty", "boundary", "Empty stdin yields empty output.", [])
add("12_edge_thresholds", "boundary", "Limits, zero steps and exact range boundaries.", [
    "INIT 3",
    "BLOCK MOVE B1 R 0",
    "BLOCK MOVE B1 R 9",
    "BLOCK MOVE B1 R 10",
    "BLOCK ADD AA 0 0 1 1",
    "BLOCK ADD AB 0 0 6 1",
    "BLOCK ADD AC 0 0 7 1",
    "MOVE U",
    "MOVE L",
    "UNDO 999",
    "RANK 0",
    "RANK 1",
    "RANK 50",
    "RANK 51",
    "STATE CELL 6 6",
])
add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and oversized values fail safely.", [
    "INIT 0", "INIT 4", "INIT -1",
    "INIT 1",
    "BLOCK ADD Z1 -1 0 1 1",
    "BLOCK ADD Z2 0 -1 1 1",
    "BLOCK ADD Z3 0 0 0 1",
    "BLOCK ADD Z4 0 0 1 0",
    "BLOCK ADD Z5 4 4 1 1",
    "BLOCK ADD Z6 3 3 2 2",
    "UNDO 0",
    "UNDO -2",
    "STATE CELL 99 99",
    "STATS",
])
add("14_edge_single_and_ties", "boundary", "Single-cell additions and deterministic equal scores.", [
    "INIT 1", "BLOCK DEL B2",
    "BLOCK ADD S1 2 0 1 1", "BLOCK DEL S1",
    "MOVE D", "MOVE D",
    "BLOCK ADD S2 4 2 1 1", "BLOCK DEL S2",
    "MOVE D", "MOVE D", "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "INIT 1", "BLOCK DEL B2",
    "MOVE D", "MOVE D", "MOVE D", "MOVE D",
    "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "RANK 5",
])
add("15_cf_early_exits", "control_flow", "Guard clauses, short errors, QUIT and ignored trailing input.", [
    "",
    "MOVE R",
    "STATE",
    "INIT 1",
    "BLOCK MOVE X1 D 1",
    "MOVE U",
    "BLOCK MOVE B2 U 1",
    "MOVE D",
    "QUIT now",
    "QUIT",
    "MOVE D",
    "STATE",
])
add("16_cf_loop_continue_break", "control_flow", "Interleaved blank, malformed and alternating commands.", [
    "",
    "INIT 2",
    "STATE",
    "",
    "MOVE D", "BADCMD", "MOVE D", "BLOCK MOVE B3 L 1",
    "STATE BLOCK B3", "MOVE R", "STATE BLOCK NOPE", "MOVE R",
    "MOVE D", "UNDO 1", "MOVE D", "MOVE D", "MOVE D",
    "STATE", "RANK", "STATS", "QUIT",
])
add("17_err_syntax_args", "error_handling", "Malformed command names, ids, directions and arity.", [
    "INIT",
    "INIT one",
    "INIT 1 extra",
    "BLOCK",
    "BLOCK ADD",
    "BLOCK ADD x1 0 1 1 1",
    "BLOCK ADD X1 0 1 1",
    "BLOCK ADD X1 0 1 1 1 extra",
    "BLOCK MOVE B1 Z 1",
    "BLOCK MOVE B1 D 1 2",
    "MOVE",
    "MOVE UP",
    "UNDO",
    "UNDO x",
    "STATE",
    "STATE BLOCK",
    "STATE CELL 1",
    "STATS extra",
    "RANK 1 2",
    "INIT 1",
    "STATE",
])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", [
    "INIT 1",
    "BLOCK ADD B1 2 2 1 1",
    "BLOCK ADD Q1 0 0 1 1",
    "BLOCK ADD Q2 1 1 4 4",
    "MOVE R",
    "MOVE D",
    "UNDO 1",
    "BLOCK MOVE Q1 R 1",
    "BLOCK DEL Q1",
    "BLOCK MOVE B2 D 1",
    "BLOCK MOVE B2 U 1",
    "MOVE D", "MOVE D", "MOVE D", "MOVE D",
    "MOVE R", "MOVE R", "MOVE R", "MOVE R",
    "MOVE R",
    "UNDO 1",
    "BLOCK ADD Q3 3 0 1 1",
    "STATE",
    "STATS",
])


def stress_scale():
    lines = ["INIT 1"]
    for i in range(560):
        pick = RNG.randrange(100)
        if pick < 28:
            lines.append("MOVE " + RNG.choice(DIRS))
        elif pick < 50:
            bid = RNG.choice(["B1", "B2", "B3", "X1", "X2", "X3", "Q9"])
            lines.append("BLOCK MOVE %s %s %d" % (bid, RNG.choice(DIRS), RNG.randint(1, 3)))
        elif pick < 61:
            lines.append("BLOCK ADD X%d %d %d %d %d" % (
                i, RNG.randrange(6), RNG.randrange(6), RNG.randint(1, 2), RNG.randint(1, 2)))
        elif pick < 69:
            lines.append("BLOCK DEL " + RNG.choice(["B1", "B2", "X1", "X2", "NOPE"]))
        elif pick < 80:
            lines.append("UNDO " + str(RNG.randint(1, 5)))
        elif pick < 88:
            lines.append("STATE CELL %d %d" % (RNG.randrange(7), RNG.randrange(7)))
        elif pick < 94:
            lines.append("STATE")
        elif pick < 98:
            lines.append("RANK %d" % RNG.randint(1, 5))
        else:
            lines.append("BADCMD")
    lines.extend(["STATS", "RANK 5", "QUIT"])
    return lines


def stress_churn():
    lines = []
    for cycle in range(4):
        lines.extend(["INIT 1", "BLOCK DEL B2"])
        for _ in range(12):
            act = RNG.randrange(7)
            if act < 3:
                lines.append("MOVE " + RNG.choice(DIRS))
            elif act == 3:
                lines.append("BLOCK MOVE B1 %s %d" % (RNG.choice(DIRS), RNG.randint(1, 2)))
            elif act == 4:
                lines.append("BLOCK ADD C%d %d %d 1 1" % (
                    cycle * 10 + RNG.randrange(10), RNG.randrange(5), RNG.randrange(5)))
            elif act == 5:
                lines.append("UNDO " + str(RNG.randint(1, 3)))
            else:
                lines.append("STATE CELL %d %d" % (RNG.randrange(5), RNG.randrange(5)))
        lines.extend(["MOVE D", "MOVE D", "MOVE D", "MOVE D",
                      "MOVE R", "MOVE R", "MOVE R", "MOVE R"])
        lines.extend(["STATE", "UNDO 2", "STATE", "RANK 3"])
    lines.extend(["STATS", "RANK 10", "QUIT"])
    return lines


add("19_stress_scale", "stress", "Six hundred deterministic mixed commands at scale.", stress_scale())
add("20_stress_adversarial_churn", "stress", "Repeated escape, undo and editing churn.", stress_churn())

for item in CASES:
    text = "\n".join(item["lines"])
    if text:
        text += "\n"
    (CASE_DIR / (item["id"] + ".in")).write_text(text, encoding="utf-8")

manifest = {
    "schema_version": "2.0",
    "task_id": "p241_block_slide_escape",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [
        {
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        }
        for item in CASES
    ],
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
