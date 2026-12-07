"""Generate the deterministic TeamBuilder semantic-preservation suite.

Produces tests/cases/*.in plus tests/manifest.json. Expected outputs are
recorded from the Python oracle via `smoke_runner.py --record-oracle`.
"""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
ROLES = ("FWD", "MID", "DEF", "GK")
CASES = []

os.makedirs(CASES_DIR, exist_ok=True)


def add(cid, tag, desc, body):
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )
    path = os.path.join(CASES_DIR, "%s.in" % cid)
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body if body.endswith("\n") else body + "\n")


def body(lines):
    return "\n".join(lines) + "\n"


add("01_smoke_basic", "smoke", "init, two scouts, list, stats, top-k, quit",
    body([
        "INIT 1000",
        "SCOUT 1 FWD 200 60",
        "SCOUT 2 GK 150 70",
        "STATE LIST",
        "STATE STATS",
        "STATE TOP 3",
        "QUIT",
    ]))

add("02_smoke_workflow", "smoke", "scout, train, two matches, stats, undo, history",
    body([
        "INIT 800",
        "SCOUT 5 MID 100 50 Zeta",
        "SCOUT 9 FWD 250 72",
        "TRAIN 5 4",
        "MATCH 55 48",
        "MATCH 80 70",
        "STATE STATS",
        "UNDO",
        "STATE LIST",
        "STATE HISTORY",
        "QUIT",
    ]))

add("03_func_scout_train", "functional", "training curve, capped athlete still pays fee",
    body([
        "INIT 600",
        "SCOUT 11 FWD 100 0",
        "TRAIN 11 20",
        "STATE SHOW 11",
        "SCOUT 12 GK 0 100",
        "TRAIN 12 3",
        "STATE SHOW 12",
        "STATE LIST FWD",
        "STATE STATS",
        "STATE HISTORY",
        "QUIT",
    ]))

add("04_func_cut_refund", "functional", "floor refunds, id reuse after cut, zero-cost cut",
    body([
        "INIT 1000",
        "SCOUT 4 DEF 101 44",
        "SCOUT 6 MID 1 3",
        "CUT 4",
        "CUT 6",
        "STATE STATS",
        "SCOUT 4 DEF 101 44",
        "CUT 4",
        "STATE LIST",
        "STATE HISTORY",
        "QUIT",
    ]))

add("05_func_match_win", "functional", "strong attack beats weak defence and pays win reward",
    body([
        "INIT 200",
        "SCOUT 1 FWD 0 100",
        "SCOUT 2 FWD 0 100",
        "SCOUT 3 MID 0 90",
        "SCOUT 4 GK 0 100",
        "MATCH 10 10",
        "MATCH 40 30",
        "STATE STATS",
        "STATE TOP 4",
        "QUIT",
    ]))

add("06_func_match_loss", "functional", "empty attack and weak defence lose to strong opponent",
    body([
        "INIT 300",
        "SCOUT 8 DEF 0 10",
        "SCOUT 9 GK 0 5",
        "MATCH 100 100",
        "STATE STATS",
        "MATCH 90 95",
        "STATE HISTORY",
        "QUIT",
    ]))

add("07_func_undo_chain", "functional", "stacked undo restores budget, tick, roster and log",
    body([
        "INIT 900",
        "SCOUT 21 MID 100 40",
        "SCOUT 22 MID 120 44",
        "TRAIN 21 5",
        "MATCH 60 60",
        "CUT 22",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE STATS",
        "STATE LIST",
        "STATE HISTORY",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE STATS",
        "INIT 50",
        "UNDO",
        "QUIT",
    ]))

add("08_func_ranking_tiebreak", "functional", "rating ties break by skill then ascending id",
    body([
        "INIT 500",
        "SCOUT 22 MID 0 50",
        "SCOUT 21 MID 0 50",
        "MATCH 50 50",
        "SCOUT 20 MID 0 50",
        "SCOUT 25 MID 0 51",
        "STATE TOP 10",
        "STATE TOP 1",
        "STATE TOP 2",
        "QUIT",
    ]))

