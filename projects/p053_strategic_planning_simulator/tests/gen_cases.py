#!/usr/bin/env python3
"""Deterministic generator for the semantic-preservation case suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
SEED = 2026
KINDS = ("INF", "ARM", "AIR", "SEA")


def build_meta():
    return [
        ("01_smoke_basic", "smoke", ["INIT 1000", "ADD a1 Alpha INF 10 100", "STATS", "EVAL", "QUIT"]),
        ("02_smoke_workflow", "smoke", [
            "INIT 500",
            "ADD a1 Alpha INF 10 100",
            "ADD b2 Bravo AIR 20 50",
            "STEP 2",
            "LIST",
            "TOP 2",
            "STATS",
        ]),
    ]


def functional():
    out = []
    out.append(("03_func_add_list", "functional", [
        "INIT 900", "ADD z9 Zeta SEA 40 300", "ADD a1 Alpha INF 7 100",
        "ADD m5 Mike ARM 22 200", "LIST", "LIST AIR", "QUERY a1",
    ]))
    out.append(("04_func_update", "functional", [
        "INIT 600", "ADD a1 Alpha INF 10 100", "ADD b2 Bravo ARM 5 200",
        "UPDATE a1 55 90", "UPDATE b2 60 250", "LIST", "STATS",
    ]))
    out.append(("05_func_delete", "functional", [
        "INIT 400", "ADD a1 Alpha INF 12 120", "ADD b2 Bravo AIR 30 80",
        "DELETE a1", "DELETE b2", "LIST", "STATS", "DELETE a1",
    ]))
    out.append(("06_func_step_growth", "functional", [
        "INIT 800", "ADD a1 Alpha INF 10 100", "ADD r1 Romeo SEA 5 50 RESERVE",
        "STEP 1", "STEP 2", "STEP 3", "LIST", "EVAL",
    ]))
    out.append(("07_func_undo_chain", "functional", [
        "INIT 300", "ADD a1 Alpha INF 10 100", "UPDATE a1 40 100",
        "UNDO", "UNDO", "UNDO", "STATS",
    ]))
    out.append(("08_func_ranking_ties", "functional", [
        "INIT 900", "ADD b1 Bee INF 50 100", "ADD a1 Aye INF 50 300",
        "ADD c1 Cee INF 50 200", "ADD d1 Dee AIR 60 400", "TOP 3", "TOP 5",
    ]))
    out.append(("09_func_cross_state", "functional", [
        "INIT 700", "ADD a1 Alpha INF 10 100", "STEP 5", "DELETE a1",
        "ADD b2 Bravo AIR 25 200", "STEP 3", "TOP 1", "EVAL", "STATS",
    ]))
    out.append(("10_func_budget_flow", "functional", [
        "INIT 250", "ADD a1 Alpha INF 10 100", "ADD b2 Bravo ARM 20 120",
        "DELETE b2", "ADD c3 Cee AIR 30 200", "UPDATE c3 45 200", "STATS",
    ]))
    return out


def boundary():
    return [
        ("11_edge_empty", "boundary", ["", "   ", "\t", "QUIT"]),
        ("12_edge_thresholds", "boundary", [
            "INIT 0", "ADD a1 Alpha INF 0 0", "STEP 1", "INIT 999999999",
            "ADD b2 Bravo ARM 1000 1000000", "TOP 1", "EVAL", "STEP 1000",
        ]),
        ("13_edge_zero_neg_extremes", "boundary", [
            "INIT 100", "ADD a1 Alpha INF -1 5", "ADD b2 Bravo INF 10 -5",
            "UPDATE a1 1001 0", "STEP 0", "TOP 0", "INIT -5", "STATS",
        ]),
        ("14_edge_single_and_ties", "boundary", [
            "INIT 500", "ADD solo Solo INF 0 0", "TOP 1", "EVAL",
            "ADD t1 T1 INF 7 10", "ADD t2 T2 INF 7 10", "ADD t3 T3 INF 7 10",
            "TOP 3", "LIST",
        ]),
    ]


def control_flow():
    return [
        ("15_cf_early_exits", "control_flow", [
            "INIT 300", "ADD a1 Alpha INF 10 100", "ADD a1 Dup INF 10 100",
            "UPDATE ghost 5 5", "QUERY ghost", "DELETEX a1", "", "QUIT",
        ]),
        ("16_cf_loop_continue_break", "control_flow", [
            "INIT 1000", "ADD a1 Alpha INF 90 10", "ADD b2 Bravo SEA 90 20",
            "ADD c3 Cee AIR 10 30", "STEP 4", "LIST SEA", "LIST AIR",
            "TOP 2", "STATS",
        ]),
        ("17_cf_alternating_branches", "control_flow", [
            "INIT 120", "ADD a1 Alpha INF 10 50", "ADD r1 Romeo ARM 5 40 RESERVE",
            "STEP 1", "STEP 1", "STEP 1", "STEP 1", "LIST", "STATS", "EVAL",
        ]),
    ]


def errors():
    return [
        ("18_err_syntax_args", "error_handling", [
            "INIT x", "ADD a1", "ADD a1 Alpha XYZ 5 5", "TOP abc",
            "LIST INF EXTRA", "UPDATE a1 5", "QUIT",
        ]),
        ("19_err_domain_recovery", "error_handling", [
            "INIT 100", "ADD a1 Alpha INF 5 50", "UPDATE a1 900 500",
            "DELETE ghost", "QUERY ghost", "UNDO", "UPDATE a1 20 40",
            "LIST", "STATS", "TOP 1", "EVAL",
        ]),
    ]


def stress():
    rng = random.Random(SEED)
    big = ["INIT 900000"]
    ids = []
    for i in range(300):
        uid = "u%03d" % i
        kind = KINDS[i % 4]
        power = rng.randint(0, 1000)
        cost = rng.randint(0, 500)
        big.append("ADD %s N%s %s %d %d" % (uid, uid, kind, power, cost))
        ids.append(uid)
    for i in range(200):
        pick = ids[rng.randint(0, len(ids) - 1)]
        mode = rng.randint(0, 4)
        if mode == 0:
            big.append("UPDATE %s %d %d" % (pick, rng.randint(0, 1000), rng.randint(0, 400)))
        elif mode == 1:
            big.append("DELETE %s" % pick)
        elif mode == 2:
            big.append("STEP %d" % rng.randint(1, 5))
        elif mode == 3:
            big.append("TOP %d" % rng.randint(1, 6))
        else:
            big.append("EVAL")
    big.append("STATS")
    out1 = ("20_stress_scale", "stress", big)

    churn = ["INIT 70000"]
    live = []
    for i in range(250):
        action = rng.randint(0, 5)
        uid = "c%02d" % rng.randint(0, 40)
        if action == 0 or not live:
            churn.append("ADD %s N%s %s %d %d" % (uid, uid, KINDS[i % 4], rng.randint(0, 900), rng.randint(0, 300)))
            if uid not in live:
                live.append(uid)
        elif action == 1:
            churn.append("UPDATE %s %d %d" % (uid, rng.randint(0, 1000), rng.randint(0, 250)))
        elif action == 2:
            churn.append("DELETE %s" % uid)
            if uid in live:
                live.remove(uid)
        elif action == 3:
            churn.append("UNDO")
        elif action == 4:
            churn.append("LIST")
        else:
            churn.append("STEP %d" % rng.randint(1, 3))
    churn.append("STATS")
    churn.append("TOP 5")
    out2 = ("21_stress_adversarial_churn", "stress", churn)
    return [out1, out2]


def all_cases():
    total = []
    total.extend(build_meta())
    total.extend(functional())
    total.extend(boundary())
    total.extend(control_flow())
    total.extend(errors())
    total.extend(stress())
    return total


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    cases = all_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p053_strategic_planning_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, lines in cases:
        path_in = os.path.join(CASES, cid + ".in")
        text = "\n".join(lines)
        if text:
            text += "\n"
        with open(path_in, "w") as fh:
            fh.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": "case %s covering %s behavior" % (cid, tag),
        })
    with open(os.path.join(HERE, "manifest.json"), "w") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
