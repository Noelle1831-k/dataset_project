"""Deterministic generator for the lights-puzzle semantic preservation suite."""

import json
import os
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 2026


def board_all_on(rows, cols):
    lines = ["INIT %d %d" % (rows, cols)]
    for r in range(rows):
        for c in range(cols):
            lines.append("SET %d %d 1" % (r, c))
    return lines


def stress_scale():
    rnd = random.Random(SEED)
    lines = ["INIT 6 6"]
    for step in range(620):
        pick = rnd.randint(0, 11)
        r = rnd.randint(0, 6)
        c = rnd.randint(0, 6)
        if pick <= 5:
            lines.append("SET %d %d %d" % (r, c, rnd.randint(0, 1)))
        elif pick <= 8:
            lines.append("CLICK %d %d" % (r, c))
        elif pick == 9:
            lines.append(rnd.choice(["UNDO", "STATE", "COUNT", "STATS"]))
        else:
            lines.append(rnd.choice(["EVAL", "SOLVE"]))
        if step % 37 == 0:
            lines.append("STATE")
    lines.append("QUIT")
    return lines


def stress_churn():
    rnd = random.Random(SEED + 1)
    lines = ["INIT 4 5"]
    for step in range(360):
        pick = rnd.randint(0, 8)
        r = rnd.randint(0, 4)
        c = rnd.randint(0, 5)
        if pick <= 3:
            lines.append("CLICK %d %d" % (r, c))
        elif pick <= 5:
            lines.append("SET %d %d %d" % (r, c, rnd.randint(0, 1)))
        elif pick == 6:
            lines.append("UNDO")
        elif pick == 7:
            lines.append(rnd.choice(["COUNT", "EVAL"]))
        else:
            lines.append("SOLVE")
        if step % 29 == 0:
            lines.append("STATS")
        if step % 97 == 96:
            lines.append("INIT %d %d" % (rnd.randint(2, 5), rnd.randint(2, 5)))
    lines.append("UNDO")
    lines.append("STATE")
    return lines


