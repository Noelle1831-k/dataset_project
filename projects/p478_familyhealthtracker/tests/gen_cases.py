#!/usr/bin/env python3
"""Generate all deterministic FamilyHealthTracker semantic test cases."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
TASK_ID = "p478_familyhealthtracker"


def case(cid, tag, description, text):
    return {
        "id": cid,
        "tag": tag,
        "description": description,
        "text": text.rstrip("\n") + "\n",
    }


def core_cases():
    return [
        case("01_smoke_basic", "smoke", "Create a profile and print its health snapshot", """
MEMBER ADD M1 Alice 34
VITAL M1 W 680
VITAL M1 H 165
VITAL M1 SYS 116
VITAL M1 DIA 76
REPORT M1
"""),
        case("02_smoke_workflow", "smoke", "Family goals, events, completion, and ranking", """
MEMBER ADD A1 Ana 40
MEMBER ADD K1 Kid 9
GOAL A1 W 650 120
GOAL K1 H 140 200
EVENT V1 A1 30 M 45
EVENT X1 K1 12 X 60
COMPLETE X1 12
REPORT A1
REPORT K1
REPORT ALL
REPORT TOP H 2
"""),
        case("03_func_member_crud", "functional", "Member add, update, delete, restore, and duplicate guard", """
MEMBER ADD A Alice 30
MEMBER ADD B Bob 12
MEMBER SET A Alicia 31
REPORT A
MEMBER DEL B
REPORT B
UNDO
REPORT B
MEMBER ADD B Bobby 13
MEMBER ADD B Duplicate 9
"""),
        case("04_func_vitals_bmi", "functional", "Latest vital replacement and integer BMI recomputation", """
MEMBER ADD M1 Mia 28
VITAL M1 W 680
VITAL M1 H 170
REPORT M1
VITAL M1 W 750
REPORT M1
VITAL M1 H 165
VITAL M1 SYS 122
VITAL M1 DIA 79
REPORT M1
"""),
        case("05_func_bp_goals", "functional", "Blood-pressure classes and goal status aggregation", """
MEMBER ADD N1 Normal 30
MEMBER ADD E1 Elevated 40
MEMBER ADD H1 High 50
MEMBER ADD X1 Partial 20
VITAL N1 SYS 118
VITAL N1 DIA 78
VITAL E1 SYS 125
VITAL E1 DIA 75
VITAL H1 SYS 145
VITAL H1 DIA 95
VITAL X1 SYS 121
GOAL N1 SYS 125 10
GOAL H1 SYS 140 20
GOAL X1 DIA 80 30
GOAL E1 W 700 40
REPORT ALL
REPORT N1
REPORT H1
"""),
        case("06_func_events_next", "functional", "Event ordering, completion transitions, and day guards", """
MEMBER ADD M1 Mark 45
EVENT B2 M1 20 M 30
EVENT A1 M1 10 X 60
EVENT A10 M1 10 R 15
EVENT Z9 M1 10 M 20
REPORT M1
COMPLETE A1 10
REPORT M1
COMPLETE A10 12
REPORT M1
COMPLETE Z9 9
COMPLETE Z9 20
REPORT M1
"""),
        case("07_func_reports_all", "functional", "Global averages, counts, and empty aggregation values", """
MEMBER ADD A Aaa 0
MEMBER ADD B Bbb 20
MEMBER ADD C Ccc 40
MEMBER ADD D Ddd 60
MEMBER ADD E Eee 80
VITAL C W 700
VITAL C H 175
VITAL D SYS 140
VITAL D DIA 90
GOAL C W 690 50
GOAL D SYS 130 60
EVENT Q1 E 80 R 10
EVENT Q2 C 20 X 30
COMPLETE Q2 21
REPORT ALL
REPORT TOP W 3
REPORT TOP SYS 3
"""),
        case("08_func_ranking_ties", "functional", "Multi-key ranking, tie-breaks, limits, and invalid top queries", """
MEMBER ADD C Ccc 30
MEMBER ADD A Aaa 30
MEMBER ADD B Bbb 30
VITAL C W 700
VITAL B W 700
VITAL A W 700
VITAL A H 160
VITAL B H 170
VITAL C H 180
REPORT TOP W 2
REPORT TOP H 9
REPORT TOP SYS 3
REPORT TOP W 0
REPORT TOP Z 2
"""),
        case("09_func_undo_replay", "functional", "Undo each mutation family in reverse order", """
MEMBER ADD A Alice 30
VITAL A W 700
GOAL A W 650 10
EVENT E1 A 7 M 25
COMPLETE E1 8
UNDO
UNDO
UNDO
UNDO
MEMBER SET A Alicia 31
UNDO
MEMBER DEL A
UNDO
REPORT A
"""),
        case("10_func_cross_state", "functional", "Interleaved commands preserve independent state", """
