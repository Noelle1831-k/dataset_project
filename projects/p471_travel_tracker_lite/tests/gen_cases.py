#!/usr/bin/env python3
"""Deterministic generator for the Travel Tracker Lite semantic test suite.

Writes tests/cases/*.in plus tests/manifest.json (oracle .out files are
produced later by smoke_runner.py --record-oracle).
"""

import json
import os
from random import Random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
RNG = Random(2026)
CASES = []


def add(cid, tag, desc, text):
    CASES.append({"id": cid, "tag": tag, "description": desc, "text": text})


def named(prefix, count):
    return ["%s%d" % (prefix, i) for i in range(1, count + 1)]


add("01_smoke_basic", "smoke", "Two adds, unfiltered listing, stats and a QUIT early exit.",
    """ADD T1 Paris 900 905 120000 70 museum
ADD T2 Kyoto 1010 1016 250000 88 food,onsen
LIST ALL
STATS
QUIT
ADD T9 Ignored 1000 1000 1 1
""")

add("02_smoke_workflow", "smoke", "Full create/update/rank/delete/undo/stats workflow.",
    """ADD A1 Rome 980 990 90000 60 art
ADD A2 Oslo 1005 1009 180000 77 hike
UPD A1 130000 85
LIST ALL
TOP 2
DEL A2
LIST ALL
UNDO 1
STATS
""")

add("03_func_add_activities", "functional", "Activity lists, duplicate id rejection and flagged sweep.",
    """ADD B1 Lima 700 704 40000 55 surf,food,art
ADD B2 Cairo 1200 1210 500000 92 pyramid,market
ADD B3 Peru 950 960 10000 49 hike
ADD B1 Lima 700 704 1 1 -
LIST ALL
LIST FLAGGED
STATS
""")

add("04_func_update_delete", "functional", "Updates shift rank order; deletes shrink the container.",
    """ADD U1 Bonn 1010 1012 50000 40 walk
ADD U2 Bern 1011 1015 210000 90 ski
ADD U3 Baku 1003 1008 70000 75 food
UPD U1 900000 95
TOP 3
DEL U2
LIST ALL
UPD U3 0 0
STATS
""")

add("05_func_list_filters", "functional", "All five LIST modes over mixed PAST/FUTURE/ACTIVE trips.",
    """ADD F1 Fiji 800 810 10000 80 sun
ADD F2 Faro 999 1001 150000 60 sea
ADD F3 Fukuoka 1000 1000 200000 50 food
ADD F4 Fujairah 1001 1020 300000 45 desert
ADD F5 Flint 1020 1040 9000 99 park
LIST PAST
LIST ACTIVE
LIST FUTURE
LIST FLAGGED
LIST ALL
""")

add("06_func_list_ordering", "functional", "Ordering by start, then end, then id for equal keys.",
    """ADD O3 Osaka 1005 1010 1000 10 a
ADD O1 Osaka 1005 1010 2000 20 b
ADD O2 Osaka 1005 1008 3000 30 c
ADD O4 Osaka 1004 1030 4000 40 d
ADD O5 Osaka 1005 1010 5000 50 e
LIST ALL
""")

add("07_func_top_ranking", "functional", "Score ties resolved by budget then id; k beyond size.",
    """ADD R1 Riga 1000 1004 90000 80 x
ADD R2 Rabat 1001 1005 30000 80 y
ADD R3 Riga 1002 1006 30000 80 z
ADD R4 Rome 1003 1007 120000 95 w
ADD R5 Reno 1004 1008 3000 10 v
TOP 5
TOP 2
TOP 1
TOP 9
""")

add("08_func_undo_rollback", "functional", "Multi-step undo, depth overflow and post-undo writes.",
    """ADD H1 Hilo 900 910 10000 50 a
ADD H2 Hami 1000 1002 20000 60 b
UPD H1 30000 70
DEL H2
TOP 4
UNDO 1
LIST ALL
UNDO 3
LIST ALL
UNDO 4
ADD H3 Hobart 1010 1012 40000 65 c
STATS
""")

add("09_func_stats_report", "functional", "Even/odd medians, outliers and lexicographic favourite activity.",
    """ADD G1 Guam 800 802 10000 10 art,food
ADD G2 Gaborone 900 903 50000 20 food,hike
ADD G3 Genoa 1000 1007 90000 30 hike
ADD G4 Ghent 1010 1014 400000 40 art
ADD G5 Giza 1020 1024 1000000 50 yoga
STATS
DEL G5
STATS
""")

