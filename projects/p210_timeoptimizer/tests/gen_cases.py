"""Deterministic case generator for TimeOptimizer (20 semantic cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TARGET = os.path.dirname(HERE)


def block(lines):
    return "\n".join(lines) + "\n"


def build_cases():
    cases = []

    cases.append(("01_smoke_basic", "smoke", "Minimal add/list/stats happy path", [
        "ADD 1 30 5 100 -",
        "ADD 2 15 9 80 1",
        "ADD 3 45 3 200 1,2",
        "LIST",
        "STATS",
    ]))

    cases.append(("02_smoke_workflow", "smoke", "Add, replan, query, rank, undo workflow", [
        "ADD 10 40 7 300 -",
        "ADD 11 20 7 250 10",
        "ADD 12 25 2 400 11",
        "PLAN 0",
        "UPD 11 30 8 260 10",
        "PLAN 0",
        "QUERY 7 300",
        "RANK 2",
        "STATS",
        "UNDO",
        "LIST",
        "QUIT",
    ]))

    cases.append(("03_func_add_update", "functional", "Repeated create and full-field replacement", [
        "ADD 5 10 1 50 -",
        "ADD 6 20 2 60 5",
        "ADD 7 30 3 70 5,6",
        "UPD 5 12 9 40 -",
        "UPD 6 21 8 90 5",
        "LIST",
        "STATS",
        "UPD 7 5 1 100 -",
        "LIST",
    ]))

    cases.append(("04_func_query_filter", "functional", "Filter thresholds across priority and deadline", [
        "ADD 1 10 10 500 -",
        "ADD 2 20 20 400 -",
        "ADD 3 30 30 300 -",
        "ADD 4 40 40 200 -",
        "ADD 5 50 50 100 -",
        "QUERY 30 300",
        "QUERY 10 500",
        "QUERY 50 100",
        "QUERY 51 600",
        "QUERY 0 0",
    ]))

    cases.append(("05_func_rank_tiebreak", "functional", "Multi-key ranking with duplicate priorities", [
        "ADD 30 10 9 200 -",
        "ADD 10 10 9 200 -",
        "ADD 20 10 9 150 -",
        "ADD 40 10 9 150 -",
        "ADD 50 5 9 250 -",
        "RANK 3",
        "RANK 10",
        "RANK 1",
        "QUERY 9 150",
    ]))

    cases.append(("06_func_plan_deps", "functional", "Dependency-aware scheduling with an offset now", [
        "ADD 1 10 5 100 -",
        "ADD 2 15 7 100 1",
        "ADD 3 20 7 90 2",
        "ADD 4 5 9 100 3",
        "ADD 5 8 1 300 1",
        "PLAN 0",
        "PLAN 25",
        "QUERY 7 100",
    ]))

    cases.append(("07_func_undo_rollback", "functional", "Snapshot rollback across mixed mutations", [
        "ADD 1 10 5 100 -",
        "ADD 2 20 6 200 1",
        "UPD 1 50 1 10 -",
        "DEL 2",
        "LIST",
        "UNDO",
        "LIST",
        "UNDO",
        "UNDO",
        "LIST",
        "UNDO",
        "UNDO",
        "STATS",
    ]))

    cases.append(("08_func_delete_cascade", "functional", "Delete strips dependency edges, undo restores", [
        "ADD 1 10 5 100 -",
        "ADD 2 10 5 100 1",
        "ADD 3 10 5 100 2",
        "ADD 4 10 5 100 2",
        "DEL 2",
        "LIST",
        "PLAN 0",
        "UNDO",
        "LIST",
        "QUERY 1 100",
    ]))

    cases.append(("09_func_stats_aggregate", "functional", "Even and odd count median and floor mean", [
        "ADD 1 10 5 10 -",
        "ADD 2 20 5 10 -",
        "ADD 3 30 5 10 -",
        "STATS",
        "ADD 4 41 5 10 -",
        "STATS",
        "DEL 1",
        "STATS",
        "DEL 2",
        "STATS",
    ]))

    cases.append(("10_func_cross_command", "functional", "State carried across every command family", [
        "ADD 1 10 3 90 -",
        "ADD 2 12 8 80 -",
        "ADD 3 7 8 95 1",
        "PLAN 5",
        "UPD 3 9 10 70 2",
        "PLAN 5",
        "RANK 2",
        "QUERY 8 95",
        "STATS",
        "DEL 1",
        "PLAN 5",
        "UNDO",
        "PLAN 5",
    ]))

    cases.append(("11_edge_empty", "boundary", "Blank and whitespace-only input", [
        "",
        "",
        "   ",
        "\t",
        "",
    ]))

    cases.append(("12_edge_thresholds", "boundary", "Exact equality on priorities, deadlines and ends", [
        "ADD 1 10 5 10 -",
        "ADD 2 10 5 9 -",
        "ADD 3 1 1 0 -",
        "ADD 4 1 100 1000000 -",
        "PLAN 0",
        "QUERY 1 0",
        "QUERY 100 1000000",
        "RANK 1",
        "RANK 512",
        "STATS",
    ]))

    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero and negative numeric guards", [
        "ADD 0 10 5 10 -",
        "ADD 1 0 5 10 -",
        "ADD 1 10 0 10 -",
        "ADD 1 10 101 10 -",
        "ADD 1 10 5 -1 -",
        "ADD -3 10 5 10 -",
        "ADD 1 100001 5 10 -",
        "ADD 1 10 5 1000001 -",
        "ADD 1 10 5 10 1",
        "QUERY 1 5 -2",
        "RANK 0",
        "PLAN -5",
        "ADD 2 10 5 10 -",
        "STATS",
    ]))

    cases.append(("14_edge_single_and_ties", "boundary", "Single task plus fully tied ranking", [
        "ADD 7 33 50 70 -",
        "STATS",
        "PLAN 0",
        "RANK 1",
        "ADD 8 33 50 70 -",
        "ADD 9 33 50 70 -",
        "RANK 3",
        "LIST",
        "DEL 7",
        "STATS",
    ]))

    cases.append(("15_cf_early_exits", "control_flow", "Guard clauses, lowercase commands and QUIT", [
        "add 1 10 5 100 -",
        "list",
        "ADD 2 10 5 100 1",
        "PLAN 0",
        "quit",
        "ADD 99 1 1 1 -",
        "LIST",
    ]))

    cases.append(("16_cf_loop_continue_break", "control_flow", "Long chain, cycle detection and recovery", [
        "ADD 1 5 5 500 -",
        "ADD 2 5 5 500 1",
        "ADD 3 5 5 500 2",
        "ADD 4 5 6 500 3",
        "ADD 5 5 7 500 4",
        "ADD 6 5 1 500 5",
        "ADD 7 5 10 500 6",
        "ADD 8 5 2 500 7",
        "PLAN 0",
        "ADD 20 5 5 500 21",
        "ADD 21 5 5 500 20",
        "PLAN 0",
        "DEL 21",
        "PLAN 0",
        "QUERY 5 500",
    ]))

    cases.append(("17_err_syntax_args", "error_handling", "Malformed arity and unknown commands, then recovery", [
        "ADD 1 2 3",
        "ADD 1 2 3 4 5 6",
        "RANK",
        "RANK 1 2",
        "QUERY 5",
        "STATS 1",
        "UNDO 1",
        "LIST 2",
        "FOO",
        "",
        "ADD 1 10 5 100 -",
        "LIST",
        "STATS",
    ]))

    cases.append(("18_err_domain_recovery", "error_handling", "Duplicate, missing and dependency errors followed by recovery", [
        "UNDO",
        "ADD 1 10 5 100 -",
        "ADD 1 20 6 100 -",
        "UPD 2 20 6 100 -",
        "DEL 2",
        "ADD 3 10 5 100 9",
        "ADD 3 10 5 100 1",
        "UPD 3 10 5 100 9",
        "UPD 3 10 5 100 1,1",
        "PLAN 0",
        "UNKNOWN 1",
        "QUERY 5 100",
        "RANK 5",
        "UNDO",
        "LIST",
    ]))

    rng = random.Random(2026)
    stress = []
    for i in range(1, 301):
        prio = rng.randint(1, 100)
        dur = rng.randint(1, 90)
        deadline = rng.randint(0, 4000)
        if i > 1 and rng.randint(0, 2) == 0:
            dep = rng.randint(max(1, i - 12), i - 1)
            deps = "%d" % dep
        else:
            deps = "-"
        stress.append("ADD %d %d %d %d %s" % (i, dur, prio, deadline, deps))
    for _ in range(120):
        tid = rng.randint(1, 320)
        stress.append("UPD %d %d %d %d -" % (tid, rng.randint(1, 90), rng.randint(1, 100), rng.randint(0, 4000)))
    for _ in range(70):
        stress.append("QUERY %d %d" % (rng.randint(0, 100), rng.randint(0, 4000)))
    for _ in range(40):
        stress.append("RANK %d" % rng.randint(1, 40))
    for _ in range(25):
        stress.append("PLAN %d" % rng.randint(0, 100))
    for _ in range(40):
        tid = rng.randint(1, 320)
        stress.append("DEL %d" % tid)
    for _ in range(25):
        stress.append("UNDO")
    for _ in range(20):
        stress.append("STATS")
    stress.append("LIST")
    cases.append(("19_stress_scale", "stress", "Seven hundred mixed commands over three hundred tasks", stress))

    churn = []
    for i in range(1, 61):
        churn.append("ADD %d %d %d %d -" % (i, rng.randint(1, 60), rng.randint(1, 100), rng.randint(0, 1000)))
    ids = list(range(1, 81))
    for step in range(600):
        pick = rng.randint(0, 9)
        tid = rng.choice(ids)
        if pick == 0:
            churn.append("ADD %d %d %d %d -" % (tid, rng.randint(1, 60), rng.randint(1, 100), rng.randint(0, 1000)))
        elif pick == 1:
            churn.append("UPD %d %d %d %d -" % (tid, rng.randint(1, 60), rng.randint(1, 100), rng.randint(0, 1000)))
        elif pick == 2:
            churn.append("DEL %d" % tid)
        elif pick == 3:
            churn.append("UNDO")
        elif pick == 4:
            churn.append("QUERY %d %d" % (rng.randint(0, 100), rng.randint(0, 1000)))
        elif pick == 5:
            churn.append("PLAN %d" % rng.randint(0, 50))
        elif pick == 6:
            churn.append("RANK %d" % rng.randint(1, 12))
        elif pick == 7:
            churn.append("STATS")
        elif pick == 8:
            churn.append("LIST")
        else:
            churn.append("DEL %d" % rng.choice(ids))
    churn.append("LIST")
    cases.append(("20_stress_adversarial_churn", "stress", "Interleaved churn across add/update/delete/undo", churn))
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p210_timeoptimizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, lines in cases:
        data = block(lines)
        with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(data)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(TARGET, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
