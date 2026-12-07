"""Deterministic generator for the 20-case semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

FUNCTIONAL = [
    ("03_func_build_classes", "functional", "all four ship classes plus class errors",
     "INIT 2000 100\nBUILD 10 SCOUT\nBUILD 11 CRUISER\nBUILD 12 HAULER\nBUILD 13 DREADNOUGHT\n"
     "BUILD 13 SCOUT\nBUILD 14 FRIGATE\nQUERY SHIPS\nQUERY SHIPS CLASS HAULER\nSTATS\n"),
    ("04_func_research_tree", "functional", "sequential research, shield retrofit and tech report",
     "INIT 2500 100\nRESEARCH 1 1\nRESEARCH 1 2\nRESEARCH 1 3\nRESEARCH 1 2\nRESEARCH 2 1\n"
     "RESEARCH 3 1\nBUILD 1 SCOUT\nBUILD 2 DREADNOUGHT\nQUERY SHIPS\nQUERY TECHS\nRAID 1 1\n"),
    ("05_func_colony_economy", "functional", "colony supply cost, fuel use and income aggregation",
     "INIT 4000 500\nBUILD 1 CRUISER\nCOLONY 1 1 10\nCOLONY 2 1 25\nCOLONY 3 1 100\n"
     "COLONY 4 1 500\nCOLONY 1 1 5\nQUERY COLONIES\nSTATS\nCOLONY 5 1 7\nSTATS\n"),
    ("06_func_raid_outcomes", "functional", "win/lose combat, hull damage and ship destruction",
     "INIT 5000 600\nBUILD 1 SCOUT\nBUILD 2 DREADNOUGHT\nRESEARCH 2 1\nRESEARCH 2 2\n"
     "RESEARCH 1 1\nRAID 1 1\nRAID 6 1\nRAID 4 1\nQUERY SHIPS\nRAID 6 2\nQUERY SHIPS\nSTATS\n"),
    ("07_func_undo_chain", "functional", "five mutations unwound to a pristine INIT state",
     "INIT 1500 200\nBUILD 1 SCOUT\nBUILD 2 CRUISER\nRESEARCH 2 1\nCOLONY 1 1 20\nRAID 2 2\n"
     "UNDO\nUNDO\nQUERY COLONIES\nSTATS\nUNDO\nUNDO\nUNDO\nUNDO\nSTATS\nQUERY SHIPS\n"),
    ("08_func_query_filters", "functional", "class filters, top-k slices and malformed query modes",
     "INIT 3000 300\nBUILD 5 SCOUT\nBUILD 9 CRUISER\nBUILD 2 DREADNOUGHT\nBUILD 12 SCOUT\n"
     "BUILD 20 HAULER\nQUERY SHIPS\nQUERY SHIPS TOP 3\nQUERY SHIPS TOP 10\nQUERY SHIPS CLASS SCOUT\n"
     "QUERY SHIPS CLASS HAULER\nQUERY SHIPS TOP 0\nQUERY SHIPS MIN 1\n"
     "QUERY SHIPS CLASS BATTLESHIP\nQUERY PLANETS\nQUERY TECHS\n"),
    ("09_func_ranking_ties", "functional", "power ties ordered by id and colony ties by planet id",
     "INIT 3000 200\nBUILD 9 SCOUT\nBUILD 3 SCOUT\nBUILD 7 SCOUT\nBUILD 1 SCOUT\nQUERY SHIPS\n"
     "RESEARCH 1 1\nQUERY SHIPS\nCOLONY 1 9 50\nCOLONY 2 3 50\nCOLONY 3 7 50\n"
     "QUERY COLONIES\nUNDO\nQUERY COLONIES\n"),
    ("10_func_cross_state", "functional", "damage, duplicate ids, retrofits and undo across commands",
     "INIT 6000 800\nBUILD 1 HAULER\nBUILD 2 HAULER\nRESEARCH 3 1\nRESEARCH 3 2\nQUERY SHIPS\n"
     "RAID 3 1\nQUERY SHIPS\nBUILD 1 SCOUT\nRESEARCH 2 1\nCOLONY 3 2 120\nQUERY COLONIES\n"
     "STATS\nUNDO\nSTATS\n"),
]

BOUNDARY = [
    ("12_edge_thresholds", "boundary", "exact credit and fuel equalities across colony bounds",
     "INIT 145 13\nBUILD 1 SCOUT\nCOLONY 1 1 1\nSTATS\nINIT 100 5\nBUILD 1 SCOUT\n"
     "COLONY 1 1 1\nSTATS\nINIT 100 6\nBUILD 1 SCOUT\nCOLONY 1 1 1\nSTATS\n"
     "INIT 100 100\nBUILD 1 SCOUT\nCOLONY 1 1 500\nBUILD 2 SCOUT\nSTATS\n"),
    ("13_edge_zero_neg_extremes", "boundary", "zero budgets, negative tokens and upper id bounds",
     "INIT 0 0\nQUERY SHIPS\nSTATS\nBUILD -1 SCOUT\nBUILD 1 SCOUT\nRESEARCH -1 1\n"
     "RESEARCH 1 0\nRESEARCH 4 1\nCOLONY 0 1 0\nCOLONY 7 1 1\nQUERY PLANETS\n"
     "INIT 1000000 1000000\nBUILD 99999 DREADNOUGHT\nBUILD 100000 DREADNOUGHT\n"
     "BUILD 100001 DREADNOUGHT\nCOLONY 6 99999 500\nQUERY COLONIES\nSTATS\n"
     "INIT 999999999 999999999\nSTATS\n"),
    ("14_edge_single_and_ties", "boundary", "single-ship empire and equal-power ordering",
     "INIT 1000 100\nBUILD 42 SCOUT\nQUERY SHIPS\nQUERY SHIPS TOP 1\nCOLONY 1 42 1\n"
     "QUERY COLONIES\nSTATS\nUNDO\nQUERY COLONIES\nBUILD 43 SCOUT\nQUERY SHIPS\nSTATS\n"),
]

CONTROL = [
    ("15_cf_early_exits", "control_flow", "pre-init guards, quit sentinel and ignored trailing input",
     "BUILD 1 SCOUT\nSTATS\nQUERY SHIPS\nINIT 500 100\nBUILD 1 SCOUT\nQUIT\nBUILD 2 SCOUT\nSTATS\n"),
    ("16_cf_loop_continue_break", "control_flow", "guarded rejects interleaved with valid transitions",
     "INIT 400 50\nBUILD 0 SCOUT\nBUILD 1 WRONG\nBUILD 1 SCOUT\nBUILD 1 SCOUT\nBUILD 2 CRUISER\n"
     "BUILD 3 DREADNOUGHT\nBUILD 3 HAULER\nBUILD 4 HAULER\nRESEARCH 1 2\nRESEARCH 1 1\n"
     "RESEARCH 1 1\nCOLONY 6 1 1\nCOLONY 6 2 2\nCOLONY 1 2 10\nQUERY SHIPS\n"
     "QUERY COLONIES\nSTATS\n"),
]

ERRORS = [
    ("17_err_syntax_args", "error_handling", "arity, type and mode errors on every verb",
     "INIT 100 100\nBUILD\nBUILD 1\nBUILD 1 SCOUT EXTRA\nINIT\nINIT 1\nINIT one two\nRESEARCH\n"
     "RESEARCH x y\nCOLONY 1 2\nRAID 1\nQUERY\nQUERY SHIPZ\nQUERY SHIPS TOP x\n"
     "QUERY SHIPS CLASS\nQUERY SHIPS CLASS 5\nUNDO extra\nSTATS extra\nQUIT extra\n"),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery commands",
     "UNDO\nSTATS\nQUERY SHIPS\nINIT 200 50\nBUILD 1 SCOUT\nBUILD 1 SCOUT\nRESEARCH 2 2\n"
     "RESEARCH 2 1\nRESEARCH 2 2\nRESEARCH 2 3\nRESEARCH 2 3\nCOLONY 1 1 1\nCOLONY 1 1 2\n"
     "COLONY 2 5 10\nRAID 1 1\nRAID 1 1\nRAID 1 5\nQUERY COLONIES\nUNDO\nUNDO\nUNDO\n"
     "UNDO\nUNDO\nUNDO\nUNDO\nQUERY SHIPS\nSTATS\nQUERY SHIPS TOP 200\n"),
]


def stress_scale():
    rng = random.Random(2026)
    classes = ["SCOUT", "CRUISER", "HAULER", "DREADNOUGHT"]
    lines = ["INIT 900000 900000"]
    sid = 1
    for _ in range(640):
        pick = rng.randrange(10)
        top = max(1, sid - 1)
        if pick <= 3:
            lines.append("BUILD %d %s" % (sid, classes[rng.randrange(4)]))
            sid += 1
        elif pick == 4:
            lines.append("RAID %d %d" % (rng.randint(1, 6), rng.randint(1, top)))
        elif pick == 5:
            lines.append(
                "COLONY %d %d %d"
                % (rng.randint(1, 6), rng.randint(1, top), rng.randint(1, 500))
            )
        elif pick == 6:
            lines.append("RESEARCH %d %d" % (rng.randint(1, 3), rng.randint(1, 3)))
        elif pick == 7:
            lines.append(
                rng.choice(["QUERY SHIPS", "QUERY COLONIES", "QUERY PLANETS", "QUERY TECHS"])
            )
        elif pick == 8:
            lines.append("STATS")
        else:
            lines.append("UNDO")
    lines.append("STATS")
    return lines


def stress_churn():
    rng = random.Random(2026)
    classes = ["SCOUT", "CRUISER", "HAULER", "DREADNOUGHT"]
    lines = ["INIT 800000 400000"]
    sid = 1
    for _ in range(520):
        pick = rng.randrange(7)
        top = max(1, sid - 1)
        if pick == 0:
            lines.append("BUILD %d %s" % (sid, classes[rng.randrange(4)]))
            sid += 1
        elif pick == 1:
            lines.append("RAID %d %d" % (rng.randint(1, 6), rng.randint(1, top)))
        elif pick == 2:
            lines.append("COLONY %d %d %d" % (rng.randint(1, 6), rng.randint(1, top), rng.randint(1, 60)))
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append(rng.choice(["QUERY SHIPS", "QUERY COLONIES", "QUERY SHIPS TOP 5"]))
        elif pick == 5:
            lines.append("RESEARCH %d %d" % (rng.randint(1, 3), rng.randint(1, 3)))
        else:
            lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATS")
    return lines


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", "minimal init-build-query-stats session",
                  "INIT 1200 500\nBUILD 7 CRUISER\nQUERY SHIPS\nSTATS\nQUIT\nQUERY SHIPS\n"))
    cases.append(("02_smoke_workflow", "smoke", "end-to-end build, research, colony, raid, undo",
                  "INIT 3000 400\nBUILD 1 SCOUT\nBUILD 2 HAULER\nRESEARCH 1 1\nCOLONY 1 1 30\n"
                  "RAID 2 2\nQUERY COLONIES\nSTATS\nUNDO\nSTATS\nQUERY TECHS\n"))
    for item in FUNCTIONAL:
        cases.append(item)
    cases.append(("11_edge_empty", "boundary", "whitespace-only stdin yields no output", None))
    for item in BOUNDARY:
        cases.append(item)
    for item in CONTROL:
        cases.append(item)
    for item in ERRORS:
        cases.append(item)
    cases.append(("19_stress_scale", "stress", "640 deterministic mixed-scale operations",
                  stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "520 interleaved churn, undo and query operations", stress_churn()))
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p109_space_exploration_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, payload in build_cases():
        path = os.path.join(CASES, cid + ".in")
        if payload is None:
            payload = "\n   \n\t\n \t \n"
            text = payload
        elif isinstance(payload, list):
            text = "\n".join(payload) + "\n"
        else:
            text = payload
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 4000 if tag == "stress" else 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
