"""Deterministic generator for the Drift Rivals semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CASES = []


def add(cid, tag, desc, lines):
    CASES.append({"id": cid, "tag": tag, "description": desc,
                  "lines": list(lines)})


def blank():
    return "   "


def init_case(base, segs):
    return ["INIT %d %d" % (base, segs)]


def car(cid, name, grip, power):
    return "ADD_CAR %d %s %d %d" % (cid, name, grip, power)


add("01_smoke_basic", "smoke", "init, one car, one run, stats",
    init_case(3, 4) + [car(1, "viper", 60, 55), "RUN 1 180 50 45",
                       "STATS", "QUIT"])

add("02_smoke_workflow", "smoke", "two cars, runs, upgrade, rank, state",
    init_case(11, 5) + [car(2, "neon", 80, 40), car(1, "blaze", 55, 90),
                        "RUN 1 160 40 60", "RUN 2 140 70 30",
                        "UPGRADE 1 4 4", "RANK 5", "STATE", "QUIT"])

add("03_func_init_add_state", "functional", "re-init clears world, state lines",
    init_case(5, 3) + [car(7, "torque", 44, 88), "STATE",
                       "INIT 9 2", car(3, "grit", 90, 30),
                       car(8, "nova", 33, 77), "STATE", "STATS"])

add("04_func_run_scoring", "functional", "run variants drive score branches",
    init_case(17, 6) + [car(1, "apex", 72, 64),
                        "RUN 1 240 80 70", "QUERY 1",
                        "RUN 1 90 10 5", "QUERY 1",
                        "RUN 1 300 100 100", "STATE"])

add("05_func_upgrade_clamp", "functional", "repeated upgrades clamp to 1..100",
    init_case(21, 3) + [car(1, "edge", 96, 4),
                        "UPGRADE 1 10 10", "UPGRADE 1 10 10",
                        "UPGRADE 1 -10 10", "UPGRADE 1 -10 -10",
                        "UPGRADE 1 -10 -10", "QUERY 1"])

add("06_func_undo_rollback", "functional", "single and multi-step undo replay",
    init_case(6, 4) + [car(1, "alpha", 60, 60), car(2, "beta", 70, 50),
                       "RUN 1 150 40 40", "UPGRADE 2 3 3",
                       "RUN 2 210 60 55", "UNDO 1", "QUERY 2",
                       "UNDO 2", "STATE", "UNDO 1", "STATE"])

add("07_func_rank_ties", "functional", "identical cars tie on damage then id",
    init_case(13, 5) + [car(4, "twin_b", 60, 60), car(2, "twin_a", 60, 60),
                        car(9, "fast", 95, 95), "RUN 2 200 60 40",
                        "RUN 4 200 60 40", "RUN 9 200 60 40",
                        "RANK 10", "QUERY rank 2"])

add("08_func_stats_aggregate", "functional", "mean and median over odd count",
    init_case(29, 4) + [car(1, "one", 50, 50), car(3, "three", 70, 70),
                        car(5, "five", 90, 90),
                        "RUN 1 120 20 20", "RUN 3 200 50 50",
                        "RUN 5 260 80 60", "STATS"])

add("09_func_query_listing", "functional", "query lookups and rank limits",
    init_case(31, 3) + [car(10, "ten", 65, 45), car(11, "eleven", 75, 85),
                        "RUN 10 170 45 35", "RUN 11 230 65 65",
                        "QUERY 10", "QUERY 11", "QUERY rank 1",
                        "QUERY rank 5", "RANK 1"])

add("10_func_multi_car_cross", "functional", "cross-command shared state",
    init_case(37, 7) + [car(1, "a1", 60, 60), car(2, "a2", 61, 59),
                        "RUN 1 200 50 50", "RUN 2 200 50 50",
                        "UPGRADE 1 2 1", "RUN 1 200 50 50",
                        "RUN 2 200 50 50", "STATS", "RANK 3"])

add("11_edge_empty", "boundary", "blank and whitespace only stdin",
    [blank(), "", "\t", blank(), ""])

add("12_edge_thresholds", "boundary", "exact 40/20/100/1 boundaries",
    init_case(41, 6) + [car(1, "thr", 1, 1),
                        "RUN 1 1 0 0", "RUN 1 1 0 39",
                        "RUN 1 1 0 40", "RUN 1 300 100 100",
                        "RUN 1 300 20 40", "QUERY 1"])

add("13_edge_zero_neg_extremes", "boundary", "zero args, max damage, negative deltas",
    init_case(43, 5) + [car(1, "zero", 1, 100),
                        "RUN 1 1 0 100", "UPGRADE 1 -10 -10",
                        "RUN 1 1 100 100", "QUERY 1",
                        "UPGRADE 1 -10 -10", "QUERY 1"])

add("14_edge_single_and_ties", "boundary", "single car world and limit one",
    init_case(47, 1) + [car(1, "solo", 50, 50), "RUN 1 100 50 50",
                        "RANK 1", "QUERY rank 1", "STATS", "STATE"])

add("15_cf_early_exits", "control_flow", "guard clauses and early quit",
    ["RUN 1 100 50 50", "STATS", blank(), "BOGUS 1 2",
     "INIT 53 3", "ADD_CAR 0 bad 50 50", "ADD_CAR 1 good 50 50",
     "RUN 1 100 50 50", "QUIT", "RUN 1 100 50 50", "STATS"])

add("16_cf_loop_continue_break", "control_flow", "long linked loop and combo cap",
    init_case(59, 64) + [car(1, "loop", 88, 76),
                         "RUN 1 260 45 60", "RUN 1 260 45 60",
                         "QUERY 1", "STATS"])

add("17_err_syntax_args", "error_handling", "syntax and type failures",
    ["NOPE", "INIT", "INIT 5", "INIT a b", "INIT 5 5 extra",
     "INIT 5 5", "ADD_CAR", "ADD_CAR 1 only_name", "ADD_CAR x name 5 5",
     "ADD_CAR 2 bad!name 5 5", "ADD_CAR 3 okname 5", "RUN 1 100 50",
     "QUERY", "QUERY rank", "UNDO 1 2", "quit", "QUIT"])

add("18_err_domain_recovery", "error_handling", "range, dup, missing id recovery",
    init_case(61, 4) + [car(1, "recover", 50, 50),
                        "ADD_CAR 1 dup 60 60", "RUN 9 100 50 50",
                        "RUN 1 0 50 50", "RUN 1 100 101 50",
                        "RUN 1 100 50 101", "UPGRADE 1 11 0",
                        "UNDO 5", "QUERY 77",
                        "RUN 1 200 50 50", "QUERY 1", "STATS"])

LONG = ["INIT 73 10"]
NAMES = ["zip", "zap", "zoom", "zen", "zest", "zinc", "zone", "zulu",
         "zeta", "zorr", "zink", "zark"]
for i in range(12):
    LONG.append(car(i + 1, NAMES[i], 30 + 5 * (i % 9), 35 + 4 * (i % 11))
                )
depth = 0
for step in range(560):
    cid = RNG.randint(1, 12)
    mode = step % 9
    if mode == 0:
        LONG.append("UPGRADE %d %d %d" % (cid, RNG.randint(-6, 8),
                                        RNG.randint(-6, 8)))
        depth += 1
    elif mode == 1:
        LONG.append("UNDO 1")
        depth = max(0, depth - 1)
    elif mode == 2:
        LONG.append("QUERY rank %d" % RNG.randint(1, 6))
    elif mode == 3:
        LONG.append("QUERY %d" % cid)
    elif mode == 4:
        LONG.append("STATS")
    elif mode == 5:
        LONG.append("RANK %d" % RNG.randint(1, 12))
    else:
        LONG.append("RUN %d %d %d %d" % (cid, RNG.randint(40, 290),
                                       RNG.randint(0, 100),
                                       RNG.randint(0, 100)))
        depth += 1
    if step % 70 == 0:
        LONG.append(blank())
LONG.append("STATS")
LONG.append("RANK 6")
LONG.append("QUIT")
add("19_stress_scale", "stress", "560 interleaved deterministic commands", LONG)

CHURN = ["INIT 79 8"]
depth = 0
for step in range(300):
    cid = RNG.randint(1, 6)
    op = RNG.randint(0, 5)
    if op == 0 and step % 11 == 0:
        CHURN.append(car(cid, "c%d_%d" % (cid, step), RNG.randint(10, 99),
                         RNG.randint(10, 99)))
        depth += 1
    elif op == 1 and depth > 0:
        CHURN.append("UNDO %d" % RNG.randint(1, min(2, depth)))
        depth = max(0, depth - 1)
    elif op == 2:
        CHURN.append("RUN %d %d %d %d" % (cid, RNG.randint(50, 250),
                                       RNG.randint(0, 95),
                                       RNG.randint(0, 95)))
        depth += 1
    elif op == 3:
        CHURN.append("UPGRADE %d %d %d" % (cid, RNG.randint(-10, 10),
                                         RNG.randint(-10, 10)))
        depth += 1
    elif op == 4:
        CHURN.append("QUERY %d" % cid)
    else:
        CHURN.append("QUERY rank %d" % RNG.randint(1, 4))
    if step % 45 == 0:
        CHURN.append("STATE")
CHURN.append("STATS")
CHURN.append("QUIT")
add("20_stress_adversarial_churn", "stress", "interleaved add/run/upgrade/undo",
    CHURN)

add("21_func_drift_combo_ramp", "functional", "combo ramp and cap at 30000",
    init_case(83, 24) + [car(1, "ramp", 100, 100),
                         "RUN 1 300 60 100", "QUERY 1",
                         "RUN 1 300 100 100", "STATS"])

add("22_func_undo_depth", "functional", "stacked undo of depth three",
    init_case(89, 3) + [car(1, "stack", 40, 40), car(2, "stack2", 45, 45),
                        "RUN 1 100 20 20", "RUN 2 100 20 20",
                        "UPGRADE 1 5 5", "STATE", "UNDO 3", "STATE",
                        "STATS"])


def emit():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    manifest = {"schema_version": "2.0", "task_id": "p072_drift_rivals",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        name = case["id"]
        text = "\n".join(case["lines"])
        if text:
            text += "\n"
        path = os.path.join(CASE_DIR, name + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": name,
            "tag": case["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(CASES)


if __name__ == "__main__":
    print("generated", emit())
