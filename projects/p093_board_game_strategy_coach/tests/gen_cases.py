"""Deterministic generator for the 23 semantic-preservation cases."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
ACTIONS = ["BUILD", "TRADE", "RECRUIT", "EXPAND"]


def pad(lines):
    """Join logical lines into one stdin payload with a trailing newline."""
    return "\n".join(lines) + "\n"


def emit(case_id, tag, description, payload):
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(payload)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def functional_cases():
    out = []
    out.append(emit("03_func_init_set_state", "functional",
                    "INIT plus SET on every resource field then STATE ranking",
                    pad(["INIT 3", "SET P1 coins 40", "SET P2 wood 9",
                         "SET P3 vp 4", "SET P1 stone 7", "STATE",
                         "QUERY vp >= 4", "STATS"])))
    out.append(emit("04_func_move_costs", "functional",
                    "Every MOVE action applied with its exact unit cost table",
                    pad(["INIT 2", "MOVE P1 BUILD 2", "MOVE P1 TRADE 3",
                         "MOVE P2 RECRUIT 2", "MOVE P2 EXPAND 1",
                         "MOVE P1 EXPAND 2", "STATE", "STATS"])))
    out.append(emit("05_func_insufficient_guards", "functional",
                    "All-or-nothing affordability rejection leaves state intact",
                    pad(["INIT 2", "MOVE P1 BUILD 9", "MOVE P1 EXPAND 3",
                         "MOVE P1 TRADE 6", "MOVE P2 RECRUIT 4",
                         "SET P2 coins 20", "MOVE P2 EXPAND 4",
                         "EVAL P1", "STATE"])))
    out.append(emit("06_func_undo_rollback", "functional",
                    "Undo replays SET and MOVE snapshots in reverse order",
                    pad(["INIT 3", "MOVE P1 BUILD 1", "SET P2 coins 99",
                         "MOVE P3 TRADE 2", "UNDO 1", "STATE",
                         "UNDO 2", "STATE", "EVAL P2"])))
    out.append(emit("07_func_eval_advice", "functional",
                    "Greedy EVAL picks the highest delta plan per player",
                    pad(["INIT 4", "SET P2 coins 30", "SET P3 wood 5",
                         "SET P3 stone 5", "EVAL P1", "EVAL P2", "EVAL P3",
                         "EVAL P4"])))
    out.append(emit("08_func_ranking_ties", "functional",
                    "Ranking tie-break: score desc, vp desc, pid asc",
                    pad(["INIT 4", "SET P3 vp 3", "SET P1 coins 0",
                         "SET P1 vp 1", "SET P2 coins 61", "SET P2 wood 0",
                         "SET P2 stone 0", "STATE", "STATE"])))
    out.append(emit("09_func_query_filters", "functional",
                    "Every comparison operator and the score pseudo-field",
                    pad(["INIT 5", "SET P1 coins 0", "SET P2 vp 7",
                         "MOVE P3 BUILD 2", "QUERY coins >= 10",
                         "QUERY vp == 0", "QUERY score < 40",
                         "QUERY stone != 2", "QUERY vp > 6"])))
    out.append(emit("10_func_stats_aggregates", "functional",
                    "Totals, floor mean, floor median and lifetime counters",
                    pad(["INIT 4", "MOVE P1 BUILD 1", "MOVE P1 TRADE 1",
                         "MOVE P2 RECRUIT 3", "MOVE P3 EXPAND 1",
                         "SET P4 vp 7", "STATS", "UNDO 2", "STATS"])))
    out.append(emit("21_func_cross_state_undo", "functional",
                    "Undo then continue mutating keeps counters consistent",
                    pad(["INIT 2", "MOVE P1 BUILD 1", "MOVE P1 BUILD 1",
                         "UNDO 1", "MOVE P1 BUILD 1", "SET P2 coins 5",
                         "MOVE P2 TRADE 2", "UNDO 3", "UNDO 1",
                         "STATE", "STATS"])))
    return out


def boundary_cases():
    out = []
    out.append(emit("11_edge_empty", "boundary",
                    "Whitespace-only stdin produces no output at all",
                    "\n   \n\t\n  \n\n"))
    out.append(emit("12_edge_thresholds", "boundary",
                    "Exact == / <= / >= thresholds at 0 and 1000",
                    pad(["INIT 8", "SET P8 coins 1000", "SET P8 vp 1000",
                         "SET P1 coins 0", "SET P1 wood 0", "SET P1 stone 0",
                         "SET P1 vp 0", "QUERY coins >= 1000",
                         "QUERY coins <= 0", "QUERY vp == 0",
                         "QUERY score >= 102022", "STATE", "STATS"])))
    out.append(emit("13_edge_zero_neg_extremes", "boundary",
                    "Zeroed resources, negative literals and range rejects",
                    pad(["INIT 1", "SET P1 coins 0", "SET P1 wood 0",
                         "SET P1 stone 0", "SET P1 vp 0", "SET P1 coins -5",
                         "SET P1 vp 1001", "MOVE P1 BUILD 0",
                         "MOVE P1 BUILD 21", "EVAL P1", "STATE"])))
    out.append(emit("14_edge_single_and_ties", "boundary",
                    "Equal scores separated by the vp tie-break key",
                    pad(["INIT 2", "SET P1 vp 1", "SET P1 coins 0",
                         "SET P2 coins 61", "SET P2 wood 0", "SET P2 stone 0",
                         "QUERY score == 122", "STATE", "EVAL P1",
                         "EVAL P2", "STATE"])))
    out.append(emit("22_boundary_query_ops", "boundary",
                    "Missing-field players and every operator edge",
                    pad(["INIT 6", "SET P6 vp 2", "QUERY score >= 42",
                         "QUERY score <= 42", "QUERY vp == 2",
                         "QUERY wood != 2", "QUERY coins > 9",
                         "QUERY stone < 2"])))
    return out


def control_flow_cases():
    out = []
    out.append(emit("15_cf_early_exits", "control_flow",
                    "Blank lines, mixed-case verbs and QUIT short-circuit",
                    pad(["", "   ", "init 2", "MOVE p1 build 1", "",
                         "QUIT", "MOVE P1 TRADE 5", "STATS"])))
    out.append(emit("16_cf_loop_continue_break", "control_flow",
                    "Undo drains a short stack in one call then errors",
                    pad(["INIT 2", "MOVE P1 BUILD 1", "MOVE P1 TRADE 1",
                         "MOVE P2 RECRUIT 1", "UNDO 100", "UNDO 1",
                         "STATS", "SET P2 vp 3", "UNDO 50",
                         "UNDO 5", "STATE"])))
    return out


def error_cases():
    out = []
    out.append(emit("17_err_syntax_args", "error_handling",
                    "Bad arity, float literals, bad pids and unknown verbs",
                    pad(["MOV P1 BUILD 1", "INIT", "INIT 2 3", "INIT abc",
                         "SET P1 coins 1.5", "SET P1 coins 1e3",
                         "SET P1 coins 1_000", "SET P9 coins 3",
                         "SET p1 vp 3", "SET P1 morale 3",
                         "HELP", "INIT 2", "INIT 4"])))
    out.append(emit("18_err_domain_recovery", "error_handling",
                    "Domain errors followed by successful recovery commands",
                    pad(["INIT 2", "MOVE P1 DANCE 2", "MOVE P1 BUILD 9",
                         "UNDO 0", "UNDO 101", "QUERY coins ~ 4",
                         "QUERY coins >= abc", "EVAL P7",
                         "MOVE P1 BUILD 2", "EVAL P1", "STATE",
                         "UNDO 200", "MOVE P2 EXPAND 1"])))
    return out


def stress_cases():
    rng = random.Random(2026)
    scale = ["INIT 4"]
    for step in range(560):
        pid = "P" + str(rng.randint(1, 4))
        roll = rng.randint(0, 99)
        if roll < 62:
            action = ACTIONS[rng.randint(0, 3)]
            amount = rng.randint(1, 9)
            scale.append("MOVE %s %s %d" % (pid, action, amount))
        elif roll < 78:
            field = ["coins", "wood", "stone", "vp"][rng.randint(0, 3)]
            scale.append("SET %s %s %d" % (pid, field, rng.randint(0, 120)))
        elif roll < 90:
            scale.append("UNDO %d" % rng.randint(1, 4))
        else:
            scale.append("EVAL " + pid)
    scale.append("STATS")
    scale.append("STATE")

    churn = ["INIT 3"]
    for step in range(240):
        pid = "P" + str(rng.randint(1, 3))
        roll = rng.randint(0, 99)
        if roll < 30:
            action = ACTIONS[rng.randint(0, 3)]
            churn.append("MOVE %s %s %d" % (pid, action, rng.randint(1, 6)))
        elif roll < 48:
            churn.append("SET %s vp %d" % (pid, rng.randint(0, 40)))
        elif roll < 68:
            churn.append("UNDO %d" % rng.randint(1, 3))
        elif roll < 84:
            field = ["coins", "wood", "stone", "vp", "score"][rng.randint(0, 4)]
            op = ["<", "<=", ">", ">=", "==", "!="][rng.randint(0, 5)]
            churn.append("QUERY %s %s %d" % (field, op, rng.randint(0, 300)))
        else:
            churn.append("EVAL " + pid)
    churn.append("STATS")

    return [
        emit("19_stress_scale", "stress",
             "560 deterministic interleaved mutations, undos and evals",
             pad(scale)),
        emit("20_stress_adversarial_churn", "stress",
             "240 churn steps mixing moves, sets, undo, query and eval",
             pad(churn)),
    ]


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = [
        emit("01_smoke_basic", "smoke",
             "Initialize two players, act once and inspect the table",
             pad(["INIT 2", "MOVE P1 BUILD 1", "STATE", "STATS"])),
        emit("02_smoke_workflow", "smoke",
             "Mini workflow: init, move, eval, undo and re-rank",
             pad(["INIT 3", "MOVE P2 TRADE 1", "MOVE P3 RECRUIT 2",
                  "EVAL P2", "UNDO 1", "STATE", "STATS", "QUIT"]))
    ]
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_flow_cases())
    cases.extend(error_cases())
    cases.extend(stress_cases())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p093_board_game_strategy_coach",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