add("10_func_cross_command", "functional", "Interleaved mutations, queries and rollback keep state consistent.",
    """ADD X1 Xian 990 995 30000 60 wall,food
ADD X2 Xalapa 1001 1006 140000 70 coffee
UPD X2 160000 88
TOP 2
UNDO 1
TOP 2
ADD X3 Xenia 1030 1034 5000 45 park
LIST FUTURE
DEL X1
STATS
UNDO 2
LIST ALL
""")

add("11_edge_empty", "boundary", "Whitespace-only stdin yields no output and exit code 0.",
    "\n   \n\t\n     \t   \n\n")

add("12_edge_thresholds", "boundary", "Exact equality sweeps for day, horizon, budget and score edges.",
    """ADD E1 Edge 999 999 200000 50 a
ADD E2 Edge 1000 1000 200000 50 b
ADD E3 Edge 1001 1001 200000 50 c
ADD E4 Edge 1014 1014 200000 50 d
ADD E5 Edge 1015 1015 200000 50 e
ADD E6 Edge 0 0 200001 49 f
ADD E7 Edge 3650 3650 10000000 100 g
ADD E8 Edge 1000 999 5 5 h
ADD E9 Edge 0 3650 0 0 i
LIST FLAGGED
STATS
""")

add("13_edge_zero_neg_extremes", "boundary", "Zero values, signed input and negative-domain rejections.",
    """ADD Z1 Zero 0 0 0 0 -
ADD Z2 Zero 1000 1000 +0 -0 z
UPD Z1 -5 0
UPD Z2 0 -1
ADD Z3 Zero -1 5 100 50 neg
ADD Z4 Zero 5 -1 100 50 neg
ADD Z5 Zero 5 6 -100 50 neg
ADD Z6 Zero 5 6 100 101 neg
ADD Z7 Zero 5 6 100 50 -
LIST ALL
STATS
""")

add("14_edge_single_and_ties", "boundary", "Single-record container plus full tie on every ranking key.",
    """ADD S1 Solo 1000 1000 50000 50 only
TOP 1
TOP 64
LIST ALL
LIST FLAGGED
STATS
ADD S2 Solo 1000 1000 50000 50 only
ADD S3 Solo 1000 1000 50000 50 only
TOP 3
""")

add("15_edge_capacity_limit", "boundary", "Sixty-four trip capacity wall, rollback and refill.",
    "\n".join(
        "ADD CAP%d Town%d %d %d 1000 %d a" % (i, i % 7, i, i + 3, i % 101)
        for i in range(1, 66)
    ) + "\nLIST ALL\nUNDO 64\nADD CAP66 Town1 10 20 5000 60 b\nSTATS\n")

add("16_cf_early_exits", "control_flow", "Unknown verbs, guard exits and a mid-stream QUIT sentinel.",
    """FOO bar
ADD
ADD Q1 Qtown 1000 1005 1000 50 a
UPD Q1 1000
LIST
TOP 0
TOP -1
STATS extra
LIST ALL
QUIT now please
ADD Q2 Never 1 2 3 4 a
""")

add("17_cf_loop_scans", "control_flow", "Alternating scans and filters exercise continue/break paths.",
    """ADD L1 Lviv 700 705 20000 30 art
ADD L2 Lyon 900 904 40000 65 food
ADD L3 Lagos 1001 1003 300000 90 sun
ADD L4 Lund 1010 1019 1000 20 ski
LIST PAST
LIST FUTURE
LIST ACTIVE
LIST FLAGGED
TOP 3
DEL L3
LIST FLAGGED
UNDO 1
LIST ALL
TOP 2
STATS
""")

add("18_err_syntax_args", "error_handling", "Arity, unknown verb and mode errors never abort the loop.",
    """ADD
ADD onlyid
ADD E1 Eone 1 2 3
UPD E1 5
DEL
UNDO 1 2
LIST SOMETIMES
TOP abc
STATS now
FOO
HELP
ADD OK1 Otown 10 20 3000 40 a
LIST ALL
""")

