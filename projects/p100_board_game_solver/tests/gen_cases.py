#!/usr/bin/env python3
"""Deterministic generator for the 20-case board solver regression suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
TASK_ID = "p100_board_game_solver"
rng = random.Random(2026)
ENTRIES = []


def emit(case_id, tag, lines, description):
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    emit("01_smoke_basic", "smoke", [
        "INIT 8",
        "SEED 3 5",
        "SEED 5 7",
        "ADD a 0 20",
        "QUERY a",
        "MOVE a 3",
        "QUERY a",
        "STATS",
        "RANK",
    ], "basic init/seed/move/query/stat run")

    emit("02_smoke_workflow", "smoke", [
        "INIT 10",
        "SEED 2 4",
        "SEED 4 9",
        "SEED 7 6",
        "SEED 9 8",
        "ADD red 0 30",
        "ADD blue 1 25",
        "MOVE red 2",
        "ACT red",
        "MOVE blue 3",
        "EVAL",
        "RANK",
        "STATS",
        "UNDO",
        "QUERY blue",
        "UNDO",
        "RANK",
        "QUIT",
    ], "full workflow with planning, ranking and rollback")


def functional_cases():
    emit("03_func_init_reset", "functional", [
        "INIT 4",
        "SEED 1 6",
        "ADD p 1 10",
        "MOVE p 1",
        "STATS",
        "INIT 6",
        "RANK",
        "EVAL",
        "UNDO",
        "CELLS",
    ], "INIT resets players, cells and history")

    emit("04_func_seed_board", "functional", [
        "INIT 5",
        "SEED 0 9",
        "SEED 4 3",
        "SEED 2 0",
        "CELLS",
        "SEED 5 4",
        "SEED 1 10",
        "SEED -1 2",
        "CELLS",
        "ADD s 2 12",
        "ACT s",
        "EVAL",
    ], "seed writes cells, out-of-range seeds fail")

    emit("05_func_move_clamp", "functional", [
        "INIT 5",
        "SEED 3 4",
        "SEED 4 9",
        "SEED 1 2",
        "ADD m 0 20",
        "MOVE m 3",
        "MOVE m 3",
        "MOVE m -3",
        "QUERY m",
        "STATS",
    ], "moves clamp at both board edges")

    emit("06_func_act_consume", "functional", [
        "INIT 6",
        "SEED 0 7",
        "SEED 2 5",
        "ADD x 0 6",
        "ACT x",
        "ACT x",
        "MOVE x 2",
        "ACT x",
        "QUERY x",
        "CELLS",
    ], "act harvests a cell only once")

    emit("07_func_undo_stack", "functional", [
        "INIT 6",
        "SEED 1 4",
        "ADD u 0 10",
        "MOVE u 1",
        "ACT u",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY u",
        "CELLS",
        "UNDO",
        "STATS",
    ], "undo replays move, act and add inverses")

    emit("08_func_eval_ties", "functional", [
        "INIT 8",
        "SEED 1 5",
        "SEED 2 5",
        "SEED 3 5",
        "SEED 4 5",
        "SEED 5 5",
        "ADD t 3 10",
        "ADD s 0 3",
        "ADD z 5 0",
        "EVAL",
        "MOVE t -1",
        "ACT t",
        "EVAL",
    ], "plan search resolves symmetric ties by signed step")

    emit("09_func_rank_tiebreak", "functional", [
        "INIT 5",
        "SEED 0 5",
        "SEED 1 5",
        "ADD b 0 10",
        "ADD a 0 10",
        "ADD c 1 10",
        "MOVE a 1",
        "MOVE c -1",
        "RANK",
        "ADD d 1 8",
        "MOVE d -1",
        "RANK",
        "STATS",
    ], "rank orders by score, resources then identifier")

    emit("10_func_stats_aggregate", "functional", [
        "INIT 7",
        "SEED 0 9",
        "SEED 2 8",
        "SEED 4 6",
        "SEED 6 4",
        "ADD m 0 9",
        "ADD n 2 9",
        "ADD o 4 9",
        "ADD p 6 9",
        "ACT m",
        "MOVE n 2",
        "ACT n",
        "ACT o",
        "STATS",
        "UNDO",
        "STATS",
    ], "median, mean and best-cell aggregation")


def boundary_cases():
    emit("11_edge_empty", "boundary", ["", "   ", "\t", "", "  \t  "],
         "whitespace and blank input produces no output")

    emit("12_edge_thresholds", "boundary", [
        "INIT 1",
        "SEED 0 9",
        "ADD t 0 2",
        "MOVE t 1",
        "ACT t",
        "SEED 0 4",
        "ADD r 0 1",
        "ACT r",
        "MOVE r 3",
        "MOVE r 4",
        "MOVE r -3",
        "UNDO",
        "STATS",
        "QUERY t",
    ], "exact cost boundaries and single-cell clamping")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "INIT 2",
        "SEED 1 6",
        "ADD z 0 3",
        "ACT z",
        "MOVE z -1",
        "QUERY z",
        "MOVE z 3",
        "ADD q 1 8",
        "MOVE q -3",
        "SEED 0 2",
        "ACT q",
        "STATS",
    ], "zero resources, negative steps and clamping")

    emit("14_edge_single_and_ties", "boundary", [
        "INIT 1",
        "SEED 0 3",
        "ADD k 0 4",
        "ADD j 0 4",
        "ADD i 0 4",
        "RANK",
        "EVAL",
        "ACT k",
        "EVAL",
        "QUERY k",
        "STATS",
    ], "single-cell board with identifier ties")


def control_flow_cases():
    emit("15_cf_early_exits", "control_flow", [
        "INIT 5",
        "SEED 0 3",
        "ADD a 0 5",
        "move a 1",
        "UNDO",
        "quit now",
        "STATS",
        "CELLS",
    ], "quit halts the stream even with trailing commands")

    lines = ["INIT 100"]
    for pos in range(0, 100, 7):
        lines.append("SEED %d %d" % (pos, (pos % 9) + 1))
    lines.append("ADD walker 0 40")
    for pos in range(0, 100, 11):
        lines.append("MOVE walker 3")
        lines.append("STATS")
    for step in range(18):
        if step % 3 == 0:
            lines.append("BOGUS %d" % step)
        elif step % 3 == 1:
            lines.append("MOVE walker %d" % (1 if step % 2 else -2))
        else:
            lines.append("ACT walker")
    lines.append("CELLS")
    lines.append("RANK")
    lines.append("EVAL")
    emit("16_cf_loop_break", "control_flow", lines,
         "long scans, alternating guards and recovery commands")


def error_cases():
    emit("17_err_syntax_args", "error_handling", [
        "STATS extra",
        "INIT",
        "INIT 5 3",
        "INIT five",
        "INIT +0",
        "INIT 101",
        "SEED 1",
        "SEED 1 2 3",
        "SEED abc 1",
        "ADD a 1",
        "ADD a 1 2 3",
        "ADD bad! 0 5",
        "ADD ok 0 abc",
        "MOVE a",
        "ACT",
        "UNDO 5",
        "QUERY",
        "CELLS 2",
        "EVAL 1",
        "RANK 2",
        "HELLO",
        "INIT 4",
        "SEED 2 3",
        "ADD ok 2 5",
        "QUERY ok",
    ], "syntax and argument arity failures followed by recovery")

    emit("18_err_domain_recovery", "error_handling", [
        "INIT 4",
        "SEED 0 5",
        "QUERY ghost",
        "ADD p 0 6",
        "ADD p 1 6",
        "MOVE ghost 1",
        "MOVE p 0",
        "MOVE p 9",
        "ACT p",
        "SEED 2 3",
        "MOVE p 3",
        "UNDO",
        "QUERY p",
        "ADD q 1 4",
        "ACT q",
        "UNDO",
        "UNDO",
        "RANK",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY p",
        "STATS",
    ], "duplicate/notfound/resource/empty errors with recovery")


def stress_cases():
    lines = ["INIT 60"]
    for pos in range(60):
        lines.append("SEED %d %d" % (pos, rng.randint(0, 9)))
    ids = []
    for index in range(5):
        pid = "p%d" % index
        ids.append(pid)
        lines.append("ADD %s %d %d" % (pid, rng.randint(0, 59), rng.randint(5, 60)))
    while len(lines) < 700:
        roll = rng.random()
        pid = rng.choice(ids)
        if roll < 0.34:
            lines.append("MOVE %s %d" % (pid, rng.choice([-3, -2, -1, 1, 2, 3])))
        elif roll < 0.48:
            lines.append("ACT " + pid)
        elif roll < 0.60:
            lines.append("UNDO")
        elif roll < 0.70:
            lines.append("EVAL")
        elif roll < 0.78:
            lines.append("RANK")
        elif roll < 0.89:
            lines.append("STATS")
        elif roll < 0.96:
            lines.append("QUERY " + rng.choice(ids))
        else:
            lines.append("SEED %d %d" % (rng.randint(0, 59), rng.randint(0, 9)))
    lines.append("QUIT")
    emit("19_stress_scale", "stress", lines, "700 deterministic mixed commands")

    churn = ["INIT 12"]
    churn.append("SEED 11 9")
    for index, name in enumerate(["a", "b", "c"]):
        churn.append("SEED %d %d" % (index * 3, rng.randint(1, 9)))
        churn.append("ADD %s %d %d" % (name, index * 3, rng.randint(0, 14)))
    for step in range(360):
        roll = step % 10
        name = ["a", "b", "c"][step % 3]
        if roll == 0:
            churn.append("MOVE %s %d" % (name, rng.choice([-2, -1, 1, 2, 3])))
        elif roll == 1:
            churn.append("ACT " + name)
        elif roll == 2:
            churn.append("UNDO")
        elif roll == 3:
            churn.append("UNDO")
        elif roll == 4:
            churn.append("QUERY " + name)
        elif roll == 5:
            churn.append("MOVE ghost 2")
        elif roll == 6:
            churn.append("SEED %d %d" % (rng.randint(0, 11), rng.randint(0, 9)))
        elif roll == 7:
            churn.append("RANK")
        elif roll == 8:
            churn.append("EVAL")
        else:
            churn.append("STATS")
    churn.append("CELLS")
    emit("20_stress_adversarial_churn", "stress", churn,
         "interleaved mutations, rollbacks and failing lookups")


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
