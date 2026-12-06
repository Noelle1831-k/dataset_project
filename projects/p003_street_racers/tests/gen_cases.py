"""Deterministic generator for the Street Racers semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
SEED = 2026

CASES = []


def add_case(cid, tag, description, lines):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    })


def build_manual():
    add_case("01_smoke_basic", "smoke", "Initialise a race, add two cars and inspect state", [
        "INIT 100 50 40",
        "ADD 1 viper 80 70 3",
        "ADD 2 ghost 60 90 5",
        "STATE",
        "RANK",
        "QUIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Short race with boost, finish and stats", [
        "INIT 40 80 60",
        "ADD 1 comet 70 60 2",
        "ADD 2 blitz 55 80 1",
        "MOVE 1 20 1",
        "MOVE 2 25 0",
        "MOVE 1 20 1",
        "RANK",
        "STATS",
        "QUIT",
    ])
    add_case("03_func_roster_crud", "functional", "Add, duplicate detection, eval and query", [
        "INIT 400 120 60",
        "ADD 7 comet 70 60 3",
        "ADD 7 comet 70 60 3",
        "ADD 8 blitz 55 60 2",
        "ADD 9 phantom 90 40 4",
        "ADD 0 zero 50 50 1",
        "EVAL 7",
        "EVAL 99",
        "QUERY 0 10",
        "STATE",
        "QUIT",
    ])
    add_case("04_func_boost_heat", "functional", "Boost distance, nitro decay and heat busting", [
        "INIT 200 60 25",
        "ADD 1 nitro 70 60 3",
        "ADD 2 steady 50 80 0",
        "MOVE 1 20 1",
        "MOVE 1 20 1",
        "MOVE 2 10 1",
        "MOVE 2 10 0",
        "RANK",
        "QUERY 0 200",
        "STATS",
        "QUIT",
    ])
    add_case("05_func_finish_order", "functional", "Finish ordering across three cars", [
        "INIT 60 120 80",
        "ADD 3 late 60 70 1",
        "ADD 1 early 90 50 2",
        "ADD 2 mid 70 80 1",
        "MOVE 1 30 1",
        "MOVE 1 30 1",
        "MOVE 2 25 0",
        "MOVE 2 25 0",
        "MOVE 2 20 0",
        "MOVE 3 20 0",
        "MOVE 3 20 0",
        "MOVE 3 20 0",
        "RANK",
        "QUERY 60 60 FINISHED",
        "STATS",
        "QUIT",
    ])
    add_case("06_func_undo_rollback", "functional", "Snapshot stack undo and clamped over-undo", [
        "INIT 300 100 50",
        "ADD 1 alpha 60 60 2",
        "ADD 2 beta 70 50 1",
        "MOVE 1 12 1",
        "MOVE 2 9 0",
        "MOVE 1 15 0",
        "STATE",
        "UNDO 3",
        "STATE",
        "STATS",
        "UNDO 100",
        "RANK",
        "QUIT",
    ])
    add_case("07_func_query_filters", "functional", "Range scans with status predicates", [
        "INIT 120 90 45",
        "ADD 4 fast 80 40 2",
        "ADD 1 slow 40 90 1",
        "ADD 3 mid 60 70 3",
        "MOVE 4 30 1",
        "MOVE 1 5 0",
        "MOVE 3 20 1",
        "QUERY 0 15",
        "QUERY 15 60 RACING",
        "QUERY 0 120 ANY",
        "QUERY 50 10",
        "QUERY 0 120 BOGUS",
        "QUIT",
    ])
    add_case("08_func_ranking_ties", "functional", "Tie-breaking by heat then id then finish order", [
        "INIT 50 100 40",
        "ADD 5 same_a 60 60 2",
        "ADD 2 same_b 60 60 2",
        "ADD 8 same_c 60 60 2",
        "MOVE 5 10 0",
        "MOVE 2 10 0",
        "MOVE 8 10 1",
        "RANK",
        "RANK 2",
        "EVAL 8",
        "QUIT",
    ])
    add_case("09_func_stats_mixed", "functional", "Aggregate stats over racing, finished and busted cars", [
        "INIT 40 70 20",
        "ADD 1 rocket 90 60 4",
        "ADD 2 cruiser 50 70 1",
        "ADD 3 reckless 80 50 3",
        "MOVE 1 20 1",
        "MOVE 1 20 0",
        "MOVE 3 15 1",
        "MOVE 3 20 1",
        "MOVE 2 7 0",
        "STATS",
        "RANK",
        "QUIT",
    ])
    add_case("10_func_cross_state", "functional", "Interleaved mutations, queries and undo", [
        "INIT 250 90 55",
        "ADD 1 lead 75 65 3",
        "ADD 2 rival 78 55 2",
        "MOVE 1 18 1",
        "MOVE 2 20 0",
        "EVAL 1",
        "EVAL 2",
        "ADD 3 chaser 65 85 4",
        "MOVE 3 24 1",
        "UNDO 2",
        "QUERY 0 40 RACING",
        "RANK",
        "STATS",
        "STATE",
        "QUIT",
    ])
    add_case("11_edge_empty", "boundary", "Empty and whitespace-only input yields no output", [
        "",
        "   ",
        "\t\t",
        "",
        "  \t  ",
    ])
    add_case("12_edge_thresholds", "boundary", "Exact heat, fuel, nitro and finish thresholds", [
        "INIT 30 30 10",
        "ADD 1 edge 60 60 2",
        "MOVE 1 20 0",
        "MOVE 1 10 0",
        "MOVE 1 1 0",
        "INIT 30 30 10",
        "ADD 1 edge 60 60 2",
        "MOVE 1 7 0",
        "MOVE 1 7 0",
        "MOVE 1 6 0",
        "MOVE 1 5 1",
        "INIT 10 5 100",
        "ADD 1 tiny 50 50 0",
        "MOVE 1 5 0",
        "MOVE 1 5 0",
        "RANK",
        "QUIT",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "Zero values, negatives and integer extremes", [
        "INIT 1 0 1",
        "ADD 1 zero 50 50 0",
        "MOVE 1 1 0",
        "MOVE 1 1 0",
        "MOVE 1 -4 0",
        "ADD -2 neg 50 50 0",
        "ADD 2 nearlimit 100 100 10",
        "ADD 3 huge 101 50 0",
        "MOVE 1 0 0",
        "MOVE 1 1 2",
        "MOVE 1 1 -1",
        "INIT 100000 100000 100000",
        "ADD 99999 nearly 1 1 0",
        "MOVE 99999 50 0",
        "EVAL 99999",
        "QUIT",
    ])
    add_case("14_edge_single_and_ties", "boundary", "Single car roster, odd median and top rank", [
        "INIT 80 40 30",
        "ADD 42 solo 66 77 1",
        "MOVE 42 9 0",
        "RANK",
        "STATS",
        "RANK 1",
        "QUERY 9 9",
        "EVAL 42",
        "QUIT",
    ])
    add_case("15_cf_early_exits", "control_flow", "Guards before INIT and recovery afterwards", [
        "STATE",
        "ADD 1 early 50 50 1",
        "MOVE 1 5 0",
        "RANK",
        "QUERY 0 5",
        "STATS",
        "EVAL 1",
        "UNDO 1",
        "INIT 100 50 30",
        "ADD 1 early 50 50 1",
        "MOVE 1 5 0",
        "STATE",
        "QUIT",
    ])
    add_case("16_cf_loop_continue_break", "control_flow", "QUIT halts the stream, blanks skipped, alternating flags", [
        "INIT 90 60 35",
        "ADD 1 a 60 60 3",
        "",
        "MOVE 1 8 1",
        "   ",
        "MOVE 1 8 0",
        "MOVE 1 8 1",
        "MOVE 1 8 1",
        "MOVE 1 8 1",
        "MOVE 1 8 0",
        "STATS",
        "QUIT",
        "MOVE 1 8 0",
        "ADD 2 never 50 50 1",
        "RANK",
    ])
    add_case("17_cf_guard_shortcircuit", "control_flow", "Compound guard order for spent cars", [
        "INIT 25 90 20",
        "ADD 1 bust 90 60 3",
        "ADD 2 done 90 60 3",
        "ADD 3 limp 50 70 2",
        "MOVE 1 18 1",
        "MOVE 2 25 0",
        "MOVE 2 3 0",
        "MOVE 1 5 1",
        "MOVE 1 5 0",
        "MOVE 3 9 1",
        "MOVE 3 9 0",
        "QUERY 0 10 BUSTED",
        "QUERY 0 25 FINISHED",
        "RANK",
        "QUIT",
    ])
    add_case("18_err_syntax_args", "error_handling", "Malformed syntax followed by valid recovery", [
        "BOGUS",
        "INIT",
        "INIT 10 20",
        "INIT abc 10 20",
        "INIT 0 10 20",
        "STATE",
        "INIT 120 80 40",
        "ADD 1",
        "ADD 1 bad-name! 50 50 1",
        "ADD 1 good 50 50",
        "ADD 1 good 50 50 11",
        "ADD 1 good 50 50 1",
        "MOVE 1 2",
        "MOVE 1 2 two",
        "MOVE 1 51 0",
        "QUERY 5",
        "QUERY 0 120 XX",
        "QUERY 10 5",
        "ADD 2 ok 40 40 0",
        "MOVE 2 3 0",
        "RANK",
        "QUIT",
    ])
    add_case("19_err_domain_recovery", "error_handling", "Domain errors and continued valid play", [
        "INIT 30 20 15",
        "ADD 1 prime 70 60 2",
        "ADD 1 prime 70 60 2",
        "ADD 2 second 60 60 1",
        "MOVE 9 4 0",
        "MOVE 1 25 1",
        "MOVE 1 10 0",
        "MOVE 1 5 0",
        "MOVE 1 5 0",
        "MOVE 2 6 1",
        "MOVE 2 6 1",
        "MOVE 2 20 0",
        "MOVE 2 20 1",
        "EVAL 9",
        "UNDO 4",
        "QUERY 0 30",
        "STATS",
        "QUIT",
    ])


def build_stress():
    rng = random.Random(SEED + 7)
    lines = ["INIT 800 400 120"]
    for cid in range(1, 19):
        speed = rng.randint(30, 100)
        handling = rng.randint(30, 100)
        nitro = rng.randint(0, 6)
        lines.append("ADD %d car%d %d %d %d" % (cid, cid, speed, handling, nitro))
    for _ in range(560):
        roll = rng.random()
        if roll < 0.58:
            cid = rng.randint(1, 18)
            delta = rng.randint(1, 12)
            boost = rng.randint(0, 1)
            lines.append("MOVE %d %d %d" % (cid, delta, boost))
        elif roll < 0.72:
            lo = rng.randint(0, 200)
            hi = lo + rng.randint(0, 500)
            lines.append("QUERY %d %d" % (lo, min(hi, 800)))
        elif roll < 0.80:
            lines.append("RANK")
        elif roll < 0.87:
            lines.append("EVAL %d" % rng.randint(1, 18))
        elif roll < 0.93:
            lines.append("STATS")
        elif roll < 0.98:
            lines.append("UNDO %d" % rng.randint(1, 4))
        else:
            lines.append("STATE")
    add_case("20_stress_scale", "stress", "579 commands across 18 cars with mixed queries", lines)

    lines = ["INIT 300 150 90"]
    for cid in range(1, 11):
        lines.append("ADD %d churn%d %d %d %d" % (
            cid, cid, rng.randint(40, 100), rng.randint(40, 100), rng.randint(0, 5)))
    next_id = 11
    for _ in range(540):
        roll = rng.random()
        if roll < 0.30 and next_id <= 32:
            lines.append("ADD %d churn%d %d %d %d" % (
                next_id, next_id, rng.randint(40, 100), rng.randint(40, 100),
                rng.randint(0, 5)))
            next_id += 1
        elif roll < 0.62:
            cid = rng.randint(1, next_id - 1)
            lines.append("MOVE %d %d %d" % (cid, rng.randint(1, 10), rng.randint(0, 1)))
        elif roll < 0.76:
            lines.append("UNDO %d" % rng.randint(1, 5))
        elif roll < 0.86:
            lines.append("QUERY %d %d" % (
                rng.randint(0, 100), rng.randint(100, 300)))
        elif roll < 0.93:
            lines.append("RANK")
        elif roll < 0.98:
            lines.append("EVAL %d" % rng.randint(1, next_id - 1))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    add_case("21_stress_churn", "stress", "550 churn commands with add, move, undo and query", lines)


def write_suite():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p003_street_racers",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        name = case["id"] + ".in"
        in_file = os.path.join(CASE_DIR, name)
        with open(in_file, "w", encoding="utf-8") as handle:
            body = "\n".join(case["lines"])
            if body:
                handle.write(body + "\n")
            else:
                handle.write("\n")
        entry = {
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        }
        manifest["cases"].append(entry)
    target = os.path.join(HERE, "manifest.json")
    with open(target, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest["cases"])


if __name__ == "__main__":
    build_manual()
    build_stress()
    count = write_suite()
    print("generated %d cases" % count)