MEMBER ADD P Parent 44
MEMBER ADD K Kid 11
VITAL P W 820
VITAL P H 180
VITAL K H 135
GOAL P W 780 100
GOAL K H 150 300
EVENT P1 P 90 M 60
EVENT K1 K 15 X 45
COMPLETE K1 16
MEMBER DEL K
REPORT P
REPORT K
REPORT ALL
REPORT TOP H 2
"""),
        case("13_edge_empty", "boundary", "Whitespace-only stdin yields no output", """
   
\t
""" ),
        case("14_edge_thresholds", "boundary", "Exact BP, metric range, goal equality, and duration boundaries", """
MEMBER ADD A Edge 10
VITAL A SYS 120
VITAL A DIA 70
MEMBER ADD B Edge 20
VITAL B SYS 119
VITAL B DIA 80
MEMBER ADD C Edge 30
VITAL C SYS 130
VITAL C DIA 70
MEMBER ADD D Edge 40
VITAL D SYS 60
VITAL D DIA 30
MEMBER ADD E Edge 50
VITAL E W 200
VITAL E W 3000
VITAL E H 50
VITAL E H 250
VITAL E SYS 260
VITAL E DIA 160
GOAL E W 3000 1000
GOAL E H 250 0
EVENT Z1 E 0 M 5
EVENT Z2 E 1000 R 240
COMPLETE Z1 0
REPORT A
REPORT B
REPORT C
REPORT D
REPORT E
"""),
        case("15_edge_zero_neg_extremes", "boundary", "Zero ages/days, signed tokens, and domain extremes", """
MEMBER ADD Z Zero 0
VITAL Z W +200
VITAL Z W -200
GOAL Z H 50 0
EVENT E Z 0 M 5
COMPLETE E 0
MEMBER SET Z Zero -5
MEMBER ADD N Neg 121
VITAL Z SYS 59
VITAL Z DIA 161
REPORT Z
"""),
        case("16_edge_single_and_ties", "boundary", "Single-member event ID ties and one-row rankings", """
MEMBER ADD S Solo 50
EVENT T2 S 5 M 10
EVENT T1 S 5 X 20
EVENT T10 S 5 R 5
REPORT S
REPORT TOP W 1
COMPLETE T10 5
REPORT S
"""),
        case("17_cf_early_exits", "control_flow", "Guard clauses, unknown subcommands, and recovery", """
REPORT
MEMBER
MEMBER FOO
MEMBER ADD Q Qqq 20
VITAL Q W 650
REPORT Q
REPORT Q extra
UNDO extra
MEMBER SET Q Qqq 21
UNDO
REPORT Q
"""),
        case("18_cf_loop_continue_break", "control_flow", "Long alternating valid and invalid command stream", """
MEMBER ADD L Loop 30
BAD
VITAL L W 700
VITAL L W 100
MEMBER ADD L Dup 20
VITAL L H 170
REPORT L
VITAL L Z 100
GOAL L W 690 10
GOAL L W 700 11
REPORT L
COMPLETE NOPE 1
EVENT L1 L 2 M 30
COMPLETE L1 3
REPORT L
UNDO
REPORT L
"""),
        case("19_cf_quit_blanks", "control_flow", "Blank lines and QUIT stop trailing commands", """
   
MEMBER ADD Q Quit 20

VITAL Q W 600
BADCMD

REPORT Q
QUIT
MEMBER ADD LATE Late 30
REPORT LATE
"""),
        case("20_err_syntax_args", "error_handling", "Malformed arity, numeric tokens, and report modes", """
MEMBER ADD M1
MEMBER ADD M1 Al ice 30
MEMBER ADD M1 Al 3x
MEMBER ADD M1 Al 30
VITAL M1 W 70x
GOAL M1 W 700
EVENT E1 M1 2 Q 20
COMPLETE
UNDO now
member add X Xxx 20
REPORT TOP W
REPORT TOP W 51
REPORT TOP Z 2
REPORT ALL extra
"""),
        case("21_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery operations", """
MEMBER ADD M1 Maria 40
MEMBER ADD M1 Maria 41
MEMBER ADD bad-id Maria 40
MEMBER ADD M2 9Name 20
MEMBER ADD M3 Name 130
MEMBER SET NOPE Nobody 20
MEMBER DEL NOPE
VITAL NOPE W 700
VITAL M1 Z 100
VITAL M1 W 199
GOAL M1 W 3001 10
GOAL M1 W 700 1001
EVENT E0 M1 1001 M 20
EVENT E1 M1 20 Z 20
EVENT E2 M1 20 M 4
EVENT E3 M1 20 M 20
EVENT E3 M1 21 M 20
COMPLETE E3 19
COMPLETE E3 20
VITAL M1 W 700
MEMBER DEL M1
REPORT M1
REPORT ALL
"""),
        case("22_err_missing_recovery", "error_handling", "Missing IDs and empty undo recover without losing state", """