def build_cases():
    specs = []

    specs.append(("01_smoke_basic", "smoke", [
        "INIT 3 3",
        "SET 0 0 1",
        "SET 1 1 1",
        "STATE",
        "COUNT",
        "EVAL",
        "STATS",
    ], "basic init, set, state and stats"))

    specs.append(("02_smoke_workflow", "smoke", [
        "INIT 3 3",
        "CLICK 0 0",
        "CLICK 2 2",
        "STATE",
        "SOLVE",
        "UNDO",
        "STATE",
        "STATS",
        "QUIT",
    ], "click, solve, undo workflow"))

    specs.append(("03_func_set_state", "functional", [
        "INIT 4 4",
        "SET 0 3 1", "SET 3 0 1", "SET 2 2 1",
        "STATE", "COUNT", "EVAL", "STATS",
    ], "set several cells and inspect state"))

    specs.append(("04_func_click_cross", "functional", [
        "INIT 4 5",
        "CLICK 0 0", "STATE",
        "CLICK 0 2", "STATE",
        "CLICK 3 4", "COUNT", "STATS",
    ], "cross toggles at corner, edge and corner"))

    specs.append(("05_func_undo_chain", "functional", [
        "INIT 3 4",
        "SET 1 1 1",
        "CLICK 0 0",
        "SET 2 3 1",
        "UNDO", "STATE",
        "UNDO", "STATE",
        "UNDO", "STATE",
        "UNDO",
        "STATS",
    ], "undo SET and CLICK entries back to empty"))

    specs.append(("06_func_solve_basic", "functional", [
        "INIT 3 3",
        "SOLVE",
        "SET 0 0 1",
        "SOLVE",
        "STATE",
        "CLICK 0 1",
        "SOLVE",
        "UNDO",
        "SOLVE",
    ], "solve empty board and single-light boards"))

    specs.append(("07_func_solve_tie", "functional", [
        "INIT 2 3",
        "SET 0 0 1", "SET 0 2 1",
        "SOLVE",
        "SET 1 1 1",
        "SOLVE",
        "STATS",
    ], "tie-breaking among equal-length press lists"))

    specs.append(("08_func_eval_metrics", "functional", [
        "INIT 3 4",
        "EVAL",
        "SET 0 0 1", "EVAL",
        "SET 2 3 1", "EVAL",
        "CLICK 1 1", "EVAL",
        "UNDO", "EVAL",
    ], "energy and solvability change over time"))

    specs.append(("09_func_stats_flow", "functional", [
        "INIT 5 5",
        "CLICK 2 2",
        "SET 0 0 1",
        "CLICK 4 4",
        "SOLVE",
        "COUNT",
        "STATS",
        "UNDO",
        "STATS",
        "INIT 2 2",
        "STATS",
        "SOLVE",
    ], "counters across commands and re-init reset"))

    specs.append(("10_func_reinit_reset", "functional", [
        "INIT 3 3",
        "SET 0 0 1", "CLICK 1 1",
        "STATS",
        "INIT 2 4",
        "STATE",
        "STATS",
        "UNDO",
        "SOLVE",
    ], "re-init clears history and statistics"))

    specs.append(("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t\t",
        "",
    ], "empty and whitespace-only input produces no output"))

    specs.append(("12_edge_thresholds", "boundary", [
        "INIT 1 1", "SET 0 0 1", "SOLVE", "CLICK 0 0", "SOLVE",
        "INIT 1 6", "SET 0 5 1", "SOLVE",
        "INIT 6 1", "SET 5 0 1", "SOLVE",
        "INIT 6 6", "STATE",
        "INIT 0 3",
        "INIT 7 7",
        "INIT 3 7",
        "INIT -1 3",
        "INIT 3 0",
    ], "dimension boundary sweep 1..6 versus 0 and 7"))

    specs.append(("13_edge_zero_neg_extremes", "boundary", [
        "INIT 3 3",
        "SET -1 0 1",
        "SET 0 -1 1",
        "SET 3 0 1",
        "SET 0 3 1",
        "SET +0 +1 1",
        "SET 2 2 2",
        "SET 2 2 -1",
        "CLICK -0 1",
        "SET 1000001 0 1",
        "SET 0 0 1",
        "STATE",
    ], "negative, signed and extreme integer arguments"))

    specs.append(("14_edge_single_and_ties", "boundary", [
        "INIT 1 1", "SOLVE", "CLICK 0 0", "SOLVE", "CLICK 0 0", "SOLVE",
        "INIT 1 4", "SET 0 0 1", "SOLVE",
        "SET 0 1 1", "SOLVE",
        "INIT 4 1", "SET 0 0 1", "SET 1 0 1", "SOLVE",
    ], "single-row and single-column edge boards"))

    specs.append(("15_cf_early_exits", "control_flow", [
        "INIT 2 2",
        "BOGUS 1 2",
        "STATE",
        "QUIT EXTRA",
        "SET 0 0 1",
        "CLICK 1 1",
        "SOLVE",
        "QUIT",
        "STATE",
        "INIT 4 4",
    ], "unknown commands and QUIT argument guard"))

    specs.append(("16_cf_loop_break", "control_flow", [
        "",
        "INIT 3 3",
        "   ",
        "CLICK 0 0",
        "NOPE",
        "CLICK 2 2",
        "",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE",
        "SOLVE NOPE",
        "SOLVE",
        "COUNT EXTRA",
        "STATS",
        "EVAL",
    ], "blank line skipping, guard clauses and empty undo"))

    specs.append(("17_err_syntax_args", "error_handling", [
        "INIT",
        "INIT 3",
        "INIT 3 3 3",
        "INIT a b",
        "INIT 3.5 3",
        "SET",
        "SET 0 0",
        "SET 0 0 1 9",
        "SET x y z",
        "CLICK",
        "CLICK 1",
        "CLICK 1 1 1",
        "UNDO 1",
        "SOLVE 1",
        "STATE 1",
        "COUNT 1",
        "EVAL 1",
        "STATS 1",
        "INIT 3 3",
        "STATE",
    ], "malformed arity and non-integer arguments"))

    specs.append(("18_err_domain_recovery", "error_handling", [
        "SET 0 0 1",
        "CLICK 0 0",
        "UNDO",
        "SOLVE",
        "STATE",
        "INIT 2 2",
        "SET 0 0 5",
        "SET 2 2 1",
        "CLICK 5 5",
        "INIT 8 8",
        "INIT 2 2",
        "SET 1 1 1",
        "SOLVE",
        "UNDO",
        "STATE",
        "STATS",
    ], "domain errors followed by valid recovery"))

    lines = stress_scale()
    specs.append(("19_stress_scale", "stress", lines,
                  "620 deterministic mixed commands on a 6x6 board"))

    lines = stress_churn()
    specs.append(("20_stress_adversarial_churn", "stress", lines,
                  "interleaved churn with re-init and undo"))

    specs.append(("21_func_solve_medium", "functional", [
        "INIT 5 5",
        "SET 0 0 1", "SET 0 1 1", "SET 1 0 1", "SOLVE",
        "CLICK 2 2", "SOLVE",
        "SET 4 4 1", "SET 3 3 1", "SOLVE",
        "STATE", "COUNT",
    ], "solver on 5x5 boards with mixed patterns"))

    lines = board_all_on(6, 6)
    lines.extend(["SOLVE", "COUNT", "EVAL", "STATS", "CLICK 0 0", "SOLVE"])
    specs.append(("22_edge_all_on", "boundary", lines,
                  "fully lit 6x6 board solve and click"))

    return specs


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    specs = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p111_board_game_puzzle_solver",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for (cid, tag, lines, desc) in specs:
        text = "\n".join(lines)
        if text.strip() == "":
            text = "\n\n   \n"
        else:
            text = text + "\n"
        path = CASES / (cid + ".in")
        path.write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("wrote %d cases" % len(specs))


if __name__ == "__main__":
    main()
