"""Deterministic generator for the SportsTeamStats case suite (22 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
ROOT = os.path.dirname(HERE)


def block(rows):
    return "\n".join(rows) + ("\n" if rows else "")


def build_cases():
    cases = []

    basic = [
        "ADD 1 Alpha 2 1 5 55",
        "ADD 2 Beta 1 0 3 48",
        "QUERY 1",
        "STATS",
        "QUIT",
    ]
    cases.append(("01_smoke_basic", "smoke",
                  "add two games, query one, aggregate all", basic))

    workflow = [
        "ADD 10 Reds 0 0 2 40",
        "UPDATE 10 goals 3",
        "GOAL 10 2",
        "QUERY 10",
        "UNDO",
        "QUERY 10",
    ]
    cases.append(("02_smoke_workflow", "smoke",
                  "update then score then undo one step", workflow))

    add_q = ["ADD 7 Comets 4 2 9 61", "QUERY 7", "QUERY 99",
             "ADD 7 Comets 1 1 1 50"]
    cases.append(("03_func_add_query", "functional",
                  "add, query, missing id, duplicate id", add_q))

    upd = ["ADD 3 Waves 1 1 3 30", "UPDATE 3 team Tide",
           "UPDATE 3 assists 4", "UPDATE 3 shots 8",
           "UPDATE 3 possession 77", "QUERY 3"]
    cases.append(("04_func_update_fields", "functional",
                  "every mutable field updated once", upd))

    dele = ["ADD 5 Hawks 2 2 6 52", "ADD 6 Owls 1 1 4 44",
            "DELETE 5", "QUERY 5", "UNDO", "QUERY 5"]
    cases.append(("05_func_delete_undo", "functional",
                  "delete then undo restores the record", dele))

    rank = ["ADD 1 Zed 3 1 4 50", "ADD 2 Ace 3 1 4 50",
            "ADD 3 Mid 1 0 2 20", "ADD 4 Bold 5 2 7 60",
            "TOP 3", "TOP 10"]
    cases.append(("06_func_top_ranking", "functional",
                  "tie-break by team then id, top-k truncation", rank))

    stats = ["ADD 11 Reds 2 1 5 50", "ADD 12 Reds 1 2 4 60",
             "ADD 13 Blues 4 0 6 40", "STATS Reds", "STATS Blues",
             "STATS"]
    cases.append(("07_func_stats_team", "functional",
                  "per-team and global aggregate reports", stats))

    goals = ["ADD 20 Kites 0 0 1 25", "GOAL 20 1", "GOAL 20 2",
             "GOAL 20 3", "QUERY 20", "UNDO", "QUERY 20"]
    cases.append(("08_func_goal_accumulate", "functional",
                  "repeated goal increments and one rollback", goals))

    chain = ["ADD 30 A 1 0 1 10", "ADD 31 B 2 0 2 20",
             "UPDATE 30 goals 9", "GOAL 31 5", "DELETE 30",
             "UNDO", "UNDO", "UNDO", "UNDO"]
    cases.append(("09_func_undo_chain", "functional",
                  "four-step undo chain unwinds mixed mutations", chain))

    cross = ["ADD 40 North 3 2 7 55", "ADD 41 South 1 3 4 45",
             "GOAL 40 2", "UPDATE 41 assists 5", "TOP 2",
             "STATS", "DELETE 41", "TOP 2", "QUERY 40"]
    cases.append(("10_func_cross_state", "functional",
                  "ranking and stats react to cross-command state", cross))

    cases.append(("11_edge_empty", "boundary",
                  "empty stdin yields no output", []))

    thr = ["ADD 50 Edge 0 0 0 0", "ADD 51 Rim 1 0 1 100",
           "TOP 1", "TOP 2 1", "TOP 2 0", "STATS Rim",
           "UPDATE 50 possession 100", "QUERY 50"]
    cases.append(("12_edge_thresholds", "boundary",
                  "possession 0/100 and min-goals filter edges", thr))

    zero = ["ADD 60 Zero 0 0 0 0", "ADD 61 One 1 0 1 1",
            "GOAL 60 0", "GOAL 60 -1", "UPDATE 60 goals -5",
            "QUERY 60", "STATS"]
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "zero values accepted, negatives rejected", zero))

    ties = ["ADD 70 Solo 2 0 2 50", "TOP 5",
            "ADD 71 Solo 2 0 2 50", "TOP 5"]
    cases.append(("14_edge_single_and_ties", "boundary",
                  "single record then full four-key tie", ties))

    early = ["ADD 80 First 1 0 1 50", "QUERY 80", "QUIT",
             "ADD 81 Ignored 9 9 9 99", "QUERY 81"]
    cases.append(("15_cf_early_exits", "control_flow",
                  "QUIT stops the stream immediately", early))

    loop = ["ADD 90 Spin 0 0 0 10", "QUERY 90", "BOGUS 1 2",
            "UPDATE 90 goals x", "GOAL 90 1", "TOP 0",
            "DELETE 90", "QUERY 90", "TOP 2", "STATS", "UNDO",
            "UNDO", "QUERY 90"]
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "invalid lines continue the loop without aborting", loop))

    syntaxes = ["ADD 1", "ADD 2 A B C D E", "UPDATE 2",
                "UPDATE 2 goals", "DELETE", "GOAL 2",
                "TOP", "TOP a", "STATS a b", "UNDO extra",
                "query 2", "ADD 3 T 1 1 1 50"]
    cases.append(("17_err_syntax_args", "error_handling",
                  "malformed arity, types, and case errors then recovery",
                  syntaxes))

    recovery = ["ADD 5 T 1 1 1 50", "ADD 5 T 2 2 2 60",
                "QUERY 404", "UPDATE 404 goals 3", "DELETE 404",
                "GOAL 404 1", "UPDATE 5 side 3", "UPDATE 5 possession 101",
                "QUERY 5", "STATS", "UNDO", "QUERY 5"]
    cases.append(("18_err_domain_recovery", "error_handling",
                  "domain errors followed by valid recovery commands",
                  recovery))

    rng = random.Random(2026)
    scale = []
    for gid in range(1, 201):
        team = "T%03d" % (gid % 17)
        goals = rng.randint(0, 6)
        assists = rng.randint(0, 5)
        shots = rng.randint(0, 12)
        poss = rng.randint(30, 70)
        scale.append("ADD %d %s %d %d %d %d" %
                     (gid, team, goals, assists, shots, poss))
    for _ in range(200):
        gid = rng.randint(1, 200)
        scale.append("GOAL %d %d" % (gid, rng.randint(1, 3)))
    for _ in range(100):
        gid = rng.randint(1, 200)
        scale.append("QUERY %d" % gid)
    for _ in range(60):
        scale.append("TOP %d %d" % (rng.randint(1, 12), rng.randint(0, 4)))
    for _ in range(40):
        scale.append("STATS T%03d" % rng.randint(0, 16))
    cases.append(("19_stress_scale", "stress",
                  "600 deterministic commands over 200 games", scale))

    churn = []
    live = []
    next_id = 1
    for step in range(560):
        pick = rng.randint(0, 9)
        if pick <= 2 or not live:
            churn.append("ADD %d C%d %d %d %d %d" %
                         (next_id, next_id % 13, rng.randint(0, 4),
                          rng.randint(0, 3), rng.randint(0, 9),
                          rng.randint(20, 80)))
            live.append(next_id)
            next_id += 1
        elif pick <= 5:
            gid = rng.choice(live)
            churn.append("UPDATE %d goals %d" % (gid, rng.randint(0, 7)))
        elif pick <= 7:
            gid = rng.choice(live)
            churn.append("DELETE %d" % gid)
            live.remove(gid)
        elif pick == 8:
            churn.append("UNDO")
        else:
            gid = rng.choice(live)
            churn.append("QUERY %d" % gid)
    churn.append("TOP 8")
    churn.append("STATS")
    cases.append(("20_stress_adversarial_churn", "stress",
                  "interleaved add/update/delete/undo/query churn", churn))

    floor_case = ["ADD 1 A 1 0 1 50", "ADD 2 B 3 0 3 50",
                  "ADD 3 C 2 0 2 50", "TOP 2 2", "TOP 2 3",
                  "TOP 2 4"]
    cases.append(("21_func_ranking_minfloor", "functional",
                  "min-goals filter interacts with ranking", floor_case))

    lower = ["add 1 T 1 1 1 50", "Query 1", "QUIT"]
    cases.append(("22_edge_case_sensitivity", "boundary",
                  "lowercase command names are rejected", lower))

    return cases


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p406_sportsteamstats",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, rows in cases:
        in_name = cid + ".in"
        out_name = cid + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w") as handle:
            handle.write(block(rows))
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases in %s" % (len(cases), CASES_DIR))


if __name__ == "__main__":
    main()