add("09_func_filters_stats", "functional", "every role filter plus even and odd median sweeps",
    body([
        "INIT 900",
        "SCOUT 1 FWD 10 30",
        "SCOUT 2 FWD 10 90",
        "SCOUT 3 MID 10 50",
        "SCOUT 4 DEF 10 70",
        "SCOUT 5 GK 10 60",
        "SCOUT 6 GK 10 20",
        "STATE LIST GK",
        "STATE LIST MID",
        "STATE LIST DEF",
        "STATE STATS",
        "CUT 6",
        "STATE STATS",
        "STATE LIST",
        "QUIT",
    ]))

add("10_func_cross_state", "functional", "budget flows across scout/train/match/cut then undo",
    body([
        "INIT 1000",
        "SCOUT 31 FWD 250 65",
        "TRAIN 31 10",
        "MATCH 70 65",
        "CUT 31",
        "STATE STATS",
        "UNDO",
        "STATE STATS",
        "UNDO",
        "STATE STATS",
        "QUIT",
    ]))

add("11_edge_empty", "boundary", "empty and whitespace-only stdin exits cleanly",
    "   \n\n\t\n  \n")

add("12_edge_thresholds", "boundary", "exact budget equality, unit caps, 75-point gain knee",
    body([
        "INIT 200",
        "SCOUT 1 FWD 200 0",
        "TRAIN 1 1",
        "MATCH 1 1",
        "INIT 1000",
        "SCOUT 2 MID 0 74",
        "TRAIN 2 1",
        "SCOUT 3 MID 0 75",
        "TRAIN 3 1",
        "SCOUT 4 MID 0 99",
        "TRAIN 4 2",
        "TRAIN 3 20",
        "TRAIN 3 21",
        "STATE LIST",
        "STATE STATS",
        "QUIT",
    ]))

add("13_edge_zero_neg_extremes", "boundary", "zero cost/skill, negative args, exact maxima",
    body([
        "INIT 0",
        "SCOUT 1 FWD 0 0",
        "TRAIN 1 1",
        "MATCH 0 1",
        "SCOUT 2 FWD -5 0",
        "CUT -1",
        "SCOUT 0 GK 0 0",
        "TRAIN 1 -2",
        "INIT 1000000",
        "SCOUT 9999 GK 10000 100",
        "SCOUT 9999 GK 0 0",
        "STATE SHOW 9999",
        "STATE STATS",
        "QUIT",
    ]))

add("14_edge_single_and_ties", "boundary", "one-athlete squad, identical ties, undo of a tie",
    body([
        "INIT 300",
        "SCOUT 1 GK 0 100",
        "MATCH 100 1",
        "STATE TOP 5",
        "STATE STATS",
        "SCOUT 2 GK 0 100",
        "SCOUT 3 GK 0 100",
        "STATE TOP 3",
        "UNDO",
        "STATE TOP 3",
        "STATE LIST",
        "QUIT",
    ]))

add("15_cf_early_exits", "control_flow", "guard clauses return early and QUIT stops the loop",
    body([
        "INIT 400",
        "SCOUT",
        "SCOUT 1 FWD 10",
        "TRAIN 1",
        "MATCH 50",
        "STATE",
        "STATE SHOW",
        "INIT 400 5",
        "UNDO 1",
        "SCOUT 1 FWD 10 10",
        "MATCH 50 50",
        "QUIT",
        "SCOUT 2 MID 10 10",
        "STATE STATS",
    ]))

add("16_cf_loop_continue_break", "control_flow", "continue in role scans, break on capped training",
    body([
        "INIT 1200",
        "SCOUT 1 FWD 10 100",
        "SCOUT 2 MID 10 99",
        "SCOUT 3 DEF 10 1",
        "SCOUT 4 GK 10 50",
        "SCOUT 5 FWD 10 0",
        "TRAIN 2 20",
        "TRAIN 2 20",
        "TRAIN 5 20",
        "STATE LIST FWD",
        "STATE LIST MID",
        "STATE LIST DEF",
        "STATE LIST GK",
        "MATCH 45 45",
        "STATE TOP 5",
        "STATE STATS",
        "QUIT",
    ]))

