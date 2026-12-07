"""Deterministic semantic-preservation case generator for Ultimate Drag Race."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
TASK_ID = "p023_ultimate_drag_race"
CASES = []


def add(cid, tag, description, lines):
    CASES.append({"id": cid, "tag": tag, "description": description, "lines": lines})


def smoke_cases():
    add(
        "01_smoke_basic",
        "smoke",
        "init, two tuned cars, one short head-to-head race",
        [
            "INIT 100",
            "CAR bolt 10 40 2",
            "CAR dash 9 36 1",
            "STATE",
            "RACE bolt dash",
            "STATE",
            "STEP 2",
            "STATE",
            "STEP 2",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "full workflow: tune, race, nitro, rank, stats",
        [
            "INIT 120",
            "CAR fox 14 46 3",
            "CAR hare 11 38 2",
            "RACE fox hare",
            "STEP 1",
            "NITRO hare",
            "STATE",
            "STEP 2",
            "STATE",
            "STEP 5",
            "RANK 4",
            "STATS",
            "QUIT",
        ],
    )


def functional_cases():
    add(
        "03_func_init_reset",
        "functional",
        "re-init clears the registry and stats",
        [
            "STATS",
            "STATE",
            "INIT 100",
            "CAR bolt 10 40 2",
            "STATE",
            "INIT 50",
            "STATE",
            "STATS",
            "RANK 5",
        ],
    )
    add(
        "04_func_car_tuning",
        "functional",
        "car validation branches, duplicates and domain limits",
        [
            "INIT 200",
            "CAR nova 15 60 3",
            "CAR nova 10 40 1",
            "CAR zed 5 5 0",
            "CAR slow 60 50 2",
            "CAR fast 30 200 5",
            "CAR neg -1 40 1",
            "CAR zero 0 40 1",
            "CAR huge 301 400 1",
            "CAR named 20 60 9",
            "CAR ok_id-1 20 60 5",
            "CAR this_id_is_way_too_long 20 60 1",
            "STATS",
        ],
    )
    add(
        "05_func_race_setup",
        "functional",
        "race guards: active race, self race, unknown cars",
        [
            "INIT 120",
            "CAR a 12 45 1",
            "CAR b 14 50 2",
            "RACE a b",
            "RACE a b",
            "RACE a a",
            "RACE a ghost",
            "RACE ghost a",
            "STATE",
            "STEP 3",
            "STATE",
        ],
    )
    add(
        "06_func_step_physics",
        "functional",
        "incremental stepping reveals speed ramp and finish tick",
        [
            "INIT 100",
            "CAR s1 10 40 0",
            "CAR s2 8 35 3",
            "RACE s1 s2",
            "STEP 1",
            "STATE",
            "STEP 1",
            "STATE",
            "STEP 1",
            "STATE",
            "STEP 1",
            "STATE",
            "STEP 1",
            "STATS",
        ],
    )
    add(
        "07_func_nitro_boost",
        "functional",
        "nitro doubles acceleration and flips a close race",
        [
            "INIT 60",
            "CAR quick 8 30 0",
            "CAR boost 6 30 2",
            "RACE quick boost",
            "STEP 1",
            "NITRO boost",
            "STATE",
            "STEP 1",
            "STATE",
            "STEP 1",
            "STEP 1",
            "STATE",
            "STEP 1",
            "STATS",
        ],
    )
    add(
        "08_func_undo_rollback",
        "functional",
        "undo replays inverse transitions across four commands",
        [
            "INIT 100",
            "CAR u1 10 40 2",
            "CAR u2 9 36 1",
            "RACE u1 u2",
            "STEP 2",
            "STATE",
            "UNDO",
            "STATE",
            "NITRO u1",
            "UNDO",
            "STATE",
            "UNDO",
            "STATE",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
        ],
    )
    add(
        "09_func_rank_tiebreak",
        "functional",
        "equal best times ordered lexicographically by id",
        [
            "INIT 100",
            "CAR aa 10 40 0",
            "CAR bb 10 40 0",
            "CAR cc 10 40 0",
            "CAR dd 10 40 0",
            "RACE bb cc",
            "STEP 20",
            "RACE aa cc",
            "STEP 20",
            "RACE cc dd",
            "STEP 20",
            "RANK 10",
            "STATS",
        ],
    )
    add(
        "10_func_stats_aggregate",
        "functional",
        "aggregate totals, integer mean, spread and win leader",
        [
            "INIT 100",
            "CAR p 20 60 1",
            "CAR q 10 40 2",
            "CAR r 5 20 0",
            "RACE p q",
            "STEP 10",
            "STATE",
            "RACE q r",
            "NITRO q",
            "STEP 10",
            "RACE q r",
            "STEP 10",
            "RANK 5",
            "STATS",
        ],
    )
    add(
        "22_func_multi_race_best",
        "functional",
        "best time keeps the minimum across repeated races",
        [
            "INIT 300",
            "CAR long 12 50 3",
            "CAR short 30 100 3",
            "RACE long short",
            "STEP 3",
            "STATE",
            "RACE long short",
            "STEP 6",
            "RACE short long",
            "STEP 6",
            "RANK 4",
            "STATS",
        ],
    )


def boundary_cases():
    add(
        "11_edge_empty",
        "boundary",
        "empty and whitespace-only stdin yields no output",
        ["", "   ", "\t", "  \t  "],
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "exact minimum and maximum accepted values",
        [
            "INIT 10",
            "CAR min 1 1 0",
            "CAR max 300 2000 5",
            "CAR over 301 2000 0",
            "RACE min max",
            "STEP 1",
            "STATE",
            "STEP 5000",
            "STATE",
            "RANK 1",
            "RANK 64",
            "RANK 0",
            "INIT 100000",
            "RANK 5",
            "STATS",
        ],
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "zero and negative operands stay in error domain",
        [
            "INIT 50",
            "CAR a 10 40 5",
            "RACE a a",
            "CAR b 10 40 -1",
            "CAR c 10 40 6",
            "CAR d -10 40 1",
            "STEP -5",
            "STEP 0",
            "NITRO a",
            "RANK -1",
            "STATS",
        ],
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "single car, duplicate id and exact position tie",
        [
            "INIT 100",
            "CAR solo 10 40 1",
            "RACE solo solo",
            "STATE",
            "CAR solo 10 40 1",
            "CAR twin 10 40 1",
            "RACE solo twin",
            "STEP 1",
            "STEP 1",
            "STEP 1",
            "STEP 1",
            "STATE",
            "STATS",
            "NITRO twin",
        ],
    )
    lines = ["INIT 100"]
    for index in range(1, 63):
        accel = 6 + index % 20
        top = accel + 10 + index % 15
        lines.append("CAR c%02d %d %d %d" % (index, accel, top, index % 4))
    lines.extend(["RACE c01 c02", "STEP 1", "STATE"])
    for _step in range(65):
        lines.append("UNDO")
    lines.extend(["STATE", "STATS", "UNDO"])
    add(
        "21_edge_history_depth",
        "boundary",
        "undo stack caps at 64 snapshots and discards the oldest",
        lines,
    )


def control_flow_cases():
    add(
        "15_cf_early_exits",
        "control_flow",
        "QUIT stops the stream before any trailing command",
        [
            "QUIT",
            "INIT 100",
            "CAR ghost 10 40 1",
            "RACE ghost ghost",
            "STEP 5000",
        ],
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "zero-tick and post-finish steps break the tick loop early",
        [
            "INIT 200",
            "CAR x 7 28 2",
            "CAR y 9 33 1",
            "RACE x y",
            "STEP 3",
            "STEP 0",
            "STEP 2",
            "STATE",
            "NITRO y",
            "STEP 1",
            "STEP 1",
            "STATE",
            "STEP 40",
            "STATE",
            "STEP 1",
            "STATS",
        ],
    )


def error_cases():
    add(
        "17_err_syntax_args",
        "error_handling",
        "arity, unknown command and non-numeric argument recovery",
        [
            "BOGUS",
            "INIT",
            "INIT 100 200",
            "CAR",
            "CAR only",
            "RACE",
            "RACE a",
            "STEP",
            "NITRO",
            "UNDO extra",
            "STATE extra",
            "RANK",
            "RANK abc",
            "STATS extra",
            "INIT 80",
            "CAR ok 10 30 1",
            "STATS",
        ],
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "domain violations followed by a valid recovery race",
        [
            "INIT 100",
            "CAR a 10 40 1",
            "CAR a 10 40 1",
            "CAR b 50 40 1",
            "RACE a b",
            "RACE a a",
            "RACE a ghost",
            "NITRO ghost",
            "NITRO b",
            "STEP 1",
            "STATE",
            "CAR c 12 44 2",
            "RACE a c",
            "STEP 100",
            "STATE",
            "RANK 3",
            "UNDO",
            "STATE",
            "STATS",
        ],
    )


def stress_cases(rng):
    lines = ["INIT 500"]
    cars = []
    for index in range(12):
        cid = "car%02d" % index
        accel = 12 + (index * 5) % 40
        top = accel + 20 + (index % 7) * 10
        cars.append(cid)
        lines.append("CAR %s %d %d %d" % (cid, accel, top, index % 4))
    while len(lines) < 560:
        op = rng.randrange(10)
        if op < 5:
            first = rng.choice(cars)
            second = rng.choice(cars)
            if first == second:
                lines.append("STEP %d" % rng.randrange(1, 6))
            else:
                lines.append("RACE %s %s" % (first, second))
        elif op < 8:
            lines.append("STEP %d" % rng.randrange(1, 9))
        elif op == 8:
            lines.append("NITRO %s" % rng.choice(cars))
        else:
            lines.append(rng.choice(["STATE", "RANK 5", "STATS", "UNDO"]))
    lines.extend(["STATS", "RANK 3", "STATE", "QUIT"])
    add("19_stress_scale", "stress", "560 deterministic chained commands", lines)

    ids = ["alpha", "bravo", "charlie", "delta", "echo"]
    churn = ["INIT 240"]
    for index, cid in enumerate(ids):
        churn.append("CAR %s %d %d %d" % (cid, 8 + index * 3, 30 + index * 6, index % 3))
    while len(churn) < 300:
        op = rng.randrange(14)
        if op < 3:
            churn.append("RACE %s %s" % (rng.choice(ids), rng.choice(ids)))
        elif op < 7:
            churn.append("STEP %d" % rng.randrange(1, 11))
        elif op < 9:
            churn.append("NITRO %s" % rng.choice(ids))
        elif op < 11:
            churn.append("UNDO")
        elif op < 12:
            churn.append("STATE")
        elif op < 13:
            churn.append(rng.choice(["RANK 4", "STATS"]))
        else:
            churn.append(rng.choice(["STEP 0", "CAR alpha 5 9 1", "RACE alpha alpha", "NITRO zulu"]))
    churn.extend(["STATE", "RANK 6", "STATS", "UNDO", "STATE", "QUIT"])
    add("20_stress_adversarial_churn", "stress", "interleaved churn with errors and undos", churn)


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases(random.Random(2026))
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case in CASES:
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        text = "\n".join(case["lines"]) + "\n"
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": "cases/" + case["id"] + ".in",
                "out_file": "cases/" + case["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    manifest_path = os.path.join(ROOT, "tests", "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
