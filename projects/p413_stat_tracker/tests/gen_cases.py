"""Deterministic generator for the Stat Tracker semantic-preservation suite.

Running this script writes tests/cases/*.in and tests/manifest.json. The Python
reference implementation is later recorded as the oracle by smoke_runner.
"""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"


def build_cases():
    entries = []

    def add(case_id, tag, text, description, timeout=2000):
        entries.append({
            "id": case_id,
            "tag": tag,
            "text": text.rstrip("\n") + ("\n" if text.strip() else ""),
            "description": description,
            "timeout_ms": timeout,
        })

    add("01_smoke_basic", "smoke", """INIT
ADD 1 Alice 3 2 1
STATS
QUERY points 0 6
RANK points 1
QUIT
""", "Basic initialization, insertion, aggregation, query and rank.")

    add("02_smoke_workflow", "smoke", """INIT
ADD 10 Striker 4 1 0
ADD 2 Keeper 0 0 7
UPDATE 10 Striker 5 2 0
UNDO
STATS
QUERY saves 7 7
QUIT
""", "Small workflow with update rollback and a filtered query.")

    add("03_func_mutate", "functional", """INIT
ADD 1 Alice 5 2 3
ADD 2 Bob 4 4 1
UPDATE 2 Bob 7 1 0
DEL 1
STATS
QUERY goals 0 10
QUIT
""", "Exercise add, update, delete and post-mutation statistics.")

    add("04_func_metrics", "functional", """INIT
ADD 10 Ann 1 2 3
ADD 2 Ben 0 3 2
QUERY goals 1 1
QUERY assists 2 3
QUERY saves 2 3
QUERY points 5 6
QUIT
""", "Every query metric including composite points.")

    add("05_func_rank_ties", "functional", """INIT
ADD 3 Cara 4 0 0
ADD 1 Adam 4 1 0
ADD 2 Bran 4 2 0
ADD 4 Dina 9 0 0
ADD 5 Evan 9 0 0
RANK goals 3
RANK points 2
RANK saves 10
QUIT
""", "Ranking primary metric, tie-break by id, and top-K truncation.")

    add("06_func_undo_stack", "functional", """INIT
ADD 1 One 1 1 1
ADD 2 Two 2 2 2
UPDATE 1 One 8 8 8
UNDO
UNDO
STATS
UNDO
STATS
UNDO
ADD 3 Three 3 3 3
UNDO
QUIT
""", "Nested undo stack, empty-history error and recovery.")

    add("07_func_cross_state", "functional", """INIT
ADD 1 Alpha 2 1 0
ADD 2 Beta 1 4 2
QUERY points 3 6
DEL 1
QUERY points 3 6
UNDO
QUERY points 3 6
UPDATE 2 Beta 5 5 5
DEL 2
UNDO
RANK points 2
STATS
QUIT
""", "State transitions observed across query, delete and undo commands.")

    add("08_func_ranges", "functional", """INIT
ADD 1 Zero 0 0 0
ADD 2 Five 1 1 3
ADD 3 Ten 4 3 3
ADD 4 Huge 400000 300000 299999
ADD 5 Max 400000 300000 300000
QUERY points 0 0
QUERY points 5 5
QUERY goals 1 4
QUERY points 999999 1000000
QUERY saves 300000 300000
QUIT
""", "Inclusive lower/upper range endpoints and large metrics.")

    add("09_func_large_stats", "functional", """INIT
ADD 5 E 1000000 1000000 1000000
ADD 1 A 999999 0 1
ADD 3 C 500000 400000 300000
ADD 2 B 0 999999 0
STATS
QUERY points 1000000 2999999
RANK goals 4
QUIT
""", "Large integer totals and floor-divided aggregate averages.")

    add("10_func_order", "functional", """INIT
ADD 9 Nine 3 0 0
ADD 2 Two 1 2 3
ADD 7 Seven 3 1 0
ADD 1 One 3 0 0
ADD 5 Five 2 2 2
QUERY goals 0 9
RANK points 5
STATS
QUIT
""", "Insertion-independent id ordering and ranking order.")

    add("11_edge_empty", "boundary", "\n   \n\t\n", "Blank and whitespace-only input produces no output.")

    add("12_edge_thresholds", "boundary", """INIT
ADD 1 Exact 5 5 5
ADD 2 Below 4 5 5
ADD 3 Above 6 5 5
QUERY goals 5 5
QUERY goals 4 4
QUERY assists 5 5
RANK goals 1
RANK goals 2
RANK goals 3
QUIT
""", "Equality and inclusive boundary sweeps around a fixed metric.")

    add("13_edge_zero_neg_extremes", "boundary", """INIT
ADD 1000000 MaxName 1000000 1000000 1000000
ADD 1 Zero 0 0 0
ADD 2 NegGoal -1 0 0
ADD 0 ZeroId A 0 0 0
ADD 3 TooBig 1000001 0 0
ADD 4 ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567 0 0 0
ADD -1 NegativeId A 0 0 0
QUERY goals 0 0
STATS
UNDO
STATS
QUIT
""", "Zero, negative and maximum integer/name boundaries.")

    add("14_edge_single_ties", "boundary", """INIT
ADD 42 Solo 0 0 0
STATS
RANK points 1000000
QUERY points 0 0
DEL 42
STATS
RANK points 1
UNDO
STATS
QUIT
""", "Single-player ties, oversized K and empty roster behavior.")

    add("15_cf_early_exits", "control_flow", """INIT
ADD 1 First 2 2 2
STATS
QUIT
ADD 2 Ignored 9 9 9
STATS
BOGUS
""", "QUIT terminates immediately and ignores trailing commands.")

    add("16_cf_filter_rank", "control_flow", """INIT
ADD 1 P1 0 8 0
ADD 2 P2 2 0 7
ADD 3 P3 3 3 3
ADD 4 P4 4 4 4
ADD 5 P5 5 5 5
ADD 6 P6 6 6 6
QUERY goals 2 4
QUERY saves 6 8
QUERY assists 3 5
RANK assists 4
RANK saves 5
STATS
QUIT
""", "Loops with filtered rejection/continuation and multiple ranking scans.")

    add("17_err_syntax_args", "error_handling", """BOGUS
ADD 1
ADD 1 A 1 2 3 4
UPDATE 1 2
DEL
UNDO 1
STATS 1
RANK goals
QUERY goals 1
QUERY goals 1 2 3
QUIT 1
ADD 1 Recovered 1 2 3
STATS
QUIT
""", "Malformed arities and syntax errors followed by valid recovery.")

    add("18_err_domain_recovery", "error_handling", """INIT
ADD 1 Alice 1 2 3
ADD 1 Bob 1 2 3
UPDATE 9 Ghost 1 1 1
DEL 9
UNDO
UNDO
QUERY goals 5 1
QUERY fouls 0 9
RANK goals 0
ADD 2 Beta 4 5 6
UPDATE 1 Alice 7 8 9
DEL 2
UNDO
QUERY points 24 30
STATS
QUIT
""", "Duplicate, missing-id, undo, metric and range errors with recovery.")

    rng = random.Random(2026)
    lines = ["INIT"]
    for index in range(600):
        player_id = rng.randint(1, 90)
        op = rng.randint(0, 11)
        if op <= 3:
            lines.append("ADD %d P%d %d %d %d" % (
                player_id, player_id, rng.randint(0, 40),
                rng.randint(0, 30), rng.randint(0, 25)))
        elif op <= 6:
            lines.append("UPDATE %d %d %d %d" % (
                player_id, rng.randint(0, 40), rng.randint(0, 30),
                rng.randint(0, 25)))
        elif op == 7:
            lines.append("DEL %d" % player_id)
        elif op == 8:
            lines.append("UNDO")
        elif op == 9:
            metric = rng.choice(("goals", "assists", "saves", "points"))
            low = rng.randint(0, 50)
            lines.append("QUERY %s %d %d" % (metric, low, low + rng.randint(0, 20)))
        elif op == 10:
            metric = rng.choice(("goals", "assists", "saves", "points"))
            lines.append("RANK %s %d" % (metric, rng.randint(1, 12)))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    add("19_stress_scale", "stress", "\n".join(lines) + "\n",
        "Six hundred deterministic mixed operations over a compact id space.", 4000)

    churn = ["INIT"]
    for index in range(700):
        player_id = rng.randint(1, 50)
        selector = (index * 7 + 3) % 13
        if selector < 4:
            churn.append("ADD %d C%d %d %d %d" % (
                player_id, index, rng.randint(0, 9), rng.randint(0, 9),
                rng.randint(0, 9)))
        elif selector < 7:
            churn.append("UPDATE %d %d %d %d" % (
                player_id, rng.randint(0, 9), rng.randint(0, 9),
                rng.randint(0, 9)))
        elif selector == 7:
            churn.append("DEL %d" % player_id)
        elif selector == 8:
            churn.append("UNDO")
        elif selector == 9:
            churn.append("QUERY points 0 %d" % rng.randint(0, 15))
        elif selector == 10:
            churn.append("RANK points 3")
        elif selector == 11:
            churn.append("STATS")
        else:
            churn.append("QUERY goals 2 8")
    churn.append("STATS")
    churn.append("QUIT")
    add("20_stress_adversarial_churn", "stress",
        "\n".join(churn) + "\n",
        "Seven hundred interleaved add/update/delete/undo/query operations.", 4000)

    return entries


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = build_cases()
    manifest_cases = []
    for item in entries:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        (CASES / in_name).write_text(item["text"], encoding="utf-8")
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": item["timeout_ms"],
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p413_stat_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
