#!/usr/bin/env python3
"""Deterministically generate the Model-B board-solver test corpus."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
SEED = 7777
MANIFEST = []


def emit(case_id, tag, description, commands, timeout=2000):
    """Write one input case and append its manifest descriptor."""
    os.makedirs(CASES, exist_ok=True)
    text = "\n".join(commands).rstrip("\n") + "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def basic_cases():
    """Emit smoke, functional and boundary cases."""
    emit("01_smoke_basic", "smoke", "Initialize, add one unit, move and inspect.",
         ["INIT rows=3 cols=3 budget=20 limit=8 goal_r=2 goal_c=2",
          "ADD id=scout team=red r=0 c=0 power=40 cost=3",
          "MOVE id=scout dr=1 dc=1", "REPORT id=scout", "EXIT"])
    emit("02_smoke_workflow", "smoke", "Two-team claim, ranking and undo workflow.",
         ["INIT rows=5 cols=5 budget=50 limit=10 goal_r=4 goal_c=4",
          "ADD id=R1 team=RED r=2 c=2 power=70 cost=4",
          "ADD id=B1 team=BLUE r=0 c=1 power=80 cost=6",
          "MOVE id=R1 dr=2 dc=2", "MOVE id=B1 dr=1 dc=0",
          "MOVE id=R1 dr=0 dc=1", "RANK k=2", "REPORT", "UNDO n=1",
          "REPORT", "EXIT"])
    emit("03_func_init_add", "functional", "Defaults, case normalization and ADD validation.",
         ["INIT", "ADD id=alpha team=blue r=4 c=4 power=0 cost=0",
          "ADD id=BETA team=RED r=1 c=2 power=10000 cost=1000",
          "ADD id=GAMMA team=red r=4 c=0 power=25 cost=9",
          "FILTER", "REPORT id=ALPHA", "EXIT"])
    emit("04_func_move_claim", "functional", "First-entry goal claim and move accounting.",
         ["INIT rows=4 cols=4 budget=30 limit=20 goal_r=1 goal_c=1",
          "ADD id=A team=RED r=0 c=0 power=10 cost=2",
          "ADD id=B team=BLUE r=3 c=3 power=90 cost=5",
          "MOVE id=A dr=1 dc=1", "MOVE id=B dr=-2 dc=-2",
          "REPORT id=A", "REPORT id=B", "FILTER claimed=1", "EXIT"])
    emit("05_func_filter", "functional", "Predicate combinations and ascending matches.",
         ["INIT rows=5 cols=6 budget=60 limit=30 goal_r=2 goal_c=2",
          "ADD id=Z9 team=RED r=0 c=0 power=10 cost=1",
          "ADD id=A1 team=RED r=1 c=0 power=50 cost=1",
          "ADD id=M5 team=BLUE r=2 c=0 power=50 cost=1",
          "ADD id=Q2 team=BLUE r=3 c=0 power=99 cost=1",
          "FILTER team=RED min_power=10 max_power=50",
          "FILTER min_power=50 claimed=0", "FILTER team=BLUE max_power=49",
          "FILTER claimed=1", "EXIT"])
    emit("06_func_rank_ties", "functional", "Leaderboard ordering and explicit tie breaks.",
         ["INIT rows=6 cols=6 budget=100 limit=40 goal_r=0 goal_c=0",
          "ADD id=C3 team=BLUE r=5 c=5 power=80 cost=1",
          "ADD id=A1 team=RED r=0 c=0 power=80 cost=1",
          "ADD id=B2 team=RED r=0 c=3 power=80 cost=1",
          "ADD id=D4 team=BLUE r=5 c=0 power=80 cost=1",
          "RANK k=4", "FILTER team=RED", "EXIT"])
    emit("07_func_report_metrics", "functional", "Aggregate median, average and power extrema.",
         ["INIT rows=7 cols=7 budget=1000 limit=50 goal_r=3 goal_c=3",
          "ADD id=P1 team=RED r=0 c=0 power=7 cost=0",
          "ADD id=P2 team=RED r=0 c=1 power=11 cost=0",
          "ADD id=P3 team=BLUE r=0 c=2 power=13 cost=0",
          "ADD id=P4 team=BLUE r=0 c=3 power=100 cost=0",
          "REPORT", "REPORT id=P3", "REPORT id=P4", "EXIT"])
    emit("08_func_undo_chain", "functional", "Multi-step rollback restores claims and energy.",
         ["INIT rows=4 cols=4 budget=40 limit=20 goal_r=3 goal_c=3",
          "ADD id=U1 team=RED r=0 c=0 power=60 cost=3",
          "MOVE id=U1 dr=1 dc=1", "MOVE id=U1 dr=1 dc=1",
          "MOVE id=U1 dr=1 dc=1", "REPORT id=U1", "UNDO n=2",
          "REPORT id=U1", "UNDO n=1", "REPORT id=U1", "EXIT"])
    emit("09_func_cross_command", "functional", "Interleaved mutation and query state.",
         ["INIT rows=8 cols=8 budget=200 limit=100 goal_r=7 goal_c=0",
          "ADD id=X1 team=BLUE r=0 c=0 power=30 cost=2",
          "ADD id=X2 team=RED r=0 c=7 power=70 cost=3",
          "MOVE id=X2 dr=1 dc=-3", "FILTER team=RED",
          "MOVE id=X1 dr=3 dc=0", "RANK k=2", "REPORT",
          "UNDO n=1", "MOVE id=X1 dr=1 dc=0", "REPORT id=X1", "EXIT"])
    emit("10_func_bounds_occ", "functional", "Board bounds, tile occupancy and energy guards.",
         ["INIT rows=3 cols=4 budget=5 limit=9 goal_r=0 goal_c=3",
          "ADD id=A team=RED r=0 c=0 power=12 cost=2",
          "ADD id=B team=BLUE r=0 c=2 power=12 cost=2",
          "MOVE id=A dr=0 dc=3", "MOVE id=B dr=0 dc=1",
          "MOVE id=B dr=0 dc=-1", "ADD id=C team=RED r=0 c=0 power=1 cost=1",
          "REPORT", "EXIT"])
    emit("11_edge_empty", "boundary", "Queries and undo against an empty initialized world.",
         ["INIT rows=1 cols=1 budget=0 limit=0 goal_r=0 goal_c=0",
          "FILTER", "RANK k=20", "REPORT", "UNDO", "UNDO n=64", "EXIT"])
    emit("12_edge_thresholds", "boundary", "Exact limit, energy and power thresholds.",
         ["INIT rows=4 cols=4 budget=0 limit=4 goal_r=1 goal_c=1",
          "ADD id=Z team=RED r=0 c=0 power=0 cost=0",
          "MOVE id=Z dr=1 dc=1", "MOVE id=Z dr=1 dc=0",
          "MOVE id=Z dr=1 dc=0", "MOVE id=Z dr=1 dc=0",
          "INIT rows=2 cols=2 budget=1 limit=7 goal_r=1 goal_c=1",
          "ADD id=E team=BLUE r=0 c=0 power=10000 cost=1",
          "MOVE id=E dr=0 dc=0", "MOVE id=E dr=3 dc=0", "EXIT"])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero costs, extreme powers and negative deltas.",
         ["INIT rows=2 cols=2 budget=0 limit=3 goal_r=1 goal_c=1",
          "ADD id=N1 team=RED r=1 c=1 power=0 cost=0",
          "ADD id=N2 team=BLUE r=0 c=0 power=10000 cost=1000",
          "MOVE id=N1 dr=-1 dc=-1", "MOVE id=N1 dr=-3 dc=0",
          "MOVE id=N2 dr=0 dc=0", "MOVE id=N2 dr=-1 dc=-1",
          "MOVE id=N2 dr=1 dc=1", "REPORT", "EXIT"])
    emit("14_edge_single_and_ties", "boundary", "Single unit, K overflow and equal-score ties.",
         ["INIT rows=1 cols=5 budget=8 limit=2 goal_r=0 goal_c=4",
          "ADD id=ONLY team=RED r=0 c=0 power=55 cost=4",
          "RANK k=20", "FILTER min_power=55 max_power=55",
          "MOVE id=ONLY dr=0 dc=3", "RANK k=1",
          "MOVE id=ONLY dr=0 dc=1", "REPORT id=ONLY", "EXIT"])
    emit("15_edge_energy_limit", "boundary", "Energy exhaustion precedes turn-limit termination.",
         ["INIT rows=3 cols=3 budget=6 limit=2 goal_r=2 goal_c=2",
          "ADD id=A team=RED r=0 c=0 power=20 cost=3",
          "ADD id=B team=BLUE r=2 c=0 power=20 cost=3",
          "MOVE id=A dr=1 dc=0", "MOVE id=B dr=1 dc=0",
          "MOVE id=A dr=1 dc=0", "MOVE id=B dr=-1 dc=0",
          "UNDO n=2", "REPORT", "EXIT"])


def control_cases():
    """Emit control-flow focused command sequences."""
    emit("16_cf_early_exits", "control_flow", "EXIT suppresses all trailing commands.",
         ["INIT rows=2 cols=2 budget=9 limit=3 goal_r=0 goal_c=0",
          "ADD id=A team=RED r=1 c=1 power=3 cost=0",
          "EXIT", "ADD id=B team=BLUE r=0 c=0 power=9 cost=0",
          "MOVE id=A dr=-1 dc=-1", "REPORT", "INIT"], 2000)
    emit("17_cf_loop_continue_break", "control_flow", "Blank lines and invalid lines do not stop the loop.",
         ["", "INIT rows=3 cols=3 budget=10 limit=5 goal_r=2 goal_c=2",
          "   ", "BOGUS key=1", "ADD id=A team=RED r=0 c=0 power=5 cost=1",
          "ADD id=A team=RED r=1 c=1 power=5 cost=1", "",
          "MOVE id=MISSING dr=1 dc=1", "MOVE id=A dr=1 dc=1",
          "FILTER claimed=0", "UNDO n=1", "QUIT", "REPORT"], 2000)
    emit("18_cf_guard_alternation", "control_flow", "Guards alternate between rejection and recovery.",
         ["REPORT", "ADD id=A team=RED r=0 c=0 power=1 cost=0",
          "INIT rows=2 cols=2 budget=2 limit=2 goal_r=1 goal_c=1",
          "ADD id=A team=RED r=0 c=0 power=1 cost=1",
          "MOVE id=A dr=0 dc=0", "MOVE id=A dr=1 dc=1",
          "UNDO", "FILTER claimed=1", "RANK", "EXIT"], 2000)


def error_cases():
    """Emit malformed syntax and recoverable domain failures."""
    emit("19_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys and bad types.",
         ["INIT rows=3 cols=3 budget=10 limit=4 goal_r=0 goal_c=0",
          "ADD id=A team=RED r=0 c=0 power=1 cost=0 extra=7",
          "ADD id=A team=RED r=0 c=0 power=1",
          "ADD id=A team=RED r=x c=0 power=1 cost=0",
          "WARP id=A", "FILTER min_power=5 max_power=2",
          "MOVE id=A dr=1 dc=1 dc=2", "ADD id==B team=RED r=0 c=1 power=1 cost=0",
          "INIT rows=21 cols=3 budget=10 limit=4 goal_r=0 goal_c=0",
          "INIT rows=3 cols=3 budget=10 limit=4 goal_r=3 goal_c=0",
          "INIT rows=3 cols=3 budget=10 limit=4 goal_r=0 goal_c=0",
          "ADD id=GOOD team=RED r=0 c=0 power=1 cost=0", "REPORT", "EXIT"])
    emit("20_err_domain_recovery", "error_handling", "Duplicate, bounds, occupancy, energy and undo failures.",
         ["INIT rows=2 cols=2 budget=1 limit=1 goal_r=1 goal_c=1",
          "ADD id=A team=RED r=0 c=0 power=9 cost=1",
          "ADD id=A team=BLUE r=1 c=1 power=9 cost=1",
          "ADD id=B team=BLUE r=0 c=0 power=9 cost=1",
          "MOVE id=Z dr=1 dc=1", "MOVE id=A dr=1 dc=1",
          "MOVE id=A dr=0 dc=1", "MOVE id=A dr=-1 dc=0",
          "UNDO n=9", "UNDO n=2", "REPORT id=B",
          "MOVE id=A dr=1 dc=1", "REPORT", "EXIT"])


def choose(values, rng):
    """Small deterministic choice helper."""
    return values[rng.randrange(len(values))]


def stress_cases():
    """Build large deterministic scale and churn transcripts."""
    rng = random.Random(SEED)
    lines = ["INIT rows=10 cols=10 budget=1000000 limit=9999 goal_r=9 goal_c=9"]
    for i in range(30):
        team = "RED" if i % 2 == 0 else "BLUE"
        lines.append("ADD id=U%02d team=%s r=%d c=%d power=%d cost=%d" % (
            i, team, i // 10, i % 10, rng.randrange(0, 10001), rng.randrange(0, 21)))
    uid_pool = ["U%02d" % i for i in range(30)]
    for _ in range(568):
        kind = rng.randrange(0, 10)
        if kind < 5:
            uid = choose(uid_pool, rng)
            lines.append("MOVE id=%s dr=%d dc=%d" % (
                uid, rng.randrange(-2, 3), rng.randrange(-2, 3)))
        elif kind == 5:
            lines.append("FILTER team=%s min_power=%d" % (
                choose(["RED", "BLUE"], rng), rng.randrange(0, 5001)))
        elif kind == 6:
            lines.append("RANK k=%d" % rng.randrange(1, 11))
        elif kind == 7:
            lines.append("REPORT id=%s" % choose(uid_pool, rng))
        elif kind == 8:
            lines.append("UNDO n=%d" % rng.randrange(1, 4))
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800
    emit("21_stress_scale", "stress", "Six-hundred-command deterministic mixed workload.",
         lines, 4000)

    rng = random.Random(SEED + 1)
    lines = ["INIT rows=8 cols=8 budget=500000 limit=9999 goal_r=7 goal_c=7"]
    next_id = 0
    for round_no in range(180):
        if round_no % 5 == 0:
            lines.append("ADD id=T%02d team=%s r=%d c=%d power=%d cost=%d" % (
                next_id, "RED" if next_id % 2 else "BLUE",
                (next_id // 8) % 8, next_id % 8,
                rng.randrange(0, 10001), rng.randrange(0, 11)))
            next_id += 1
        lines.append("MOVE id=T%02d dr=%d dc=%d" % (
            rng.randrange(max(1, next_id)), rng.randrange(-1, 2),
            rng.randrange(-1, 2)))
        lines.append("REPORT id=T%02d" % rng.randrange(max(1, next_id)))
        if round_no % 3 == 0:
            lines.append("UNDO n=%d" % rng.randrange(1, 4))
        if round_no % 4 == 0:
            lines.append("FILTER team=%s claimed=%d" % (
                choose(["RED", "BLUE"], rng), rng.randrange(0, 2)))
        if round_no % 7 == 0:
            lines.append("RANK k=%d" % rng.randrange(1, 8))
        if round_no % 11 == 0:
            lines.append("MOVE id=NOPE dr=1 dc=1")
    lines.append("REPORT")
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800, len(lines)
    emit("22_stress_adversarial_churn", "stress", "Interleaved create, mutate, rollback and query churn.",
         lines, 4000)


def main():
    """Generate all inputs, then write the manifest atomically."""
    basic_cases()
    control_cases()
    error_cases()
    stress_cases()
    payload = {
        "schema_version": "2.0",
        "task_id": "p100_board_game_solver",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(payload, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(MANIFEST))


if __name__ == "__main__":
    main()
