"""Deterministic generator for the board-game strategy tracker suite.

Writes tests/cases/*.in plus tests/manifest.json. Oracle outputs are produced
afterwards by `smoke_runner.py --record-oracle`.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TASK_ID = "p415_board_game_strategy_tracker"
CASES = []


def add_case(cid, tag, lines, description, timeout_ms=2000):
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
        "lines": lines,
    })


def basic_cases():
    add_case("01_smoke_basic", "smoke", [
        "INIT SoloRun 500 20",
        "ADD P1 flank 40 12",
        "ADD P2 hold 25 6",
        "STATS",
        "TOP 2 points",
        "QUIT",
    ], "Minimal session: init, two plays, stats and a ranking.")

    add_case("02_smoke_workflow", "smoke", [
        "INIT Campaign 600 30",
        "ADD W1 rush 55 30",
        "ADD W2 defend 20 4",
        "UPD W2 45 8",
        "DEL W1",
        "QUERY -100 100 40",
        "TOP 2 score",
        "STATS",
        "QUIT",
    ], "Full CRUD workflow across every command family.")


def functional_cases():
    add_case("03_func_add_basic", "functional", [
        "init Arena_7 120 30",
        "ADD A1 flank 55 20",
        "ADD A2 hold 30 5",
        "ADD A3 push 75 40",
        "STATS",
        "QUERY 30 80 40",
    ], "Lower-case INIT plus three registrations and a range scan.")

    add_case("04_func_update_semantics", "functional", [
        "INIT Arena 400 40",
        "ADD A1 flank 55 20",
        "ADD A2 hold 30 5",
        "UPD A1 90 35",
        "UPD A2 -10 50",
        "STATS",
        "TOP 3 score",
        "STATS",
    ], "Updates move points and risk; analytics must follow twice.")

    add_case("05_func_delete_then_query", "functional", [
        "INIT Board 300 25",
        "ADD A1 alpha 10 10",
        "ADD A2 beta 20 20",
        "ADD A3 gamma 30 30",
        "DEL A2",
        "QUERY -100 100 100",
        "TOP 2 points",
        "STATS",
        "DEL A3",
        "STATS",
        "QUERY 0 100 100",
    ], "Deletion removes a play from query, ranking and aggregates.")

    add_case("06_func_undo_add", "functional", [
        "INIT Trace 300 25",
        "ADD A1 alpha 10 10",
        "ADD A2 beta 20 20",
        "UNDO 1",
        "STATS",
        "ADD A3 gamma 30 30",
        "UNDO 2",
        "STATS",
        "UNDO 1",
    ], "Undo of registrations, including an exhausted history.")

    add_case("07_func_undo_update_delete", "functional", [
        "INIT Restore 300 25",
        "ADD A1 alpha 10 10",
        "ADD A2 beta 20 20",
        "UPD A1 50 5",
        "DEL A2",
        "STATS",
        "UNDO 1",
        "STATS",
        "UNDO 1",
        "STATS",
        "UNDO 1",
        "STATS",
    ], "Inverse replay for delete then update, one step at a time.")

    add_case("08_func_ranking_modes", "functional", [
        "INIT Rank 500 50",
        "ADD P9 alpha 40 10",
        "ADD P1 beta 40 10",
        "ADD P5 gamma 60 25",
        "ADD P3 delta 60 25",
        "ADD P2 eps -5 1",
        "TOP 5 points",
        "TOP 5 score",
        "TOP 5 risk",
        "TOP 2 risk",
    ], "Three ranking modes over identical primary keys.")

    add_case("09_func_query_filters", "functional", [
        "INIT Scan 100 10",
        "ADD A1 a -40 3",
        "ADD A2 b -5 90",
        "ADD A3 c 0 0",
        "ADD A4 d 25 55",
        "ADD A5 e 80 100",
        "QUERY -40 25 55",
        "QUERY 0 1000 0",
        "QUERY 10 5 100",
        "QUERY -50 100 100",
        "QUERY 1000 2000 100",
    ], "Overlapping windows, inverted window and empty window.")

    add_case("10_func_tie_break_order", "functional", [
        "INIT Ties 200 30",
        "ADD t3 c 20 10",
        "ADD t1 a 20 10",
        "ADD t2 b 20 10",
        "ADD t0 d 20 10",
        "TOP 4 points",
        "TOP 4 score",
        "UPD t1 20 40",
        "TOP 4 score",
    ], "Four equal metrics force the turn-then-id tie-break.")

    add_case("21_func_deep_undo_chain", "functional", [
        "INIT Deep 600 40",
        "ADD D1 a 10 1",
        "ADD D2 b 20 2",
        "ADD D3 c 30 3",
        "ADD D4 d 40 4",
        "UPD D1 11 1",
        "UPD D2 22 2",
        "DEL D3",
        "UNDO 9",
        "STATS",
        "UNDO 3",
        "STATS",
        "TOP 4 score",
        "UNDO 4",
        "STATS",
    ], "Multi-step rewind past the recorded depth then partial rewind.")


def boundary_cases():
    add_case("11_edge_empty", "boundary", ["", "   ", "\t", ""],
             "Whitespace-only stdin must produce no output at all.")

    add_case("12_edge_thresholds", "boundary", [
        "INIT Edge 0 1",
        "ADD A1 a 100000 1000",
        "ADD A2 b -100000 0",
        "STATS",
        "TOP 1000 points",
        "QUERY -100000 100000 1000",
        "ADD A3 c 100001 0",
        "ADD A4 d 0 1001",
        "ADD A5 e 2 -1",
        "UPD A1 100001 0",
        "UNDO 1",
        "STATS",
    ], "Exact inclusive bounds plus one unit beyond each limit.")

    add_case("13_edge_zero_neg_extremes", "boundary", [
        "INIT Neg 100 12",
        "ADD n1 a -7 3",
        "ADD n2 b -8 4",
        "ADD n3 c -12 5",
        "STATS",
        "ADD n4 d 0 0",
        "STATS",
        "QUERY -12 -7 5",
        "TOP 4 points",
        "TOP 4 score",
    ], "Negative sums exercise truncating mean and median division.")

    add_case("14_edge_single_and_ties", "boundary", [
        "INIT One 50 5",
        "ADD s1 solo 33 7",
        "STATS",
        "TOP 1 points",
        "UNDO 1",
        "STATS",
        "ADD s2 duo 33 7",
        "ADD s3 trio 34 7",
        "TOP 2 score",
        "TOP 3 risk",
    ], "Single play, empty session, then even-count median and ties.")

    add_case("22_edge_case_folding", "boundary", [
        "InIt Fold 80 6",
        "aDd F1 Alpha 9 2",
        "UpD f1 12 3",
        "UpD F1 12 3",
        "ToP 2 ScOrE",
        "QuErY -5 20 5",
        "sTaTs",
        "qUiT",
        "ADD F2 dropped 1 1",
    ], "Commands fold case; identifiers stay case-sensitive.")


def control_flow_cases():
    add_case("15_cf_early_exits", "control_flow", [
        "INIT Exit 100 9",
        "ADD E1 a 5 1",
        "QUIT",
        "ADD E2 b 6 1",
        "STATS",
    ], "QUIT stops the loop immediately, later lines are never read.")

    add_case("16_cf_loop_continue_break", "control_flow", [
        "INIT  Mix_1   100   10",
        "   ADD   m1   first   15   2",
        "",
        "\tadd m2 second -3 9",
        "ADD M3 third 40 0",
        "    ",
        "Stats",
        "top 2 points",
        "query -10 50 9",
        "   QUIT   ",
    ], "Blank and whitespace-only lines are skipped, tabs tokenise.")


def error_cases():
    add_case("17_err_syntax_args", "error_handling", [
        "ADD X1 x 5 1",
        "STATS",
        "INIT",
        "INIT a",
        "INIT ab 100",
        "INIT abc 1x0 10",
        "INIT bad!name# 100 10",
        "INIT ok 100 10",
        "ADD",
        "ADD e1",
        "ADD e2 only 5",
        "ADD e3 only 5 1x",
        "ADD e4 5 1",
        "UPD",
        "UPD e1",
        "UPD e1 5",
        "DEL",
        "DEL missing",
        "UNDO",
        "UNDO abc",
        "UNDO 0",
        "UNDO -3",
        "TOP 0 points",
        "TOP 3 bogus",
        "QUERY 0 10",
        "QUERY a b c",
    ], "Every arity, token and numeric rejection code in one stream.")

    add_case("18_err_domain_recovery", "error_handling", [
        "INIT Board 250 15",
        "ADD P1 open 12 4",
        "ADD P1 open2 13 5",
        "ADD P2 mid 30 9",
        "UPD P9 40 1",
        "DEL P9",
        "UNDO 5",
        "STATS",
        "UPD P2 0 0",
        "DEL P1",
        "STATS",
        "UNDO 2",
        "STATS",
        "ADD P3 late 44 11",
        "TOP 3 score",
        "QUERY -5 60 20",
    ], "Duplicate, missing and over-deep undo errors, then clean recovery.")


def stress_cases():
    rng = random.Random(2026)
    lines = ["INIT Stress 900000 60000"]
    ids = []
    for i in range(500):
        pid = "S%03d" % i
        lines.append("ADD %s mv%d %d %d" % (
            pid, i % 17, rng.randint(-1000, 1000), rng.randint(0, 60)))
        ids.append(pid)
    for _ in range(100):
        pid = ids[rng.randrange(0, 500)]
        lines.append("UPD %s %d %d" % (
            pid, rng.randint(-1000, 1000), rng.randint(0, 60)))
    modes = ("points", "score", "risk")
    for i in range(50):
        low = rng.randint(-1000, 0)
        high = rng.randint(1, 1000)
        lines.append("QUERY %d %d %d" % (low, high, rng.randint(0, 60)))
    for i in range(40):
        lines.append("TOP %d %s" % (rng.randint(1, 20), modes[i % 3]))
    for _ in range(10):
        lines.append("STATS")
    lines.append("QUIT")
    add_case("19_stress_scale", "stress", lines,
             "702 commands: 500 registrations, 100 updates and mixed reads.",
             timeout_ms=2000)

    rng2 = random.Random(2027)
    churn = ["INIT Churn 400000 50000"]
    live = []
    modes = ("points", "score", "risk")
    next_id = 0
    for _ in range(240):
        roll = rng2.random()
        if roll < 0.30 or not live:
            pid = "C%04d" % next_id
            next_id += 1
            churn.append("ADD %s ch%d %d %d" % (
                pid, next_id % 23, rng2.randint(-500, 500),
                rng2.randint(0, 80)))
            live.append(pid)
        elif roll < 0.50:
            pid = live[rng2.randrange(len(live))]
            churn.append("UPD %s %d %d" % (
                pid, rng2.randint(-500, 500), rng2.randint(0, 80)))
        elif roll < 0.65:
            pid = live.pop(rng2.randrange(len(live)))
            churn.append("DEL " + pid)
        elif roll < 0.80:
            churn.append("UNDO %d" % rng2.randint(1, 3))
        elif roll < 0.90:
            churn.append("QUERY %d %d %d" % (
                rng2.randint(-500, 0), rng2.randint(1, 500),
                rng2.randint(0, 80)))
        else:
            churn.append("TOP %d %s" % (
                rng2.randint(1, 10), modes[rng2.randrange(3)]))
    churn.append("STATS")
    churn.append("TOP 5 score")
    churn.append("QUIT")
    add_case("20_stress_adversarial_churn", "stress", churn,
             "Interleaved add/update/delete/undo/read churn against live ids.",
             timeout_ms=2000)


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    basic_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    seen = set()
    for case in CASES:
        if case["id"] in seen:
            raise SystemExit("duplicate case id: " + case["id"])
        seen.add(case["id"])
        body = "\n".join(case["lines"])
        if body:
            body += "\n"
        path = os.path.join(HERE, case["in_file"])
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
    manifest_cases = []
    for case in CASES:
        entry = dict(case)
        del entry["lines"]
        manifest_cases.append(entry)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
