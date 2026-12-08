"""Generate deterministic Shape Shifter protocol cases and manifest."""

import json
import os
import random

TASK_ID = "p392_shape_shifter"
SEED = 7777
ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
MANIFEST = os.path.join(ROOT, "manifest.json")
rng = random.Random(SEED)
CASES = []


def add(case_id, tag, description, lines):
    """Register one input case and write its .in file."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/{}.in".format(case_id),
        "out_file": "cases/{}.out".format(case_id),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    with open(os.path.join(CASE_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


def place(ident, shape, x, y, rot):
    """Canonical PLACE line."""
    return "PLACE id={} shape={} x={} y={} rot={}".format(ident, shape, x, y, rot)


def shift(ident, x, y, rot):
    """Canonical SHIFT line."""
    return "SHIFT id={} idunused=0 x={} y={} rot={}".format(ident, x, y, rot).replace(" idunused=0", "")


def make_pattern(rows, cols, density=45):
    """Build a deterministic comma-separated target pattern."""
    cells = []
    for _ in range(rows * cols):
        if rng.randrange(100) < density:
            cells.append(rng.choice(["S", "T", "C"]) + str(rng.randrange(4)))
        else:
            cells.append(".")
    if all(cell == "." for cell in cells):
        cells[0] = "S0"
    return ",".join(cells)


def basic_cases():
    add("01_smoke_basic", "smoke", "Place three exact pieces and score.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,.",
         place("P1", "S", 0, 0, 0), place("P2", "T", 1, 0, 1),
         place("P3", "C", 0, 1, 2), "SCORE", "LIST sort=fit", "EXIT"])
    add("02_smoke_workflow", "smoke", "Shift, remove and undo across commands.",
        ["INIT rows=2 cols=3 pattern=S0,T1,C2,.,.,.",
         place("P1", "S", 0, 0, 0), place("P2", "T", 1, 0, 2),
         shift("P2", 1, 0, 1), "REMOVE id=P1", "UNDO", "SCORE", "LIST", "EXIT"])


def functional_cases():
    add("03_func_rotate_exact", "functional", "Partial rotation becomes exact.",
        ["INIT rows=3 cols=3 pattern=S0,T1,C2,.,S3,.,.,.,.",
         place("P1", "S", 0, 0, 0), place("P2", "T", 1, 0, 1),
         place("P3", "C", 2, 0, 1), place("P4", "S", 1, 1, 3),
         shift("P3", 2, 0, 2), "SCORE", "LIST sort=fit", "EXIT"])
    add("04_func_mismatch_off", "functional", "Mismatch and off-target classifications.",
        ["INIT rows=2 cols=3 pattern=S0,T1,C2,.,.,.",
         place("P1", "C", 0, 0, 0), place("P2", "T", 1, 0, 1),
         place("P3", "S", 2, 1, 2), "SCORE",
         "LIST status=mismatch", "LIST status=off", "EXIT"])
    add("05_func_remove_recover", "functional", "Remove, replace and unwind two frames.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3",
         place("A", "S", 0, 0, 0), place("B", "T", 1, 0, 1),
         "REMOVE id=A", "SCORE", place("C", "C", 0, 1, 2),
         "UNDO n=1", "UNDO n=1", "SCORE", "LIST", "EXIT"])
    add("06_func_sort_modes", "functional", "All LIST sort keys and top-K ties.",
        ["INIT rows=2 cols=3 pattern=S0,T1,C2,.,.,.",
         place("P1", "S", 0, 0, 0), place("P2", "T", 1, 0, 3),
         place("P3", "C", 2, 0, 0), place("P4", "S", 2, 1, 0),
         "LIST sort=fit limit=2", "LIST sort=x", "LIST sort=y",
         "LIST", "SCORE", "EXIT"])
    add("07_func_filters", "functional", "Shape and status predicates combine.",
        ["INIT rows=3 cols=3 pattern=S0,T1,C2,.,S3,.,.,.,.",
         place("A", "S", 0, 0, 0), place("B", "T", 1, 0, 2),
         place("C", "C", 2, 0, 2), place("D", "S", 1, 1, 3),
         place("E", "C", 2, 2, 0), "LIST shape=SQUARE",
         "LIST status=PARTIAL", "LIST shape=CIRCLE status=EXACT",
         "LIST status=off limit=5", "EXIT"])
    add("08_func_undo_chain", "functional", "Nested rollback chains restore two states.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3",
         place("A", "S", 0, 0, 0), place("B", "T", 1, 0, 1),
         shift("A", 1, 1, 3), "REMOVE id=B", "SCORE", "UNDO n=2",
         "LIST", "UNDO n=2", "SCORE", "LIST", "EXIT"])
    add("09_func_solved", "functional", "Solved, broken and restored solved states.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3",
         place("A", "S", 0, 0, 0), place("B", "T", 1, 0, 1),
         place("C", "C", 0, 1, 2), place("D", "S", 1, 1, 3),
         "SCORE", shift("A", 0, 0, 1), "SCORE", shift("A", 0, 0, 0),
         "SCORE", "LIST sort=fit", "EXIT"])
    add("10_func_reinit", "functional", "INIT clears pieces and history.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3", place("Z", "S", 0, 0, 0),
         "SCORE", "LIST", "INIT rows=3 cols=2 pattern=T0,C1,.,S2,T3,.",
         "SCORE", place("A", "T", 0, 0, 0), "UNDO", "SCORE", "LIST", "EXIT"])


def boundary_cases():
    add("11_edge_empty", "boundary", "Empty target and off-board fit edge.",
        ["INIT rows=2 cols=2 pattern=.,.,.,.", "SCORE", "LIST",
         place("E", "T", 1, 1, 3), "SCORE", "REMOVE id=E", "UNDO", "SCORE", "EXIT"])
    add("12_edge_thresholds", "boundary", "Score basis-point and alert thresholds.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3",
         place("P1", "C", 0, 0, 0), "SCORE", "REMOVE id=P1",
         place("P2", "T", 1, 0, 3), "SCORE", shift("P2", 1, 0, 1),
         "SCORE", place("P1", "S", 0, 0, 0), "SCORE", "EXIT"])
    add("13_edge_zero_neg", "boundary", "Zero, negative and extreme arguments.",
        ["INIT rows=0 cols=2 pattern=.,.", "INIT rows=2 cols=2 pattern=S0,T1,C2,S3",
         place("P1", "S", -1, 0, 0), place("P1", "S", 0, 0, 4),
         "PLACE id=P1 shape=Q x=0 y=0 rot=0", place("P1", "S", 0, 0, 0),
         shift("P1", 9, 0, 0), shift("P1", 1, 1, 3), "SCORE", "EXIT"])
    add("14_edge_ties", "boundary", "Single cell and equal-fit multi-key ties.",
        ["INIT rows=2 cols=2 pattern=T0,T1,C2,.",
         place("P1", "T", 0, 0, 1), place("P2", "T", 1, 0, 0),
         place("P3", "C", 0, 1, 2), place("P4", "S", 1, 1, 0),
         "SCORE", "LIST sort=fit", "LIST sort=fit limit=2", "EXIT"])


def control_cases():
    add("15_cf_early_exits", "control_flow", "QUIT stops before trailing commands.",
        ["BOGUS", "INIT rows=2 cols=2 pattern=S0,T1,C2,S3",
         place("P1", "S", 0, 0, 0), "SCORE", "QUIT", "SCORE", "LIST"])
    add("16_cf_loop_continue", "control_flow", "Errors continue the loop and guards recover.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3", "SCORE", "LIST",
         "REMOVE id=QX", place("P1", "S", 0, 0, 0), place("P2", "T", 0, 0, 1),
         "SHIFT id=P9 x=0 y=0 rot=0", shift("P1", 1, 1, 3),
         "LIST status=off", "SCORE", "UNDO", "SCORE", "EXIT"])


def error_cases():
    add("17_err_syntax", "error_handling", "Syntax and arity errors followed by recovery.",
        [place("P1", "S", 0, 0, 0), "BOGUS",
         "INIT rows=2 cols=2 pattern=S0,T1,C2,S3 extra=1",
         "INIT rows=2 cols=2 pattern=S0,T1,C2",
         "INIT rows=2 cols=2 pattern=S0,T1,C2,S3", "SCORE junk=1",
         "LIST sort=bad", place("P1", "S", 0, 0, 0), "SCORE", "EXIT"])
    add("18_err_domain", "error_handling", "Domain violations do not poison later work.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3",
         "PLACE id=P1 shape=Z x=0 y=0 rot=0",
         "PLACE id=ABCDEFGHIJKLM shape=S x=0 y=0 rot=0",
         "PLACE id=P2 shape=S x=2 y=0 rot=0", place("P3", "S", 0, 0, 0),
         "PLACE id=P4 shape=T x=0 y=0 rot=1", "PLACE id=P3 shape=T x=1 y=0 rot=1",
         place("P4", "T", 1, 0, 1), shift("NOPE", 0, 0, 0),
         "REMOVE id=NOPE", "UNDO", "SCORE", "LIST", "EXIT"])
    add("19_err_history", "error_handling", "History exhaustion and step bounds recover.",
        ["INIT rows=2 cols=2 pattern=S0,T1,C2,S3", "UNDO", "UNDO n=0", "UNDO n=33",
         place("P1", "S", 0, 0, 0), "UNDO n=2", "SCORE", "UNDO n=1", "SCORE",
         place("P2", "T", 1, 0, 1), "UNDO n=1", "LIST", "EXIT"])


def stress_cases():
    rows, cols = 6, 6
    pattern = make_pattern(rows, cols, 48)
    lines = ["INIT rows={} cols={} pattern={}".format(rows, cols, pattern)]
    occupied = {}
    live = {}
    next_id = 0
    while len(lines) < 599:
        action = rng.randrange(10)
        if action < 5 and len(live) < 30:
            free = [(x, y) for y in range(rows) for x in range(cols) if (x, y) not in occupied]
            cell = free[rng.randrange(len(free))]
            ident = "P{}".format(next_id)
            next_id += 1
            occupied[cell] = ident
            live[ident] = cell
            lines.append(place(ident, rng.choice(["S", "T", "C"]), cell[0], cell[1],
                               rng.randrange(4)))
        elif action < 8 and live:
            ident = rng.choice(sorted(live))
            cell = live.pop(ident)
            occupied.pop(cell, None)
            lines.append("REMOVE id={}".format(ident))
        elif action == 8:
            lines.append("SCORE")
        else:
            lines.append("LIST sort={} limit={}".format(
                rng.choice(["id", "x", "y", "fit"]), rng.randrange(1, 8)))
    lines.append("EXIT")
    add("20_stress_scale", "stress", "Six hundred interleaved board operations.",
        lines)

    churn = []
    fixed = ",".join(["S0", "T1", "C2", "."] * 4)
    for _ in range(46):
        churn.extend([
            "INIT rows=4 cols=4 pattern=" + fixed,
            place("A", "S", 0, 0, 0), place("B", "T", 1, 0, 1),
            shift("A", 2, 2, 2), "SCORE", "LIST sort=fit limit=3",
            "UNDO n=2", "UNDO n=1", "LIST",
            place("C", "C", 3, 3, 0), "SCORE", "REMOVE id=C",
        ])
    churn.append("EXIT")
    add("21_stress_churn", "stress", "Repeated create-update-rollback churn cycles.",
        churn)


def main():
    """Create all .in files, then write the canonical manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
