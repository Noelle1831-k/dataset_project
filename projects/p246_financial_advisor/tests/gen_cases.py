#!/usr/bin/env python3
"""Deterministic generator for the Financial Advisor semantic test suite.

Writes tests/cases/*.in plus tests/manifest.json with 20 cases covering all
six required tags. Fixed seed keeps every stress case byte-for-byte stable.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")

CASES = []


def add(cid, tag, desc, lines):
    """Register one case and return its accumulated command lines."""
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    CASES.append({"id": cid, "tag": tag, "desc": desc, "text": text})
    return text


def smoke_basic():
    return add("01_smoke_basic", "smoke", "Minimal init, add, advise and query flow.", [
        "INIT 100000 10",
        "ADDCLIENT 1 Alice 3 500000 900000",
        "ADVISE 1 2000 3000 4000 1000",
        "QUERY 1",
        "STATS",
        "STATE",
        "QUIT",
    ])


def smoke_workflow():
    return add("02_smoke_workflow", "smoke", "Two clients, ticks, ranking and state.", [
        "INIT 250000 20",
        "ADDCLIENT 1 Alpha 2 1200000 2000000",
        "ADDCLIENT 2 Beta 4 800000 1500000",
        "ADVISE 1 1000 3500 4500 1000",
        "ADVISE 2 500 2500 5000 2000",
        "STEP 3",
        "QUERY 1",
        "QUERY 2",
        "RANK 2",
        "STATS",
        "STATE",
    ])


def func_scoring():
    lines = ["INIT 50000 10"]
    lines.append("ADDCLIENT 1 Cautious 1 500000 700000")
    lines.append("ADDCLIENT 2 Balanced 3 500000 900000")
    lines.append("ADDCLIENT 3 Aggressive 5 500000 1200000")
    for risk, cid in ((1, 1), (3, 2), (5, 3)):
        lines.append("ADVISE %d 2500 2500 2500 2500" % cid)
        lines.append("ADVISE %d 0 1000 8000 1000" % cid)
        lines.append("ADVISE %d 9000 1000 0 0" % cid)
        lines.append("QUERY %d" % cid)
    lines.append("STATS")
    return add("03_func_scoring_matrix", "functional",
               "Risk bands swept against conservative, growth and cash plans.", lines)


def func_growth():
    lines = ["INIT 0 10", "ADDCLIENT 1 Grow 4 1000000 3000000",
             "ADVISE 1 500 1500 6000 2000", "STEP 1", "QUERY 1",
             "STEP 9", "QUERY 1", "STEP 40", "STATE", "STATS"]
    return add("04_func_tick_growth", "functional",
               "Compounding capital and fee accrual across tick batches.", lines)


def func_undo_advise():
    lines = ["INIT 10000 10", "ADDCLIENT 1 Uma 3 600000 1000000",
             "ADVISE 1 2500 2500 2500 2500", "QUERY 1",
             "ADVISE 1 0 0 10000 0", "QUERY 1",
             "UNDO", "QUERY 1", "UNDO", "QUERY 1", "UNDO", "UNDO", "STATE"]
    return add("05_func_undo_advise", "functional",
               "Repeated advise then undo restores allocation and score.", lines)


def func_undo_add():
    lines = ["INIT 0 5", "ADDCLIENT 1 Tmp 2 100 100", "ADDCLIENT 2 Keep 2 200 200",
             "UNDO", "LIST", "ADDCLIENT 1 New 4 300 400", "QUERY 1",
             "STATS", "UNDO", "UNDO", "STATE"]
    return add("06_func_undo_add_delete", "functional",
               "Undo removes an added client and a delete restores one.", lines)


def func_delete_list():
    lines = ["INIT 0 10"]
    lines.append("ADDCLIENT 1 A 1 100 200")
    lines.append("ADDCLIENT 2 B 2 200 300")
    lines.append("ADDCLIENT 3 C 3 300 400")
    lines.append("ADDCLIENT 4 D 4 400 500")
    lines.append("ADVISE 1 2500 2500 2500 2500")
    lines.append("ADVISE 2 1000 2000 6000 1000")
    lines.append("DELCLIENT 2")
    lines.append("LIST")
    lines.append("LIST 4")
    lines.append("LIST 2")
    lines.append("QUERY 2")
    lines.append("UNDO")
    lines.append("LIST 2")
    lines.append("STATS")
    return add("07_func_delete_and_list", "functional",
               "Deactivation hides clients from list/rank until undo.", lines)


def func_rank_ties():
    lines = ["INIT 0 10"]
    lines.append("ADDCLIENT 5 E 2 900000 1000000")
    lines.append("ADDCLIENT 2 B 2 900000 1000000")
    lines.append("ADDCLIENT 9 I 2 900000 1000000")
    for cid in (5, 2, 9):
        lines.append("ADVISE %d 2500 2500 2500 2500" % cid)
    lines.append("RANK 3")
    lines.append("ADDCLIENT 1 A 5 100 100")
    lines.append("ADVISE 1 0 0 5000 5000")
    lines.append("RANK 4")
    lines.append("RANK 2")
    lines.append("STATS")
    return add("08_func_rank_tiebreak", "functional",
               "Equal scores fall back to capital then ascending id.", lines)


def func_stats():
    lines = ["INIT 100 20"]
    lines.append("ADDCLIENT 1 S1 1 100000 200000")
    lines.append("ADDCLIENT 2 S2 2 200000 400000")
    lines.append("ADDCLIENT 3 S3 3 300000 600000")
    lines.append("ADDCLIENT 4 S4 4 400000 800000")
    for cid in (1, 2, 3, 4):
        lines.append("ADVISE %d 2500 2500 2500 2500" % cid)
    lines.append("STATS")
    lines.append("ADVISE 2 0 0 10000 0")
    lines.append("ADVISE 3 0 0 0 10000")
    lines.append("STATS")
    lines.append("DELCLIENT 4")
    lines.append("STATS")
    lines.append("RANK 3")
    return add("09_func_stats_aggregates", "functional",
               "Mean, median and outlier figures shift with plan changes.", lines)


def func_cross_state():
    lines = ["INIT 7000 4"]
    lines.append("ADDCLIENT 10 Cross 4 250000 500000")
    lines.append("ADVISE 10 1000 2000 5000 2000")
    lines.append("STEP 2")
    lines.append("ADDCLIENT 11 Second 3 400000 500000")
    lines.append("ADVISE 11 3000 3000 3000 1000")
    lines.append("STEP 5")
    lines.append("QUERY 10")
    lines.append("QUERY 11")
    lines.append("UNDO")
    lines.append("QUERY 11")
    lines.append("DELCLIENT 10")
    lines.append("STEP 3")
    lines.append("STATE")
    lines.append("STATS")
    return add("10_func_cross_command_state", "functional",
               "Interleaved commands keep capital, tick and history coherent.", lines)


def edge_empty():
    return add("11_edge_empty", "boundary", "Whitespace and blank lines only yield no output.", [
        "",
        "   ",
        "\t",
        "",
        "QUIT",
    ])


def edge_thresholds():
    lines = ["INIT 0 1", "ADDCLIENT 1 Edge 1 0 0",
             "ADVISE 1 10000 0 0 0", "ADVISE 1 0 10000 0 0",
             "ADVISE 1 0 0 10000 0", "ADVISE 1 0 0 0 10000",
             "ADVISE 1 2500 2500 2500 2500", "QUERY 1",
             "STEP 1", "STEP 100", "STATS"]
    return add("12_edge_thresholds", "boundary",
               "Exact 10000 sums, single-capacity world and zero capital.", lines)


def edge_extremes():
    lines = ["INIT 0 200", "ADDCLIENT -1 Neg 3 100 100",
             "ADDCLIENT 1 ZeroCap 1 0 5000",
             "ADDCLIENT 2 BigGoal 5 100 999999999",
             "ADVISE 1 2500 2500 2500 2500",
             "ADVISE 1 -100 5100 2500 2500",
             "ADVISE 1 0 0 0 0",
             "STEP 0", "STEP 1000", "QUERY 1", "STATS", "STATE"]
    return add("13_edge_zero_neg_extremes", "boundary",
               "Zero capital, negative tokens and maximum tick batch.", lines)


def edge_ties():
    lines = ["INIT 5000 5"]
    lines.append("ADDCLIENT 3 Gamma 3 700000 1000000")
    lines.append("ADDCLIENT 1 Alpha 3 700000 1000000")
    lines.append("ADDCLIENT 2 Beta 3 700000 1000000")
    for cid in (3, 1, 2):
        lines.append("ADVISE %d 2500 2500 2500 2500" % cid)
    lines.append("RANK 3")
    lines.append("STATS")
    lines.append("QUERY 2")
    return add("14_edge_single_and_ties", "boundary",
               "Three identical clients must rank by ascending id.", lines)


def cf_early_exits():
    lines = ["INIT -5 2", "INIT 5 0", "INIT 5 201", "INIT 5 2",
             "ADDCLIENT 1 First 2 1000 2000",
             "ADDCLIENT 1 Dupe 2 1000 2000",
             "ADDCLIENT 2 Second 2 1000 2000",
             "ADDCLIENT 3 Third 2 1000 2000",
             "UNDO", "QUIT"]
    return add("15_cf_early_exits", "control_flow",
               "Guard clauses reject bad init and capacity before recovery.", lines)


def cf_loops():
    lines = ["INIT 1000 6"]
    lines.append("ADDCLIENT 1 L1 1 10000 20000")
    lines.append("ADDCLIENT 2 L2 3 20000 60000")
    lines.append("ADDCLIENT 3 L3 5 30000 90000")
    lines.append("ADVISE 1 2500 2500 2500 2500")
    lines.append("ADVISE 2 1000 2000 6000 1000")
    lines.append("ADVISE 3 0 1000 8000 1000")
    for _ in range(6):
        lines.append("STEP 2")
        lines.append("LIST 1")
        lines.append("LIST 5")
        lines.append("STATS")
    lines.append("DELCLIENT 3")
    lines.append("STEP 4")
    lines.append("RANK 5")
    lines.append("STATE")
    return add("16_cf_loop_continue_break", "control_flow",
               "Tick loops skip inactive clients and filters continue past misses.", lines)


def err_syntax_args():
    lines = ["INIT 1 2 3", "ADDCLIENT 1", "ADVISE 1 1 2 3",
             "QUERY", "RANK", "LIST 1 2", "STEP", "DELCLIENT",
             "STEP one", "ADDCLIENT 1 A 9 100 100",
             "FOO bar", "STATE extra", "INIT 100 5",
             "ADDCLIENT 1 A 3 100 100", "QUERY 1", "STATS"]
    return add("17_err_syntax_args", "error_handling",
               "Arity and syntax faults followed by a working recovery.", lines)


def err_domain():
    lines = ["INIT 0 2", "ADDCLIENT 0 Z 3 100 100",
             "ADDCLIENT 1 Bad Name 3 100 100",
             "ADDCLIENT 1 Ok 3 100 100",
             "ADVISE 2 2500 2500 2500 2500",
             "ADVISE 1 5000 5000 0 0",
             "ADVISE 1 0 0 0 10000",
             "ADVISE 1 2500 2500 2500 2500",
             "ADDCLIENT 2 Two 3 100 100",
             "DELCLIENT 2",
             "ADVISE 2 1000 1000 4000 4000",
             "QUERY 1", "UNDO", "QUERY 1", "STATS"]
    return add("18_err_domain_recovery", "error_handling",
               "Domain faults (dup, inactive, sum) recover on valid input.", lines)


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 100000 200"]
    ids = list(range(1, 41))
    for cid in ids:
        risk = (cid - 1) % 5 + 1
        cap = 100000 + cid * 25000
        goal = cap * 2 + cid * 1000
        lines.append("ADDCLIENT %d C%d %d %d %d" % (cid, cid, risk, cap, goal))
    for cid in ids:
        a = rng.randint(0, 4000)
        b = rng.randint(0, 10000 - a)
        c = rng.randint(0, 10000 - a - b)
        d = 10000 - a - b - c
        lines.append("ADVISE %d %d %d %d %d" % (cid, a, b, c, d))
    for _ in range(150):
        lines.append("STEP %d" % rng.randint(1, 5))
    for _ in range(80):
        lines.append("QUERY %d" % rng.choice(ids))
    for _ in range(60):
        lines.append("LIST %d" % rng.randint(1, 5))
    for _ in range(50):
        lines.append("RANK %d" % rng.randint(1, 10))
    for _ in range(50):
        lines.append("STATS")
    for _ in range(50):
        lines.append("STATE")
    for _ in range(30):
        lines.append("UNDO")
    for cid in ids[:20]:
        lines.append("DELCLIENT %d" % cid)
    for cid in ids[:10]:
        lines.append("QUERY %d" % cid)
    lines.append("QUIT")
    assert 500 <= len(lines) <= 800, len(lines)
    return add("19_stress_scale", "stress",
               "581 deterministic commands over 40 clients and 150 tick batches.", lines)


def stress_churn():
    rng = random.Random(777)
    lines = ["INIT 5000 50"]
    live = list(range(1, 21))
    for cid in live:
        lines.append("ADDCLIENT %d H%d %d %d %d" % (
            cid, cid, (cid % 5) + 1, 50000 + cid * 1000, 200000 + cid * 2000))
    rounds = 0
    while rounds < 120:
        rounds += 1
        cid = rng.choice(live)
        mode = rounds % 4
        if mode == 0:
            lines.append("ADDCLIENT %d H%d %d %d %d" % (
                cid, cid, (cid % 5) + 1, 100000, 250000))
            lines.append("UNDO")
        elif mode == 1:
            lines.append("ADVISE %d 2000 3000 4000 1000" % cid)
            lines.append("STEP %d" % rng.randint(1, 3))
            lines.append("QUERY %d" % cid)
        elif mode == 2:
            lines.append("DELCLIENT %d" % cid)
            lines.append("LIST")
            lines.append("UNDO")
        else:
            lines.append("ADVISE %d 500 2500 6000 1000" % cid)
            lines.append("RANK 5")
            lines.append("STATS")
        lines.append("STEP 1")
        if rounds % 5 == 0:
            lines.append("STATE")
            lines.append("LIST %d" % (rounds % 5 + 1))
    lines.append("QUIT")
    assert 450 <= len(lines) <= 750, len(lines)
    return add("20_stress_adversarial_churn", "stress",
               "Interleaved add/advise/del/undo/rank churn across 120 rounds.", lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_basic()
    smoke_workflow()
    func_scoring()
    func_growth()
    func_undo_advise()
    func_undo_add()
    func_delete_list()
    func_rank_ties()
    func_stats()
    func_cross_state()
    edge_empty()
    edge_thresholds()
    edge_extremes()
    edge_ties()
    cf_early_exits()
    cf_loops()
    err_syntax_args()
    err_domain()
    stress_scale()
    stress_churn()
    if len(CASES) < 20 or len(CASES) > 24:
        raise SystemExit("case count out of range: %d" % len(CASES))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p246_financial_advisor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in CASES:
        cid = entry["id"]
        in_name = cid + ".in"
        out_name = cid + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as fh:
            fh.write(entry["text"])
        manifest["cases"].append({
            "id": cid,
            "tag": entry["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["desc"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2, sort_keys=True)
        fh.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
