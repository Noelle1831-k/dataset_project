#!/usr/bin/env python3
"""Deterministic case generator for the Empire Builder CLI suite."""

import json
import os
import random

TASK_ID = "p022_empire_builder"
HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
CASES = []


def add(cid, tag, lines, description):
    CASES.append({
        "id": cid,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


def write_all():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    for case in CASES:
        path = os.path.join(CASE_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]))
            handle.write("\n")
    entries = []
    for case in CASES:
        entries.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/%s.in" % case["id"],
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def build_smoke():
    add("01_smoke_basic", "smoke", [
        "INIT 100 100 100",
        "BUILD FARM 1",
        "BUILD MINE 1",
        "TRAIN SPEAR 2",
        "TICK 2",
        "QUERY RES",
        "STATS",
    ], "Basic init, build, train and one short tick.")

    add("02_smoke_workflow", "smoke", [
        "INIT 200 120 160",
        "BUILD FARM 2",
        "BUILD MARKET 1",
        "TRAIN ARCHER 4",
        "TICK 2",
        "RAID Rebels 10",
        "QUERY BUILDINGS",
        "QUERY UNITS",
        "UNDO",
        "QUERY RES",
    ], "End-to-end workflow with a successful raid and undo.")


def build_functional():
    add("03_func_init_build", "functional", [
        "INIT 500 200 400",
        "BUILD FARM 3",
        "BUILD MINE 2",
        "BUILD LUMBER 4",
        "BUILD MARKET 1",
        "BUILD BARRACK 2",
        "QUERY BUILDINGS",
        "BUILD FARM 1000",
        "QUERY RES",
    ], "Every building type is constructed and then an unaffordable batch fails.")

    add("04_func_train_raid_win", "functional", [
        "INIT 300 200 100",
        "BUILD BARRACK 2",
        "TRAIN SPEAR 10",
        "TRAIN ARCHER 6",
        "TRAIN CAVALRY 4",
        "RAID Northwind 40",
        "RAID Northwind 5",
        "QUERY UNITS",
        "STATS",
    ], "Trained army wins two raids with loot and casualties.")

    add("05_func_tick_production", "functional", [
        "INIT 50 20 40",
        "BUILD FARM 4",
        "BUILD MINE 3",
        "BUILD LUMBER 2",
        "BUILD MARKET 2",
        "TICK 1",
        "TICK 3",
        "TICK 5",
        "QUERY RES",
    ], "Tick production from all four yielding building types with upkeep.")

    add("06_func_undo_rollback", "functional", [
        "INIT 400 300 300",
        "BUILD FARM 2",
        "TRAIN SPEAR 5",
        "TICK 2",
        "RAID Orcs 6",
        "TRAIN CAVALRY 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY RES",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY RES",
    ], "Deep undo chain walks the empire back to its initial snapshot.")

    add("07_func_query_listings", "functional", [
        "INIT 300 180 240",
        "BUILD FARM 2",
        "BUILD MINE 5",
        "BUILD LUMBER 1",
        "BUILD MARKET 3",
        "TRAIN SPEAR 4",
        "TRAIN ARCHER 2",
        "QUERY BUILDINGS",
        "QUERY UNITS",
        "QUERY TOP 4",
        "QUERY RANGE 1 2",
        "QUERY RANGE 5 5",
        "QUERY RANGE 0 0",
        "QUERY RES",
    ], "All query shapes including range scans and top-k listing.")

    add("08_func_ranking_ties", "functional", [
        "INIT 900 600 900",
        "BUILD FARM 4",
        "BUILD MINE 4",
        "BUILD LUMBER 2",
        "BUILD MARKET 2",
        "BUILD BARRACK 1",
        "TRAIN SPEAR 4",
        "TRAIN ARCHER 4",
        "TRAIN CAVALRY 4",
        "QUERY TOP 8",
        "QUERY TOP 2",
        "QUERY TOP 1",
    ], "Ranking ties resolve by ascending type name after count descending.")

    add("09_func_raid_outcomes", "functional", [
        "INIT 600 400 300",
        "TRAIN SPEAR 4",
        "RAID Alpha 12",
        "RAID Beta 13",
        "RAID Gamma 200",
        "TRAIN ARCHER 4",
        "RAID Delta 12",
        "RAID Echo 21",
        "STATS",
    ], "Win, draw and loss branches of the raid resolver.")

    add("10_func_stats_score", "functional", [
        "INIT 1000 800 600",
        "BUILD FARM 3",
        "BUILD MINE 3",
        "BUILD BARRACK 3",
        "TRAIN CAVALRY 6",
        "TRAIN ARCHER 4",
        "TICK 4",
        "RAID Corsairs 18",
        "RAID Corsairs 9",
        "RAID Corsairs 40",
        "STATS",
    ], "Aggregate score, power, defense and raid win-rate statistics.")


