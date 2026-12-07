#!/usr/bin/env python3
"""Deterministic generator for the SportsStats semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
TIMEOUT_MS = 2000


def render(rows):
    return "\n".join(rows) + "\n"


def stress_scale():
    rng = random.Random(2026)
    rows = ["INIT"]
    for pid in range(1, 61):
        rows.append("ADD %d P%d t%d r%d" % (pid, pid, pid % 5, pid % 3))
    for pid in range(1, 61):
        for mid in range(1, 9):
            points = rng.randint(0, 40)
            minutes = rng.randint(0, 48)
            assists = rng.randint(0, 12)
            rows.append("RECORD %d %d %d %d %d" % (pid, 100 + mid, points, minutes, assists))
    rows.append("LIST")
    rows.append("RANK points 10")
    rows.append("STATS")
    for pid in range(4, 61, 4):
        rows.append("DEL %d" % pid)
    rows.append("LIST")
    rows.append("STATS")
    for _ in range(8):
        rows.append("UNDO")
    rows.append("LIST")
    rows.append("SHOW 4")
    rows.append("RANK eff 12")
    rows.append("STATS t1")
    rows.append("QUIT")
    return rows


def stress_churn():
    rng = random.Random(2026)
    rows = ["INIT"]
    for _ in range(500):
        pick = rng.randint(0, 9)
        pid = rng.randint(1, 60)
        if pick < 3:
            rows.append("ADD %d Q%d t%d r%d" % (pid, pid, pid % 4, pid % 3))
        elif pick < 6:
            mid = rng.randint(1, 12)
            rows.append("RECORD %d %d %d %d %d" % (
                pid, mid, rng.randint(0, 30), rng.randint(0, 40), rng.randint(0, 10)))
        elif pick == 6:
            rows.append("DEL %d" % pid)
        elif pick == 7:
            rows.append("UNDO")
        elif pick == 8:
            rows.append("SHOW %d" % pid)
        else:
            rows.append("RANK eff %d" % rng.randint(1, 8))
    rows.append("LIST")
    rows.append("STATS")
    rows.append("QUIT")
    return rows


def capacity_case():
    rows = ["INIT"]
    for pid in range(1, 101):
        rows.append("ADD %d C%d t%d r%d" % (pid, pid, pid % 7, pid % 2))
    rows.append("ADD 101 Overflow t0 r0")
    rows.append("LIST")
    rows.append("DEL 50")
    rows.append("ADD 101 Late t1 r1")
    rows.append("RECORD 1 1 5 5 5")
    rows.append("STATS")
    rows.append("UNDO")
    rows.append("LIST")
    rows.append("QUIT")
    return rows


def control_flow_case():
    rows = ["INIT", "ADD 1 A red g", "ADD 2 B blue c"]
    for i in range(1, 13):
        if i % 3 == 0:
            rows.append("RECORD 1 %d -1 10 2" % i)
        else:
            rows.append("RECORD 1 %d %d %d %d" % (i, i * 3, i * 4, i % 5))
    for i in range(13, 19):
        if i % 2 == 0:
            rows.append("RECORD 2 %d %d %d %d" % (i, i, i, i))
        else:
            rows.append("SHOW 2")
    rows.append("SHOW 1")
    rows.append("STATS")
    rows.append("RANK points 2")
    rows.append("QUIT")
    return rows


CASES = [
    ("01_smoke_basic", "smoke", [
        "INIT", "ADD 1 Alice red guard", "ADD 2 Bob blue center",
        "RECORD 1 100 25 30 5", "SHOW 1", "LIST", "RANK points 2", "STATS", "QUIT",
    ], "Basic add, record, show and aggregate over two players."),
    ("02_smoke_workflow", "smoke", [
        "INIT", "ADD 3 Carol green forward", "RECORD 3 200 18 40 7",
        "RECORD 3 201 22 35 4", "ADD 4 Dave green guard", "RECORD 4 200 30 38 9",
        "SHOW 3", "LIST green", "RANK eff 3", "STATS green", "DEL 4", "LIST",
        "UNDO", "SHOW 4", "QUIT",
    ], "Multi-command workflow including delete followed by undo restore."),
    ("03_func_add_duplicate", "functional", [
        "INIT", "ADD 1 Alice red guard", "ADD 1 Alice red guard",
        "ADD 2 Bob red center", "LIST", "ADD 2 Bobby blue guard", "SHOW 2", "QUIT",
    ], "Duplicate ids rejected while a second distinct id is accepted."),
    ("04_func_record_replace", "functional", [
        "INIT", "ADD 1 Alice red guard", "RECORD 1 100 10 20 3",
        "RECORD 1 100 22 28 6", "RECORD 1 101 5 12 1", "SHOW 1", "STATS",
        "RANK points 5", "QUIT",
    ], "Same player and match replaces the prior stat line."),
    ("05_func_delete_cascade", "functional", [
        "INIT", "ADD 1 Alice red guard", "ADD 2 Bob blue center",
        "RECORD 1 100 30 40 4", "RECORD 2 100 12 25 2", "DEL 2", "LIST",
        "SHOW 2", "STATS", "UNDO", "SHOW 2", "STATS", "QUIT",
    ], "Deleting a player removes their records and undo restores both."),
    ("06_func_undo_chain", "functional", [
        "INIT", "ADD 1 A red g", "ADD 2 B blue c", "RECORD 1 10 5 10 1",
        "RECORD 2 10 7 12 2", "DEL 1", "LIST", "UNDO", "UNDO", "UNDO",
        "UNDO", "UNDO", "LIST", "SHOW 1", "QUIT",
    ], "Five chained undos walk the state back to empty."),
    ("07_func_rank_ties", "functional", [
        "INIT", "ADD 4 D teamX f", "ADD 2 B teamX c", "ADD 9 I teamY g",
        "ADD 1 A teamY g", "RECORD 4 1 10 10 1", "RECORD 2 1 10 10 1",
        "RECORD 9 1 10 20 1", "RECORD 1 1 10 20 1", "RANK points 4",
        "RANK minutes 4", "RANK assists 4", "RANK eff 4", "QUIT",
    ], "Equal metrics fall back to ascending player id ordering."),
    ("08_func_team_filters", "functional", [
        "INIT", "ADD 1 A red g", "ADD 2 B red c", "ADD 3 C blue f",
        "ADD 4 D green c", "RECORD 1 1 11 20 1", "RECORD 2 1 12 21 2",
        "RECORD 3 1 13 22 3", "RECORD 4 1 14 23 4", "LIST red", "LIST blue",
        "LIST green", "LIST purple", "STATS red", "STATS blue", "STATS purple",
        "RANK points 2", "QUIT",
    ], "Team filters across list, stats and an empty unseen team."),
    ("09_func_multi_match_agg", "functional", [
        "INIT", "ADD 1 A red g", "ADD 2 B blue c", "RECORD 1 10 3 11 0",
        "RECORD 1 11 9 22 1", "RECORD 1 12 4 33 7", "RECORD 2 10 8 15 2",
        "RECORD 2 12 6 25 3", "SHOW 1", "SHOW 2", "STATS", "RANK eff 3", "QUIT",
    ], "Aggregation over several match lines per player."),
    ("10_func_query_isolation", "functional", [
        "INIT", "ADD 1 A red g", "ADD 2 B blue c", "ADD 3 C red f",
        "RECORD 1 5 10 20 1", "RECORD 2 5 20 40 2", "RECORD 3 5 30 60 3",
        "SHOW 3", "LIST red", "STATS", "UNDO", "UNDO", "STATS", "LIST", "QUIT",
    ], "Read-only queries must not disturb the undo stack."),
    ("21_func_full_report", "functional", [
        "INIT", "ADD 10 Ace red g", "ADD 20 Blade blue f", "ADD 30 Cruz red c",
        "ADD 40 Dash green g", "RECORD 10 1 30 44 6", "RECORD 10 2 12 20 9",
        "RECORD 20 1 18 36 4", "RECORD 20 2 25 30 2", "RECORD 30 1 8 18 7",
        "RECORD 40 1 0 5 0", "RANK eff 4", "RANK minutes 4", "STATS", "STATS red",
        "LIST green", "SHOW 20", "DEL 40", "RANK eff 4", "UNDO", "STATS green",
        "QUIT",
    ], "Full report sweep mixing rankings, filters, show and undo."),
    ("11_edge_empty", "boundary", [
        "", "   ", "\t", " ", "QUIT",
    ], "Blank and whitespace-only lines are ignored before QUIT."),
    ("12_edge_thresholds", "boundary", [
        "INIT", "ADD 1 A red g", "ADD 999999 Z blue c",
        "RECORD 1 1 0 0 0", "RECORD 1 2 100000 100000 100000",
        "RECORD 999999 1 1 1 1", "RECORD 1 3 100001 0 0",
        "ADD 1000000 Big red g", "RANK points 1", "RANK points 100000",
        "SHOW 1", "STATS", "QUIT",
    ], "Exact inclusive bounds for ids and metric values, just past them."),
    ("13_edge_zero_neg_extremes", "boundary", [
        "INIT", "ADD 1 A red g", "RECORD 1 1 0 0 0", "RECORD 1 2 0 5 0",
        "STATS", "RANK eff 2", "RECORD 1 3 -1 10 0", "RECORD 1 4 5 -2 0",
        "ADD 0 Z blue c", "ADD 2 B red c", "RECORD 2 1 0 0 0",
        "STATS", "RANK points 5", "SHOW 1", "QUIT",
    ], "Zero metrics and negative inputs that must be rejected."),
    ("14_edge_single_and_ties", "boundary", [
        "INIT", "ADD 7 Solo red g", "RECORD 7 1 42 0 0", "SHOW 7",
        "LIST", "RANK points 1", "RANK assists 10", "STATS", "UNDO",
        "LIST", "STATS", "QUIT",
    ], "Single player with one record, k larger than the roster."),
    ("22_edge_capacity_limits", "boundary", capacity_case(),
     "Hundred-player cap, rejection of the overflow, then reclaim a slot."),
    ("15_cf_early_exits", "control_flow", [
        "INIT", "ADD", "ADD 1", "ADD 1 A red", "SHOW", "SHOW abc",
        "RECORD 1 2 3", "RECORD 1 2 3 4", "LIST red blue", "RANK",
        "RANK fouls 2", "RANK points x", "STATS red blue", "UNDO", "UNDO",
        "ADD 1 A red g", "ADD 1 A red g", "LIST", "QUIT",
    ], "Arity and type guards exit early, then valid commands recover."),
    ("16_cf_loop_continue_break", "control_flow", control_flow_case(),
     "Alternating valid and invalid batches exercise continue-style recovery."),
    ("17_err_syntax_args", "error_handling", [
        "INIT", "ADD x y z w", "ADD 1 hello! red g", "RECORD 1 2 -5 3 4",
        "RECORD 1 2 3 4", "SHOW 0", "LIST @@@", "RANK points 0",
        "RANK points -3", "STATS !!!", "init", "select", "ADD 1 A red g",
        "RECORD 1 1 4 5 6", "STATS", "SHOW 1", "QUIT",
    ], "Syntax, arity, identifier and range errors followed by recovery."),
    ("18_err_domain_recovery", "error_handling", [
        "INIT", "RECORD 5 1 2 3 4", "DEL 5", "SHOW 5", "UNDO", "UNDO",
        "ADD 1 A red g", "ADD 1 A red g", "DEL 1", "DEL 1", "ADD 1 A red g",
        "RECORD 1 1 10 10 1", "SHOW 1", "UNDO", "UNDO", "SHOW 1", "QUIT",
    ], "Missing ids, empty undo stack and duplicate add, then recovery."),
    ("19_stress_scale", "stress", stress_scale(),
     "Sixty players with eight matches each plus deletes and undos."),
    ("20_stress_adversarial_churn", "stress", stress_churn(),
     "Five hundred interleaved add/record/del/undo/show/rank operations."),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for cid, tag, rows, desc in CASES:
        text = render(rows)
        in_name = cid + ".in"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": TIMEOUT_MS,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p362_sportsstats_app",
        "default_timeout_ms": TIMEOUT_MS,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