REPORT GHOST
VITAL GHOST W 700
MEMBER SET GHOST Ghost 20
MEMBER DEL GHOST
EVENT EV GHOST 10 M 30
COMPLETE EV 10
UNDO
REPORT ALL
MEMBER ADD R Real 30
VITAL R W 650
GOAL R W 640 40
EVENT R1 R 25 X 30
COMPLETE R1 26
REPORT R
"""),
    ]


def stress_scale():
    rnd = random.Random(2026)
    lines = []
    for i in range(10):
        lines.append("MEMBER ADD M%d Member%d %d" % (i, i, 18 + i * 3))
    open_events = []
    for j in range(610):
        pick = rnd.randrange(100)
        mid = "M" + str(rnd.randrange(10))
        if pick < 8:
            lines.append("MEMBER SET %s Member%s %d" % (mid, mid[1:], rnd.randrange(0, 121)))
        elif pick < 42:
            kind = rnd.choice(["W", "H", "SYS", "DIA"])
            value = {"W": rnd.randrange(200, 3001), "H": rnd.randrange(50, 251),
                     "SYS": rnd.randrange(60, 261), "DIA": rnd.randrange(30, 161)}[kind]
            lines.append("VITAL %s %s %d" % (mid, kind, value))
        elif pick < 55:
            kind = rnd.choice(["W", "H", "SYS", "DIA"])
            value = {"W": rnd.randrange(200, 3001), "H": rnd.randrange(50, 251),
                     "SYS": rnd.randrange(60, 261), "DIA": rnd.randrange(30, 161)}[kind]
            lines.append("GOAL %s %s %d %d" % (mid, kind, value, rnd.randrange(0, 1001)))
        elif pick < 68:
            eid = "E" + str(j)
            day = rnd.randrange(0, 50)
            etype = rnd.choice(["M", "X", "R"])
            lines.append("EVENT %s %s %d %s %d" % (eid, mid, day, etype,
                                                     rnd.randrange(5, 241)))
            open_events.append((eid, day))
        elif pick < 77 and open_events:
            pos = rnd.randrange(len(open_events))
            eid, day = open_events.pop(pos)
            lines.append("COMPLETE %s %d" % (eid, day + rnd.randrange(0, 5)))
        elif pick < 88:
            lines.append("REPORT " + mid)
        elif pick < 94:
            lines.append("REPORT ALL")
        elif pick < 98:
            lines.append("REPORT TOP %s %d" % (rnd.choice(["W", "H", "SYS", "DIA"]),
                                                rnd.randrange(1, 51)))
        else:
            lines.append("UNDO")
    return "\n".join(lines) + "\n"


def stress_churn():
    rnd = random.Random(2026)
    lines = []
    for i in range(8):
        lines.append("MEMBER ADD C%d Child%d %d" % (i, i, 8 + i))
    temp = 0
    open_events = []
    for j in range(500):
        pick = rnd.randrange(100)
        mid = "C" + str(rnd.randrange(8))
        if pick < 10:
            lines.append("MEMBER ADD T%d Temp%d %d" % (temp, temp, rnd.randrange(1, 90)))
            temp += 1
        elif pick < 20 and temp > 0:
            victim = "T" + str(rnd.randrange(temp))
            lines.append("MEMBER DEL " + victim)
        elif pick < 28:
            lines.append("UNDO")
        elif pick < 51:
            kind = rnd.choice(["W", "H", "SYS", "DIA"])
            value = {"W": rnd.randrange(200, 3001), "H": rnd.randrange(50, 251),
                     "SYS": rnd.randrange(60, 261), "DIA": rnd.randrange(30, 161)}[kind]
            lines.append("VITAL %s %s %d" % (mid, kind, value))
        elif pick < 62:
            lines.append("GOAL %s %s %d %d" % (mid, rnd.choice(["W", "H", "SYS", "DIA"]),
                                                rnd.randrange(200, 3001),
                                                rnd.randrange(0, 1001)))
        elif pick < 74:
            eid = "Q" + str(j)
            day = rnd.randrange(0, 40)
            lines.append("EVENT %s %s %d %s %d" % (eid, mid, day,
                                                     rnd.choice(["M", "X", "R"]),
                                                     rnd.randrange(5, 241)))
            open_events.append((eid, day))
        elif pick < 82 and open_events:
            pos = rnd.randrange(len(open_events))
            eid, day = open_events.pop(pos)
            lines.append("COMPLETE %s %d" % (eid, day))
        elif pick < 90:
            lines.append("REPORT " + mid)
        elif pick < 95:
            lines.append("REPORT ALL")
        elif pick < 98:
            lines.append("REPORT TOP H 4")
        else:
            lines.append("COMPLETE Q%d 0" % rnd.randrange(max(1, j + 1)))
    return "\n".join(lines) + "\n"


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = core_cases()
    cases.append(case("23_stress_scale", "stress",
                      "610 mixed deterministic operations with reports and undo",
                      stress_scale()))
    cases.append(case("24_stress_adversarial_churn", "stress",
                      "500 interleaved create/update/delete/undo/query operations",
                      stress_churn()))
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in cases:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as handle:
            handle.write(item["text"])
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
