"""Deterministic input corpus and manifest generator for Model-B."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
REGIONS = ["NORTH", "SOUTH", "EAST", "WEST", "CENTRAL"]
CASES = []


def add(case_id, tag, description, lines):
    """Register one case, removing indentation-only blank edges."""
    while lines and not lines[0].strip():
        lines.pop(0)
    while lines and not lines[-1].strip():
        lines.pop()
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def basic_cases():
    add("01_smoke_basic", "smoke", "Register one rep and inspect a created territory.", [
        "REGISTER avery Avery north 750000",
        "ASSIGN north1 avery NORTH 500000 1000000",
        "UPDATE north1 actual=250000",
        "FILTER sort=id",
        "LEADERBOARD 5",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Create, mutate, remove and undo a small pipeline.", [
        "REGISTER r1 Alpha NORTH 100000",
        "REGISTER r2 Beta SOUTH 200000",
        "ASSIGN t1 r1 north 400000 800000",
        "ASSIGN t2 r2 south 300000 600000",
        "UPDATE t1 actual=200000",
        "UPDATE t2 actual=450000 status=inactive",
        "FILTER status=all sort=score order=desc",
        "LEADERBOARD 4 metric=actual",
        "REMOVE t1",
        "ROLLBACK 1",
        "LEADERBOARD 4",
        "QUIT",
    ])


def functional_cases():
    add("03_func_register_assign", "functional", "Registration validation plus assignment upsert semantics.", [
        "REGISTER rep-a Alpha west 100000",
        "REGISTER rep-b Beta north 200000",
        "REGISTER rep-c Gamma 123 42",
        "REGISTER rep-a Again WEST 1",
        "ASSIGN terr-a rep-a west 400000 900000",
        "UPDATE terr-a actual=300000",
        "ASSIGN terr-a rep-b WEST 800000 1000000",
        "FILTER status=all sort=id",
        "ASSIGN bad-r rep-z east 1 1",
        "ASSIGN bad-2 rep-a east 1 0",
        "EXIT",
    ])
    add("04_func_update", "functional", "Every update key and value transition.", [
        "REGISTER r1 Alpha NORTH 100000",
        "REGISTER r2 Beta SOUTH 200000",
        "ASSIGN t1 r1 north 100000 1000000",
        "UPDATE t1 potential=250000 target=2000000 actual=400000",
        "UPDATE t1 region=south rep=r2",
        "UPDATE t1 status=inactive",
        "FILTER status=inactive sort=id",
        "UPDATE t1 status=active target=1 actual=100000",
        "FILTER sort=potential order=desc",
        "UPDATE t1 unknown=7",
        "UPDATE t1 potential=5 potential=6",
        "UPDATE t1 target=0",
        "EXIT",
    ])
    add("05_func_remove_rollback", "functional", "Removal followed by exact LIFO restoration.", [
        "REGISTER r1 Alpha NORTH 100000",
        "REGISTER r2 Beta SOUTH 200000",
        "ASSIGN t1 r1 north 100000 500000",
        "ASSIGN t2 r2 south 200000 600000",
        "UPDATE t1 actual=80000",
        "UPDATE t2 actual=90000",
        "REMOVE t2",
        "ROLLBACK 1",
        "FILTER sort=id",
        "UPDATE t1 potential=999",
        "REMOVE t1",
        "ROLLBACK 2",
        "FILTER status=all sort=id",
        "ROLLBACK 0",
    ])
    add("06_func_filter_sort", "functional", "All sort keys, directions, predicates and limits.", [
        "REGISTER r1 Alpha NORTH 100000",
        "REGISTER r2 Beta SOUTH 200000",
        "REGISTER r3 Gamma EAST 300000",
        "ASSIGN t1 r1 north 300000 1000000",
        "ASSIGN t2 r2 south 100000 500000",
        "ASSIGN t3 r3 east 200000 400000",
        "UPDATE t1 actual=200000",
        "UPDATE t2 actual=250000",
        "UPDATE t3 actual=100000",
        "FILTER sort=id order=desc",
        "FILTER sort=potential order=asc",
        "FILTER sort=target order=desc limit=2",
        "FILTER sort=actual order=asc limit=2",
        "FILTER sort=score order=desc",
        "FILTER region=NORTH rep=r1 min_potential=100000 max_potential=300000",
        "FILTER min_score=2500 max_score=8333 status=all",
        "FILTER min_potential=8 max_potential=2",
    ])
    add("07_func_leaderboard_metrics", "functional", "Aggregation, regional restriction and metric choice.", [
        "REGISTER r1 Alpha NORTH 100000",
        "REGISTER r2 Beta NORTH 200000",
        "REGISTER r3 Gamma SOUTH 300000",
        "ASSIGN t1 r1 north 100000 1000000",
        "ASSIGN t2 r1 north 200000 1000000",
        "ASSIGN t3 r2 north 300000 2000000",
        "ASSIGN t4 r3 south 400000 800000",
        "UPDATE t1 actual=500000",
        "UPDATE t2 actual=600000",
        "UPDATE t3 actual=300000",
        "UPDATE t4 actual=700000",
        "LEADERBOARD 10",
        "LEADERBOARD 10 metric=potential",
        "LEADERBOARD 10 metric=actual region=north",
        "LEADERBOARD 1 region=west",
        "LEADERBOARD 0",
        "LEADERBOARD 101",
    ])
    add("08_func_tie_break", "functional", "Stable tie-breaks for score, actual and potential.", [
        "REGISTER z9 Zed NORTH 1",
        "REGISTER a1 Alpha NORTH 1",
        "REGISTER m5 Mid NORTH 1",
        "ASSIGN t9 z9 north 100 1000",
        "ASSIGN t1 a1 north 100 1000",
        "ASSIGN t5 m5 north 100 1000",
        "UPDATE t9 actual=500",
        "UPDATE t1 actual=500",
        "UPDATE t5 actual=500",
        "LEADERBOARD 3",
        "LEADERBOARD 3 metric=potential",
        "FILTER sort=score order=desc",
        "FILTER sort=actual order=desc",
        "FILTER sort=id order=desc limit=2",
    ])
    add("09_func_cross_command", "functional", "State is shared across assignment, filtering and rollback.", [
        "REGISTER r1 Alpha NORTH 100000",
        "REGISTER r2 Beta SOUTH 200000",
        "ASSIGN t1 r1 north 100000 400000",
        "ASSIGN t2 r2 SOUTH 200000 800000",
        "UPDATE t2 actual=200000 status=inactive",
        "FILTER status=active",
        "FILTER rep=r2 status=all",
        "ASSIGN t1 r2 south 500000 500000",
        "UPDATE t1 actual=450000",
        "LEADERBOARD 5 metric=actual",
        "REMOVE t1",
        "ROLLBACK 2",
        "FILTER status=all sort=id",
        "LEADERBOARD 5",
    ])
    add("10_func_rollback_chain", "functional", "Long undo chain with snapshots and remaining counters.", [
        "REGISTER r1 Alpha NORTH 100000",
        "REGISTER r2 Beta SOUTH 200000",
        "ASSIGN t1 r1 north 100000 1000000",
        "ASSIGN t2 r2 south 200000 1000000",
        "UPDATE t1 actual=100000",
        "UPDATE t2 actual=200000",
        "REMOVE t1",
        "ROLLBACK 1",
        "ROLLBACK 1",
        "FILTER status=all sort=id",
        "ROLLBACK 2",
        "FILTER status=all sort=id",
        "ASSIGN t3 r1 west 300000 900000",
        "UPDATE t3 actual=30000",
        "ROLLBACK 2",
        "FILTER status=all sort=id",
        "ROLLBACK 99",
    ])
    add("21_func_filter_stats", "functional", "Lower median, mean score and limited summary rows.", [
        "REGISTER r1 Alpha NORTH 1",
        "REGISTER r2 Beta SOUTH 1",
        "ASSIGN a r1 north 10 1000",
        "ASSIGN b r2 south 20 1000",
        "ASSIGN c r1 north 30 1000",
        "ASSIGN d r2 south 40 1000",
        "UPDATE a actual=100",
        "UPDATE b actual=200",
        "UPDATE c actual=300",
        "UPDATE d actual=400",
        "FILTER sort=potential limit=3",
        "FILTER sort=score order=desc limit=2",
        "FILTER min_potential=20 max_potential=30",
        "FILTER status=all",
    ])


def boundary_cases():
    add("11_edge_empty", "boundary", "Queries and rollback against an empty registry.", [
        "",
        "FILTER",
        "FILTER status=all limit=10",
        "LEADERBOARD 1",
        "LEADERBOARD 100 region=north",
        "ROLLBACK 0",
        "ROLLBACK 1",
        "FILTER region=NORTH",
        "",
    ])
    add("12_edge_thresholds", "boundary", "Inclusive score and potential boundary sweeps.", [
        "REGISTER r1 Alpha NORTH 1",
        "ASSIGN t0 r1 north 0 10000",
        "ASSIGN t5 r1 north 100 10000",
        "ASSIGN t6 r1 north 200 10000",
        "ASSIGN t9 r1 north 300 10000",
        "ASSIGN tm r1 north 400 1",
        "UPDATE t5 actual=5000",
        "UPDATE t6 actual=5001",
        "UPDATE t9 actual=9999",
        "UPDATE tm actual=10000000",
        "FILTER min_score=5000",
        "FILTER max_score=5000",
        "FILTER min_score=5001 max_score=9999",
        "FILTER min_score=9999 max_score=10000",
        "FILTER min_potential=100 max_potential=200",
        "FILTER min_potential=0 max_potential=0",
        "FILTER min_score=10001",
        "LEADERBOARD 5",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Zero quota, zero actual, maximum values and overflows.", [
        "REGISTER z0 Zero west 0",
        "REGISTER neg Negative north -1",
        "ASSIGN zero z0 west 0 1",
        "ASSIGN maxed z0 east 100000000 100000000",
        "UPDATE maxed actual=100000000",
        "UPDATE zero actual=0 potential=100000000",
        "FILTER status=all sort=score order=desc",
        "LEADERBOARD 2",
        "REGISTER big Big north 100000001",
        "ASSIGN huge z0 west 100000001 1",
        "UPDATE huge target=0",
        "ROLLBACK -1",
        "FILTER min_potential=999999999",
        "EXIT",
    ])
    add("14_edge_single_ties", "boundary", "Single entity, top-one and duplicate metric ties.", [
        "REGISTER only Only NORTH 5",
        "ASSIGN solo only north 7 9",
        "UPDATE solo actual=3",
        "LEADERBOARD 1",
        "LEADERBOARD 100 metric=score",
        "FILTER sort=score order=asc limit=1",
        "REGISTER tieB TieB NORTH 5",
        "REGISTER tieA TieA NORTH 5",
        "ASSIGN b tieB north 7 9",
        "ASSIGN a tieA north 7 9",
        "UPDATE b actual=3",
        "UPDATE a actual=3",
        "LEADERBOARD 3 metric=potential",
        "FILTER sort=actual order=desc",
    ])


def control_cases():
    add("15_cf_early_exits", "control_flow", "EXIT short-circuits later commands and preserves prior output.", [
        "REGISTER r1 Alpha NORTH 10",
        "ASSIGN t1 r1 north 10 20",
        "FILTER",
        "EXIT",
        "REGISTER ghost Ghost SOUTH 1",
        "FILTER",
        "THIS WOULD FAIL",
    ])
    add("16_cf_loop_guard", "control_flow", "Guard clauses, blank lines and alternating valid/invalid filters.", [
        "",
        "FILTER",
        "",
        "FILTER limit=1 limit=2",
        "FILTER min_score=20 max_score=10",
        "FILTER region=",
        "FILTER sort=score order=desc",
        "REGISTER r1 Alpha NORTH 10",
        "ASSIGN t1 r1 north 50 100",
        "UPDATE t1 actual=75",
        "FILTER status=ACTIVE min_score=7500",
        "FILTER status=all sort=id limit=0",
        "FILTER sort=score order=asc limit=1",
        "BOGUS",
        "FILTER sort=score order=desc limit=1",
        "LEADERBOARD 1 region=north",
        "EXIT",
        "FILTER",
    ])


def error_cases():
    add("17_err_syntax_args", "error_handling", "Syntax, arity, key and numeric errors followed by recovery.", [
        "REGISTER",
        "REGISTER r1 Alpha NORTH",
        "REGISTER r1 Alpha NORTH 10 extra",
        "ASSIGN t1 r1 north 10",
        "UPDATE",
        "UPDATE t1",
        "UPDATE t1 missing",
        "UPDATE t1 =7",
        "UPDATE t1 potential=7=8",
        "ROLLBACK",
        "ROLLBACK -1",
        "REMOVE",
        "REMOVE t1 extra",
        "REGISTER r1 Alpha NORTH 10",
        "ASSIGN t1 r1 north 10 20",
        "FILTER",
        "LEADERBOARD",
        "EXIT",
    ])
    add("18_err_domain_recovery", "error_handling", "Duplicate, missing entity and empty undo errors.", [
        "REGISTER r1 Alpha NORTH 10",
        "REGISTER r1 Again SOUTH 20",
        "ASSIGN t1 nobody north 10 20",
        "ASSIGN t1 r1 north 10 20",
        "UPDATE t2 actual=3",
        "REMOVE t2",
        "ROLLBACK 1",
        "ASSIGN t2 r1 south 20 30",
        "UPDATE t2 actual=15",
        "REMOVE t2",
        "ROLLBACK 1",
        "FILTER status=all sort=id",
        "ROLLBACK 9",
        "ROLLBACK 3",
        "FILTER",
    ])
    add("22_err_missing_recovery", "error_handling", "Malformed identifiers and missing ids with recovery.", [
        "REGISTER bad/id Alpha NORTH 1",
        "REGISTER r1 Alpha NORTH 1",
        "ASSIGN t1 r1 north 1 1",
        "UPDATE t1 rep=ghost",
        "UPDATE t1 region=123456789",
        "UPDATE t1 status=paused",
        "FILTER rep=bad/id",
        "FILTER status=paused",
        "LEADERBOARD 1 metric=quota",
        "LEADERBOARD 1 extra=1",
        "ASSIGN t2 r1 north 2 2",
        "UPDATE t1 actual=1",
        "FILTER status=all sort=id",
        "LEADERBOARD 2",
    ])


def stress_scale():
    lines = []
    reps = 32
    territories = 220
    for i in range(reps):
        lines.append("REGISTER rep{:02d} Name{:02d} {} {}".format(
            i, i, REGIONS[i % len(REGIONS)], 50000 + i * 1000
        ))
    for i in range(territories):
        lines.append("ASSIGN ter{:03d} rep{:02d} {} {} {}".format(
            i, i % reps, REGIONS[(i + 2) % len(REGIONS)].lower(),
            100000 + i * 1000, 200000 + i * 2000
        ))
    for i in range(territories):
        target = 200000 + i * 2000
        actual = RNG.randrange(0, target + 1)
        lines.append("UPDATE ter{:03d} actual={} potential={}".format(
            i, actual, 100000 + i * 1000 + RNG.randrange(0, 5000)
        ))
    for i in range(60):
        if i % 3 == 0:
            lines.append("FILTER region={} sort=score order=desc limit={}".format(
                REGIONS[i % len(REGIONS)], 3 + i % 8
            ))
        elif i % 3 == 1:
            lines.append("LEADERBOARD {} metric={} region={}".format(
                5 + i % 10, ["score", "actual", "potential"][i % 3], REGIONS[i % len(REGIONS)]
            ))
        else:
            lines.append("FILTER status=all min_potential={} max_score={} sort=id".format(
                i * 1000, 5000 + i * 100
            ))
    for i in range(30):
        lines.append("REMOVE ter{:03d}".format(i))
    for i in range(10):
        lines.append("ROLLBACK 2")
    lines.append("FILTER status=all sort=id limit=12")
    lines.append("LEADERBOARD 12")
    lines.append("EXIT")
    add("19_stress_scale", "stress", "572 deterministic commands across a populated registry.", lines)


def stress_churn():
    lines = []
    for i in range(20):
        lines.append("REGISTER c{:02d} Churn{:02d} {} {}".format(
            i, i, REGIONS[i % len(REGIONS)], 1000 + i
        ))
    for cycle in range(5):
        for i in range(16):
            index = cycle * 16 + i
            lines.append("ASSIGN c{:03d} c{:02d} {} {} {}".format(
                index, index % 20, REGIONS[(index + cycle) % len(REGIONS)],
                1000 + index * 7, 2000 + index * 11
            ))
        for i in range(12):
            index = cycle * 16 + i
            lines.append("UPDATE c{:03d} actual={} status={}".format(
                index, RNG.randrange(0, 5000), "active" if (index + cycle) % 4 else "inactive"
            ))
        for i in range(3):
            lines.append("FILTER region={} sort={} order=desc limit=4".format(
                REGIONS[(cycle + i) % len(REGIONS)], ["score", "actual", "potential"][i]
            ))
        lines.append("LEADERBOARD 6 metric=actual")
        lines.append("LEADERBOARD 4 region={}".format(REGIONS[cycle % len(REGIONS)]))
        lines.append("ROLLBACK 3")
        for i in range(4):
            index = cycle * 16 + i * 3
            lines.append("REMOVE c{:03d}".format(index))
        lines.append("FILTER status=all sort=id limit=5")
    lines.append("ROLLBACK 5")
    lines.append("LEADERBOARD 10")
    lines.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query cycles.", lines)


def generate():
    """Write every input file and the canonical v2 manifest."""
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_scale()
    stress_churn()
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        path = CASES_DIR / ("{}.in".format(case["id"]))
        path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/{}.in".format(case["id"]),
            "out_file": "cases/{}.out".format(case["id"]),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p195_sales_territory_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    generate()