def build_boundary():
    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
    ], "Whitespace-only stdin yields empty output and exit code zero.")

    add("12_edge_thresholds", "boundary", [
        "INIT 1000000000 1000000000 1000000000",
        "BUILD FARM 1000",
        "BUILD FARM 1001",
        "BUILD FARM 0",
        "BUILD MINE 1000",
        "TICK 1000",
        "TICK 1001",
        "TICK 0",
        "RAID Wall 1",
        "RAID Wall 1000000",
        "RAID Wall 1000001",
        "QUERY TOP 50",
        "QUERY TOP 51",
        "QUERY TOP 0",
        "INIT 1000000001 0 0",
        "INIT 1000000000 0 0",
        "QUERY RES",
    ], "Exact boundary acceptance and one-past rejection for every limit.")

    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT 0 0 0",
        "BUILD FARM 1",
        "TRAIN SPEAR 1",
        "BUILD LUMBER -1",
        "TRAIN ARCHER -3",
        "TICK -1",
        "TICK +1",
        "INIT +5 -3 0",
        "INIT 5 5 5",
        "BUILD MARKET 2",
        "TRAIN CAVALRY 1",
        "INIT 0 0 0",
        "QUERY RES",
        "STATS",
    ], "Zero resources, negative and signed arguments, plus explicit plus signs.")

    add("14_edge_single_and_ties", "boundary", [
        "INIT 100 100 100",
        "TRAIN SPEAR 1",
        "RAID Single 2",
        "RAID Single 3",
        "RAID Single 4",
        "UNDO",
        "QUERY RES",
        "TRAIN ARCHER 1",
        "TRAIN CAVALRY 1",
        "QUERY TOP 3",
        "STATS",
    ], "Single-unit army against draw, win and loss garrison thresholds.")


def build_control_flow():
    add("15_cf_early_exits", "control_flow", [
        "INIT 100 100 100",
        "BUILD FARM 2",
        "",
        "   ",
        "QUIT",
        "BUILD MINE 1000",
        "STATS",
    ], "QUIT stops the loop early and blank lines are skipped.")

    add("16_cf_loop_continue_break", "control_flow", [
        "INIT 20 0 40",
        "TRAIN CAVALRY 8",
        "TICK 12",
        "QUERY UNITS",
        "STATS",
        "INIT 300 0 0",
        "TRAIN SPEAR 10",
        "TICK 6",
        "QUERY UNITS",
    ], "Starvation loop deserts units one per tick until the army is gone.")


def build_errors():
    add("17_err_syntax_args", "error_handling", [
        "BUILD",
        "INIT 1 2",
        "INIT 1 2 3 4",
        "TICK",
        "TICK abc",
        "RAID onlytarget",
        "UNDO now",
        "QUERY",
        "QUERY WHAT",
        "QUERY TOP",
        "QUERY RANGE 3",
        "QUERY RANGE 10 2",
        "STATS extra",
        "FLY 1 2",
        "INIT 10 10 10",
        "BUILD FARM 1",
        "QUERY RES",
    ], "Malformed arity and bad types, then a valid recovery command.")

    add("18_err_domain_recovery", "error_handling", [
        "INIT 50 50 50",
        "BUILD CASTLE 1",
        "BUILD farm 1",
        "TRAIN WIZARD 1",
        "TRAIN archer 1",
        "RAID bad-name! 5",
        "RAID this_name_is_way_too_long 5",
        "RAID 9target 5",
        "BUILD FARM 1",
        "TRAIN SPEAR 2",
        "RAID valid_target 2",
        "STATS",
    ], "Unknown domains and illegal raid names, then successful recovery.")


def build_stress():
    rng = random.Random(2026)
    buildings = ["FARM", "MINE", "LUMBER", "MARKET", "BARRACK"]
    units = ["SPEAR", "ARCHER", "CAVALRY"]
    lines = ["INIT 1000000000 1000000000 1000000000"]
    for i in range(600):
        pick = rng.randint(0, 9)
        if pick <= 2:
            lines.append("BUILD %s %d" % (rng.choice(buildings), rng.randint(1, 6)))
        elif pick <= 5:
            lines.append("TRAIN %s %d" % (rng.choice(units), rng.randint(1, 8)))
        elif pick == 6:
            lines.append("TICK %d" % rng.randint(1, 3))
        elif pick == 7:
            lines.append("RAID Foe%d %d" % (rng.randint(1, 30), rng.randint(1, 40)))
        elif pick == 8:
            lines.append("QUERY TOP %d" % rng.randint(1, 6))
        else:
            lines.append("UNDO")
    add("19_stress_scale", "stress", lines,
        "600 deterministic mixed commands exercising the full state machine.")

    rng2 = random.Random(2026)
    churn = ["INIT 200000 200000 200000"]
    for i in range(420):
        pick = rng2.randint(0, 11)
        if pick <= 2:
            churn.append("BUILD %s %d" % (rng2.choice(buildings), rng2.randint(1, 4)))
        elif pick <= 5:
            churn.append("TRAIN %s %d" % (rng2.choice(units), rng2.randint(1, 5)))
        elif pick <= 7:
            churn.append("UNDO")
        elif pick == 8:
            churn.append("TICK %d" % rng2.randint(1, 4))
        elif pick == 9:
            churn.append("RAID Churn%d %d" % (rng2.randint(1, 9), rng2.randint(1, 25)))
        elif pick == 10:
            churn.append("QUERY RANGE %d %d" % (rng2.randint(0, 2), rng2.randint(2, 5)))
        else:
            churn.append("STATS")
    for extra in ("INIT 0 0 0", "UNDO", "UNDO", "UNDO", "QUERY RES", "STATS"):
        churn.append(extra)
    add("20_stress_adversarial_churn", "stress", churn,
        "Interleaved build/train/raid/undo churn with exhausted history.")


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    write_all()
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
