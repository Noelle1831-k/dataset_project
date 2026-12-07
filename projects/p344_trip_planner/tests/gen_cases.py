#!/usr/bin/env python3
"""Generate the deterministic semantic-preservation case set."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
MANIFEST = HERE / "manifest.json"
RNG = random.Random(2026)


def body(lines):
    if isinstance(lines, str):
        return lines
    return "\n".join(lines) + "\n"


def add(cases, cid, tag, lines, description):
    text = body(lines)
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def route(rid, origin, dest, distance, minutes, cost, traffic):
    return "ADD %d %s %s %d %d %d %d" % (
        rid, origin, dest, distance, minutes, cost, traffic)


def stress_scale(cases):
    lines = []
    for rid in range(1, 37):
        origin = RNG.choice(["A", "B", "C", "D"])
        dest = RNG.choice(["A", "B", "C", "D"])
        while dest == origin:
            dest = RNG.choice(["A", "B", "C", "D"])
        lines.append(route(rid, origin, dest, RNG.randint(2, 900),
                           RNG.randint(3, 400), RNG.randint(0, 5000),
                           RNG.randint(0, 100)))
    cities = ["A", "B", "C", "D"]
    modes = ["short", "cheap", "calm"]
    fields = ["distance", "minutes", "cost", "traffic"]
    for _ in range(524):
        op = RNG.randrange(10)
        rid = RNG.randint(1, 42)
        if op == 0:
            lines.append(route(rid, RNG.choice(cities), RNG.choice(cities),
                               RNG.randint(1, 500), RNG.randint(1, 300),
                               RNG.randint(0, 3000), RNG.randint(0, 100)))
        elif op <= 3:
            field = fields[RNG.randrange(4)]
            if field == "distance":
                value = RNG.randint(1, 10000)
            elif field == "minutes":
                value = RNG.randint(1, 100000)
            elif field == "cost":
                value = RNG.randint(0, 10000000)
            else:
                value = RNG.randint(0, 100)
            lines.append("UPDATE %d %s %d" % (rid, field, value))
        elif op == 4:
            lines.append("DEL %d" % rid)
        elif op == 5:
            lines.append("UNDO")
        elif op == 6:
            lines.append("LIST %s %s" % (RNG.choice(cities), RNG.choice(cities)))
        elif op == 7:
            lines.append("PLAN %s %s %s" % (
                RNG.choice(cities), RNG.choice(cities),
                modes[RNG.randrange(3)]))
        elif op == 8:
            lines.append("RANK %d %s" % (RNG.randint(1, 8),
                                          modes[RNG.randrange(3)]))
        else:
            lines.append("STATS")
    add(cases, "21_stress_scale", "stress", lines,
        "560 deterministic mixed-scale operations on a cyclic directed graph")


def stress_churn(cases):
    lines = []
    for rid in range(100, 112):
        lines.append(route(rid, ["A", "B", "C"][rid % 3],
                           ["B", "C", "A"][rid % 3], rid, rid * 2,
                           rid * 10, rid % 101))
    fields = ["distance", "minutes", "cost", "traffic"]
    for step in range(288):
        rid = 100 + RNG.randint(0, 15)
        kind = RNG.randrange(8)
        if kind == 0:
            lines.append(route(rid, "A", "C", RNG.randint(2, 100),
                               RNG.randint(3, 100), RNG.randint(0, 900),
                               RNG.randint(0, 100)))
        elif kind == 1:
            field = fields[RNG.randrange(4)]
            value = RNG.randint(0, 1000)
            if field in ("distance", "minutes") and value == 0:
                value = 1
            lines.append("UPDATE %d %s %d" % (rid, field, value))
        elif kind == 2:
            lines.append("DEL %d" % rid)
        elif kind == 3:
            lines.append("UNDO")
        elif kind == 4:
            lines.append("LIST A B")
        elif kind == 5:
            lines.append("PLAN A C short")
        elif kind == 6:
            lines.append("RANK 5 calm")
        else:
            lines.append("STATS")
    add(cases, "22_stress_adversarial_churn", "stress", lines,
        "300-step adversarial churn of add/update/del/undo/query/statistics")


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    add(cases, "01_smoke_basic", "smoke", [
        route(1, "A", "B", 10, 20, 300, 5),
        route(2, "B", "C", 5, 10, 100, 0),
        "LIST A B", "STATS", "QUIT",
    ], "basic add, list and statistics")
    add(cases, "02_smoke_workflow", "smoke", [
        route(10, "HUB", "X", 100, 60, 500, 20),
        route(11, "X", "Y", 50, 30, 200, 10),
        "UPDATE 11 traffic 0", "PLAN HUB Y short",
        "RANK 3 cheap", "UNDO", "STATS", "QUIT",
    ], "update, plan, rank and undo workflow")

    add(cases, "03_func_add_list", "functional", [
        route(1, "A", "B", 10, 20, 300, 5),
        route(2, "A", "C", 30, 40, 700, 20),
        route(3, "A", "B", 12, 25, 310, 0),
        route(4, "B", "A", 9, 18, 280, 30),
        "LIST A B", "LIST A C", "LIST B A", "LIST C Z",
    ], "indexed exact-origin/destination listing")
    add(cases, "04_func_update_fields", "functional", [
        route(7, "A", "B", 40, 50, 900, 30),
        "UPDATE 7 distance 42", "UPDATE 7 minutes 45",
        "UPDATE 7 cost 800", "UPDATE 7 traffic 5",
        "LIST A B", "RANK 3 short", "STATS", "QUIT",
    ], "all four update fields reflected in later queries")
    add(cases, "05_func_del", "functional", [
        route(21, "A", "B", 10, 10, 100, 0),
        route(22, "A", "C", 20, 20, 200, 10),
        route(23, "B", "C", 30, 30, 300, 20),
        "DEL 22", "LIST A C", "PLAN A C short",
        "RANK 5 cheap", "STATS",
    ], "delete removes route from list, path and rank")
    add(cases, "06_func_undo_chain", "functional", [
        route(31, "A", "B", 10, 10, 100, 0),
        "UPDATE 31 minutes 25",
        "DEL 31",
        "UNDO", "LIST A B",
        "UNDO", "LIST A B",
        "UNDO", "STATS", "UNDO",
    ], "stacked inverse replay for update, delete and add")
    add(cases, "07_func_plan_short", "functional", [
        route(1, "A", "B", 10, 20, 100, 0),
        route(2, "B", "D", 10, 30, 100, 20),
        route(3, "A", "C", 20, 10, 500, 80),
        route(4, "C", "D", 5, 40, 50, 0),
        route(5, "A", "D", 60, 70, 600, 10),
        "PLAN A D short", "PLAN D A short", "PLAN A D cheap",
    ], "congestion-aware shortest path and directedness")
    add(cases, "08_func_plan_ties", "functional", [
        route(1, "A", "B", 10, 20, 100, 0),
        route(2, "B", "D", 10, 20, 100, 0),
        route(3, "A", "C", 10, 20, 500, 0),
        route(4, "C", "D", 10, 20, 500, 0),
        route(5, "A", "D", 40, 60, 900, 0),
        "PLAN A D short", "PLAN A D cheap", "PLAN A D calm",
    ], "equal-weight paths resolved by hops and route-id sequence")
    add(cases, "09_func_rank_modes", "functional", [
        route(1, "A", "B", 10, 20, 100, 0),
        route(2, "C", "D", 10, 20, 100, 0),
        route(3, "E", "F", 10, 30, 50, 40),
        "RANK 10 short", "RANK 2 cheap", "RANK 9 calm",
    ], "ranking scores, top-k limits and deterministic id ties")
    add(cases, "10_func_cross_state", "functional", [
        route(41, "A", "B", 10, 20, 100, 0),
        route(42, "B", "C", 10, 20, 100, 0),
        route(43, "A", "C", 40, 80, 500, 90),
        "UPDATE 42 traffic 70", "DEL 41", "UNDO", "UNDO",
        "PLAN A C short", "UPDATE 43 cost 1", "RANK 3 cheap",
        "UNDO", "STATS",
    ], "cross-command state after undo and ranking")

    add(cases, "11_edge_empty", "boundary", "   \n\n\t\n",
        "empty and whitespace-only stdin")
    add(cases, "12_edge_thresholds", "boundary", [
        route(1, "A", "B", 1, 1, 0, 0),
        route(2, "C", "D", 10000, 100000, 10000000, 100),
        "UPDATE 1 traffic 100", "UPDATE 2 cost 0",
        "UPDATE 2 distance 10001", "UPDATE 1 minutes 0",
        "ADD 1 A B 1 1 0 0", "STATS",
    ], "inclusive minima/maxima and one-step range violations")
    add(cases, "13_edge_zero_neg_extremes", "boundary", [
        "ADD -1 A B 1 1 0 0",
        "UPDATE 1 cost -5",
        "ADD 3 A B 10 20 -1 0",
        "ADD 4 A B 10 20 0 101",
        "STATS", "RANK 0 short", "RANK 201 short", "QUIT",
    ], "negative identifiers/values, zero limits and invalid k")
    add(cases, "14_edge_single_and_ties", "boundary", [
        route(8, "X", "Y", 3, 7, 0, 0),
        "LIST X Y", "PLAN X Y short", "RANK 1 short",
        "RANK 5 calm", "STATS", "DEL 8", "STATS", "UNDO",
    ], "single-route path, ties, empty-store statistics and undo")
    add(cases, "15_edge_same_no_path", "boundary", [
        route(1, "A", "B", 5, 5, 50, 0),
        route(2, "C", "D", 5, 5, 50, 0),
        "PLAN A A short", "PLAN A D short", "PLAN C D cheap",
        "LIST A Z", "LIST Z A", "STATS",
    ], "same-city guard, disconnected components and empty filters")

    add(cases, "16_cf_early_exits", "control_flow", [
        "STATS", "RANK 2 short", "", "STATS",
        "UPDATE 99 traffic 1", "ADD 1 A B 5 6 10 0",
        "PLAN A B calm", "UNDO", "STATS",
        "BOGUS A B", "QUIT", "ADD 2 B C 1 1 1 0", "STATS",
    ], "guard clauses, blank-line continue and QUIT break")
    add(cases, "17_cf_loop_continue_break", "control_flow", [
        route(1, "A", "B", 10, 10, 100, 0),
        "UPDATE 1 traffic 100", "UPDATE 1 traffic 0",
        "UPDATE 1 traffic 50", "LIST A B", "PLAN A B short",
        "DEL 1", "UNDO", "DEL 1", "UNDO",
        "LIST A B", "LIST A B", "STATS", "QUIT",
    ], "repeated alternating transitions and loop-drain queries")

    add(cases, "18_err_syntax_args", "error_handling", [
        "ADD 1 A B 10 20 100",
        "ADD 1 A B 10 20 100 0 extra",
        "UPDATE 1",
        "UPDATE x minutes 3",
        "DEL",
        "LIST A",
        "PLAN A B",
        "STATS now",
        "UNDO now",
        "ADD 1 A B 10 20 100 0",
        "STATS",
    ], "arity and malformed-token failures followed by recovery")
    add(cases, "19_err_domain_recovery", "error_handling", [
        route(1, "A", "B", 10, 20, 100, 0),
        "UPDATE 1 distance 0",
        "UPDATE 1 minutes 100001",
        "UPDATE 1 cost 10000001",
        "UPDATE 1 traffic 101",
        "UPDATE 1 nope 4",
        "UPDATE 2 minutes 5",
        "DEL 2",
        "RANK 2 bogus",
        "PLAN A B fast",
        "STATS", "RANK 1 short",
    ], "range, field, not-found and mode errors with valid recovery")
    add(cases, "20_err_codes_and_state", "error_handling", [
        "UNDO", "ADD 5 A B 4 4 40 0",
        "ADD 5 A B 4 4 40 0", "PLAN A A short",
        "PLAN A C short", "UPDATE 5 cost 0",
        "UNDO", "LIST A B", "UNDO", "LIST A B",
        "STATS", "ADD 6 C D 2 3 12 5",
    ], "empty history, duplicate id, no path and undo interleavings")

    stress_scale(cases)
    stress_churn(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p344_trip_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
