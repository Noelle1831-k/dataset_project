"""Deterministic semantic-preservation test corpus for the board game engine.

Writes tests/cases/*.in and tests/manifest.json. Fixed seed 2026 keeps every
stress transcript byte-identical across runs and machines.
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p295_board_game_challenge"
SEED = 2026


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def in_box(value, limit):
    return clamp(value, 0, limit - 1)


def random_box(rng, rows, cols):
    r1 = in_box(rng.randint(0, rows - 1), rows)
    r2 = in_box(rng.randint(0, rows - 1), rows)
    c1 = in_box(rng.randint(0, cols - 1), cols)
    c2 = in_box(rng.randint(0, cols - 1), cols)
    return "QUERY %d %d %d %d" % (r1, c1, r2, c2)


def stress_commands(rng, rows, cols, count):
    """Weighted valid-leaning transcript that keeps the engine busy."""
    lines = ["INIT 4 %d %d" % (rows, cols)]
    verbs = ["PLACE", "PLACE", "MOVE", "MOVE", "MOVE", "UNDO", "QUERY",
             "PATH", "RANK", "STATS"]
    for i in range(count):
        verb = verbs[rng.randrange(len(verbs))]
        if verb == "PLACE":
            lines.append("PLACE %d %d %d" % (rng.randint(0, rows - 1),
                                             rng.randint(0, cols - 1),
                                             rng.randint(1, 99)))
        elif verb == "MOVE":
            step = rng.choice(["1 0", "-1 0", "0 1", "0 -1"])
            lines.append("MOVE " + step)
        elif verb == "UNDO":
            lines.append("UNDO")
        elif verb == "QUERY":
            lines.append(random_box(rng, rows, cols))
        elif verb == "PATH":
            lines.append("PATH %d %d" % (rng.randint(0, rows - 1),
                                         rng.randint(0, cols - 1)))
        elif verb == "RANK":
            lines.append("RANK %d" % rng.randint(1, rows * cols + 6))
        else:
            lines.append("STATS")
    return lines


def churn_commands(rng, rows, cols, count):
    """Adversarial interleaving of add / move / delete-ish / undo / scan."""
    lines = ["INIT 2 %d %d" % (rows, cols), "STATS"]
    for i in range(count):
        mode = i % 5
        if mode == 0:
            lines.append("PLACE %d %d %d" % (rng.randint(0, rows - 1),
                                             rng.randint(0, cols - 1),
                                             rng.randint(1, 40)))
        elif mode == 1:
            lines.append("MOVE " + rng.choice(["1 0", "-1 0", "0 1", "0 -1"]))
        elif mode == 2:
            lines.append("UNDO")
        elif mode == 3:
            lines.append(random_box(rng, rows, cols))
        else:
            if i % 10 == 4:
                lines.append("INIT 3 %d %d" % (rows, cols))
            else:
                lines.append("RANK 3")
    return lines


def build_cases():
    rng = random.Random(SEED)
    cases = []

    cases.append(("01_smoke_basic", "smoke",
                  "Minimal init/state round trip on a small board.",
                  ["INIT 1 3 3", "STATS", "QUIT"]))
    cases.append(("02_smoke_workflow", "smoke",
                  "Place, walk, and report after a two-step outing.",
                  ["INIT 2 4 5", "PLACE 0 1 30", "MOVE 0 1", "STATS", "QUIT"]))

    cases.append(("03_func_init_variants", "functional",
                  "Every scenario id across several board shapes.",
                  ["INIT 1 2 2", "STATS", "INIT 2 3 7", "STATS",
                   "INIT 3 6 6", "STATS", "INIT 4 4 9", "STATS",
                   "INIT 5 5 5", "STATS", "QUIT"]))
    cases.append(("04_func_place_collect", "functional",
                  "Token placement then harvesting while walking a row.",
                  ["INIT 2 1 6", "PLACE 0 1 7", "PLACE 0 2 55",
                   "PLACE 0 3 21", "MOVE 0 1", "MOVE 0 1", "MOVE 0 1",
                   "STATS", "QUIT"]))
    cases.append(("05_func_undo_replay", "functional",
                  "Undo unwinds placement and movement snapshots in order.",
                  ["INIT 3 4 4", "PLACE 1 1 12", "MOVE 1 0",
                   "PLACE 2 2 9", "MOVE 0 1", "UNDO", "UNDO", "STATS",
                   "UNDO", "UNDO", "UNDO", "STATS", "QUIT"]))
    cases.append(("06_func_query_ranges", "functional",
                  "Rectangle scans including reversed corner arguments.",
                  ["INIT 3 5 6", "PLACE 1 2 50", "MOVE 1 0",
                   "QUERY 0 0 4 5", "QUERY 1 2 3 4", "QUERY 3 4 1 2",
                   "QUERY 0 0 0 0", "QUERY 2 2 2 2", "STATS", "QUIT"]))
    cases.append(("07_func_path_costs", "functional",
                  "Dijkstra costs from the start corner to far cells.",
                  ["INIT 4 6 7", "PATH 0 0", "PATH 0 6", "PATH 5 0",
                   "PATH 5 6", "MOVE 1 0", "PATH 5 6", "PATH 0 0",
                   "STATS", "QUIT"]))
    cases.append(("08_func_rank_ties", "functional",
                  "Ranking with clamped k and deterministic tie ordering.",
                  ["INIT 3 2 2", "RANK 1", "RANK 2", "RANK 3", "RANK 4",
                   "RANK 5", "RANK 9", "INIT 5 3 3", "RANK 7", "QUIT"]))
    cases.append(("09_func_energy_budget", "functional",
                  "Energy drains until a move is refused, then recovers.",
                  ["INIT 5 2 2", "MOVE 1 0", "MOVE 1 0", "MOVE 0 1",
                   "MOVE -1 0", "MOVE -1 0", "MOVE 0 -1", "MOVE 1 0",
                   "MOVE 1 0", "MOVE 0 1", "MOVE -1 0", "MOVE -1 0",
                   "MOVE 0 -1", "MOVE 1 0", "MOVE 1 0", "MOVE 0 1",
                   "MOVE -1 0", "MOVE -1 0", "MOVE 0 -1", "STATS",
                   "QUIT"]))
    cases.append(("10_func_occupied_and_bounds", "functional",
                  "Duplicate placement and off-board coordinates are refused.",
                  ["INIT 2 3 4", "PLACE 1 1 20", "PLACE 1 1 30",
                   "PLACE 5 0 9", "PLACE 0 5 9", "PLACE 0 0 1",
                   "PLACE 0 2 99", "QUERY 0 0 1 2", "STATS", "QUIT"]))
    cases.append(("21_func_token_economy", "functional",
                  "Score arithmetic across several collected tokens.",
                  ["INIT 3 2 5", "PLACE 0 1 3", "PLACE 1 0 8",
                   "PLACE 1 1 17", "PLACE 0 2 64", "MOVE 0 1",
                   "MOVE 0 1", "MOVE 1 0", "MOVE 1 0", "STATS",
                   "QUERY 0 1 1 2", "QUIT"]))
    cases.append(("22_func_full_sweep", "functional",
                  "Cross-command sweep touching every verb twice.",
                  ["INIT 4 5 7", "PLACE 2 3 45", "PLACE 0 4 11",
                   "PATH 4 4", "RANK 6", "QUERY 2 1 4 4", "MOVE 1 0",
                   "MOVE 1 0", "MOVE 0 1", "MOVE 0 1", "STATS",
                   "UNDO", "PATH 4 4", "QUERY 0 0 4 4", "RANK 12",
                   "STATS", "QUIT"]))

    cases.append(("11_edge_empty", "boundary",
                  "Whitespace-only stdin produces no output at all.",
                  ["", "   ", "\t\t", "", "  \t  "]))
    cases.append(("12_edge_thresholds", "boundary",
                  "Dimension, scenario, rank, and energy limits swept.",
                  ["INIT 1 2 2", "STATS", "PATH 1 1", "RANK 1", "RANK 4",
                   "RANK 5", "QUERY 1 1 1 1", "MOVE 1 0", "MOVE 0 1",
                   "STATS", "INIT 5 20 20", "STATS", "PATH 19 19",
                   "RANK 400", "RANK 401", "QUERY 0 0 19 19",
                   "MOVE 1 0", "MOVE 1 0", "STATS", "QUIT"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "Zero, negative, signed, and oversized arguments.",
                  ["INIT 0 2 2", "INIT -1 2 2", "INIT 6 2 2", "INIT 2 1 2",
                   "INIT 2 21 2", "INIT 2 2 2 9", "INIT 2 2 2", "STATS",
                   "PLACE -1 0 5", "PLACE 0 -1 5", "PLACE 0 0 0",
                   "PLACE 0 0 100", "PLACE 0 0 -5", "PLACE 0 0 5",
                   "MOVE -2 0", "MOVE 999 0", "MOVE 0 0", "RANK 0",
                   "RANK -3", "QUERY -1 -1 0 0", "PATH -1 0", "STATS",
                   "INIT +2 +3 +4", "STATS", "QUIT"]))
    cases.append(("14_edge_single_and_ties", "boundary",
                  "Single-cell boxes and equal-cost tie-break ordering.",
                  ["INIT 3 2 2", "RANK 4", "QUERY 0 0 0 0", "QUERY 1 1 1 1",
                   "PATH 0 0", "PATH 1 1", "PLACE 1 1 1", "MOVE 1 1",
                   "QUERY 1 1 1 1", "STATS", "QUIT"]))

    cases.append(("15_cf_early_exits", "control_flow",
                  "Guard clauses reject state commands before any init.",
                  ["STATS", "PLACE 0 0 1", "MOVE 1 0", "UNDO", "QUERY 0 0 0 0",
                   "PATH 0 0", "RANK 1", "NOPE", "INIT 1 3 3", "STATS",
                   "PATH 2 2", "MOVE 0 1", "MOVE -1 0", "MOVE 1 1",
                   "MOVE 0 0", "STATS", "QUIT"]))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "Blank lines skipped, QUIT breaks the loop, rest ignored.",
                  ["", "INIT 2 4 6", "", "PLACE 0 1 22", "",
                   "MOVE 0 1", "   ", "STATS", "\t", "QUIT",
                   "MOVE 0 1", "STATS", "INIT 3 2 2"]))

    cases.append(("17_err_syntax_args", "error_handling",
                  "Wrong arity and non-integer tokens across every verb.",
                  ["INIT", "INIT 1", "INIT 1 2", "INIT 1 2 3 4",
                   "INIT a 2 2", "INIT 1 2.5 2", "INIT 1 2 b",
                   "MOVE", "MOVE 1", "MOVE 1 0 0", "MOVE one two",
                   "PLACE 0 0", "PLACE 0 0 1 2", "PLACE x y z",
                   "QUERY 1 2 3", "QUERY 1 2 3 four", "PATH", "PATH 0",
                   "RANK", "RANK 2 2", "RANK two", "UNDO 1", "STATS 1",
                   "INIT 1 2 2", "STATS", "QUIT"]))
    cases.append(("18_err_domain_recovery", "error_handling",
                  "Domain violations followed by immediate valid recovery.",
                  ["INIT 7 2 2", "INIT 1 3 3", "PLACE 0 0 100",
                   "PLACE 1 1 5", "PLACE 1 1 7", "MOVE 1 1", "MOVE 5 0",
                   "RANK 0", "PATH 3 3", "QUERY 2 2 0 0", "STATS",
                   "INIT 3 6 7", "PLACE 3 2 8", "MOVE 1 0", "MOVE 0 1",
                   "UNDO", "UNDO", "UNDO", "STATS", "QUIT"]))

    cases.append(("19_stress_scale", "stress",
                  "600-command transcript over a mid-size board.",
                  stress_commands(rng, 9, 9, 600) + ["QUIT"]))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "500-command churn of placement, motion, undo, and scans.",
                  churn_commands(rng, 7, 8, 500) + ["QUIT"]))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case_id, tag, desc, lines in cases:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        payload = "\n".join(lines)
        if payload:
            payload += "\n"
        path = os.path.join(CASES_DIR, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(payload)
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