add("19_err_domain_recovery", "error_handling", "Domain validation failures followed by valid recovery commands.",
    """ADD !bad Dest 1 2 3 4 a
ADD G1 bad!dest 1 2 3 4 a
ADD G2 Good 3000 4000 100 50 a
ADD G3 Good 10 5 100 50 a
ADD G4 Good 10 20 20000000 50 a
ADD G5 Good 10 20 100 500 a
ADD G6 Good 10 20 100 50 bad!act
ADD G7 Good 10 20 100 50 a,a
UPD G2 99999999 50
UPD nobody 10 20
DEL missing
ADD G8 Good 1000 1002 70000 55 food,food
LIST ALL
STATS
UNDO 2
TOP 2
""")

add("20_err_capacity_undo", "error_handling", "Undo argument abuse plus a duplicate-id spike.",
    """UNDO
UNDO 0
UNDO -3
UNDO abc
UNDO 5
ADD N1 Nome 1000 1002 1000 50 a
UNDO 5
ADD N1 Nome 1000 1002 1000 50 a
UNDO 2
UNDO 1
UNDO 1
UNDO 1
LIST ALL
STATS
""")


def stress_scale():
    lines = []
    dests = ["Paris", "Oslo", "Lima", "Cairo", "Kyoto", "Rome", "Perth", "Dakar"]
    acts = ["food", "art", "hike", "surf", "museum", "onsen", "market", "ski"]
    for i in range(1, 49):
        start = RNG.randint(0, 1400)
        dur = RNG.randint(0, 20)
        lines.append("ADD S%d %s %d %d %d %d %s" % (
            i, RNG.choice(dests), start, start + dur, RNG.randint(0, 400000),
            RNG.randint(0, 100), RNG.choice(acts)))
    step = 0
    while len(lines) < 600:
        pick = step % 10
        step += 1
        tid = "S%d" % RNG.randint(1, 48)
        if pick < 3:
            lines.append("UPD %s %d %d" % (tid, RNG.randint(0, 400000), RNG.randint(0, 100)))
        elif pick < 5:
            lines.append("LIST " + RNG.choice(["ALL", "PAST", "FUTURE", "ACTIVE", "FLAGGED"]))
        elif pick < 7:
            lines.append("TOP %d" % RNG.randint(1, 24))
        elif pick < 8:
            lines.append("UNDO %d" % RNG.randint(1, 4))
        elif pick < 9:
            lines.append("DEL %s" % tid)
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def stress_churn():
    lines = []
    known = []
    for i in range(1, 141):
        tid = "C%d" % i
        start = RNG.randint(0, 1200)
        end = start + RNG.randint(0, 15)
        budget = RNG.choice([0, 5000, 200000, 200001, 400000, 10000000])
        score = RNG.choice([0, 49, 50, 80, 100])
        acts = RNG.choice(["-", "food", "art,hike", "museum,food,onsen"])
        if RNG.randint(0, 11) == 0:
            lines.append("ADD %s Town %d %d %d 101 %s" % (tid, start, end, budget, acts))
        else:
            lines.append("ADD %s Town %d %d %d %d %s" % (tid, start, end, budget, score, acts))
            known.append(tid)
        step = RNG.randint(0, 5)
        if step == 0 and known:
            lines.append("UPD %s %d %d" % (RNG.choice(known),
                                           RNG.randint(0, 500000), RNG.randint(0, 100)))
        elif step == 1 and known:
            victim = RNG.choice(known)
            lines.append("DEL %s" % victim)
            known.remove(victim)
        elif step == 2:
            lines.append("UNDO %d" % RNG.randint(1, 4))
        elif step == 3:
            lines.append("LIST " + RNG.choice(["ALL", "PAST", "FUTURE", "ACTIVE", "FLAGGED"]))
        elif step == 4:
            lines.append("TOP %d" % RNG.choice([1, 3, 10, 64]))
        else:
            lines.append("ZZZ junk")
    lines.append("STATS")
    return "\n".join(lines) + "\n"


add("21_stress_scale", "stress", "Six hundred deterministic mixed commands over forty-eight trips.",
    stress_scale())
add("22_stress_adversarial_churn", "stress", "Interleaved add/del/undo/query churn with injected faults.",
    stress_churn())


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for case in CASES:
        in_file = "cases/%s.in" % case["id"]
        with open(os.path.join(BASE, in_file), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        entries.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_file,
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p471_travel_tracker_lite",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