add("17_err_syntax_args", "error_handling", "arity, casing, bad names and bogus subcommands",
    body([
        "INIT 500",
        "init 500",
        "SCOUT 1",
        "SCOUT 1 FWD",
        "SCOUT 1 FWD 10",
        "SCOUT 1 FWD 10 10 Extra Extra",
        "SCOUT 2 FWD 10 10 a-b",
        "SCOUT 3 FWD 10 10 abcdefghijklmnopq",
        "SCOUT 4 FWD 10 10 9bad",
        "TRAIN 1 2 3",
        "CUT",
        "MATCH 1",
        "UNDO now",
        "STATE BOGUS",
        "STATE STATS now",
        "STATE SHOW 1 2",
        "STATE TOP",
        "FOO 1 2",
        "STATE",
        "QUIT",
    ]))

add("18_err_domain_recovery", "error_handling", "capacity, duplicate, budget, missing id then recovery",
    body(
        ["INIT 200", "MATCH 50 50"]
        + ["SCOUT %d %s 2 10" % (i, ROLES[i % 4]) for i in range(1, 33)]
        + [
            "SCOUT 1 FWD 2 10",
            "SCOUT 40 FWD 2 10",
            "CUT 5",
            "SCOUT 99 FWD 1000 10",
            "SCOUT 99 FWD 2 10",
            "TRAIN 99 1",
            "TRAIN 98 1",
            "CUT 98",
            "STATE STATS",
            "UNDO",
            "STATE STATS",
            "STATE TOP 4",
            "QUIT",
        ]
    ))


def gen_stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 4000"]
    roster = []
    next_id = 1
    for _ in range(680):
        pick = rng.randrange(100)
        if pick < 18 and len(roster) < 32:
            role = ROLES[rng.randrange(4)]
            lines.append(
                "SCOUT %d %s %d %d P%d"
                % (next_id, role, rng.randrange(0, 301), rng.randrange(0, 101), next_id)
            )
            roster.append(next_id)
            next_id += 1
        elif pick < 45 and roster:
            lines.append("TRAIN %d %d" % (rng.choice(roster), rng.randrange(1, 21)))
        elif pick < 70 and roster:
            lines.append("MATCH %d %d" % (rng.randrange(1, 101), rng.randrange(1, 101)))
        elif pick < 85 and roster:
            lines.append("CUT %d" % roster.pop(rng.randrange(len(roster))))
        elif pick < 93:
            lines.append("STATE STATS")
        elif pick < 98:
            lines.append("STATE TOP %d" % rng.randrange(1, 11))
        else:
            lines.append("STATE LIST %s" % ROLES[rng.randrange(4)])
    lines.append("QUIT")
    return body(lines)


add("19_stress_scale", "stress", "680 deterministic mixed operations on a capped squad",
    gen_stress_scale())


def gen_churn():
    rng = random.Random(2026)
    lines = ["INIT 1500"]
    for step in range(360):
        pick = rng.randrange(100)
        if step == 300:
            lines.append("INIT 900")
        elif pick < 30:
            lines.append(
                "SCOUT %d %s %d %d"
                % (step % 45 + 1, ROLES[step % 4], rng.randrange(0, 90),
                   rng.randrange(0, 101))
            )
        elif pick < 50:
            lines.append("TRAIN %d %d" % (rng.randrange(1, 46), rng.randrange(1, 21)))
        elif pick < 65:
            lines.append("MATCH %d %d" % (rng.randrange(1, 101), rng.randrange(1, 101)))
        elif pick < 78:
            lines.append("CUT %d" % rng.randrange(1, 46))
        elif pick < 88:
            lines.append("UNDO")
        elif pick < 94:
            lines.append("STATE TOP %d" % rng.randrange(1, 6))
        else:
            lines.append("STATE HISTORY")
    lines.append("QUIT")
    return body(lines)


add("20_stress_adversarial_churn", "stress", "interleaved add/update/del/undo/query churn",
    gen_churn())

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p353_teambuilder",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}

if __name__ == "__main__":
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(MANIFEST, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))
