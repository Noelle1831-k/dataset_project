"""Generate deterministic semantic-preservation cases and manifest."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)


def block(text):
    return text.strip("\n") + "\n" if text.strip() else ""


def functional_cases():
    cases = []
    cases.append((
        "03_func_crud_update",
        "Create, read and update meeting titles and dates.",
        """
SET m1 20260105 Planning
SET m2 20260106 Review
SET m1 20260107 Planning2
LIST ALL
SET m1 20260107 Planning3
STATS 20260101 20260131
""",
    ))
    cases.append((
        "04_func_attendees_duplicates",
        "Attendee weights feed scores and duplicate names are rejected.",
        """
SET a 20260201 Board
JOIN a alice chair 4
JOIN a bob member 2
JOIN a carol observer 1
JOIN a alice member 9
JOIN a dave member 3
TOP 2
STATS 20260201 20260201
""",
    ))
    cases.append((
        "05_func_notes_aggregation",
        "Notes aggregate minutes and duration into ranking scores.",
        """
SET n1 20260301 Sync
NOTE n1 agenda 10 15
NOTE n1 risks 5 8
NOTE n1 decisions 20 12
JOIN n1 zoe lead 5
TOP 1
STATS 20260301 20260301
LIST OPEN
""",
    ))
    cases.append((
        "06_func_close_and_undo",
        "Closing locks a meeting and undo restores the open state.",
        """
SET c1 20260401 Launch
JOIN c1 amy lead 5
NOTE c1 scope 30 45
CLOSE c1
JOIN c1 ben member 2
NOTE c1 late 3 4
UNDO
JOIN c1 ben member 2
NOTE c1 late 3 4
CLOSE c1
""",
    ))
    cases.append((
        "07_func_list_filters",
        "OPEN, CLOSED and ALL filters plus date/id ordering.",
        """
SET b 20260502 Beta
SET a 20260502 Alpha
SET c 20260501 Gamma
CLOSE b
CLOSE c
LIST ALL
LIST CLOSED
LIST OPEN
""",
    ))
    cases.append((
        "08_func_top_tiebreaks",
        "TOP uses score, date ascending and id ascending.",
        """
SET t2 20260602 Two
SET t1 20260602 One
SET t3 20260601 Three
JOIN t2 x chair 2
JOIN t1 y chair 2
JOIN t3 z chair 2
TOP 3
TOP 1
""",
    ))
    cases.append((
        "09_func_stats_range",
        "Inclusive date range statistics with floor mean.",
        """
SET r1 20260701 First
SET r2 20260702 Second
SET r3 20260703 Third
JOIN r1 a m 9
JOIN r2 b m 4
NOTE r2 topic 7 9
CLOSE r1
CLOSE r3
STATS 20260701 20260702
STATS 20260702 20260702
STATS 20260703 20260703
""",
    ))
    cases.append((
        "10_func_cross_command_undo",
        "Repeated undo replays across create, join, note and close.",
        """
SET x 20260801 Cross
JOIN x a lead 3
NOTE x plan 8 12
SET x 20260802 Cross2
CLOSE x
UNDO
UNDO
LIST ALL
TOP 2
STATS 20260801 20260831
""",
    ))
    return cases


def boundary_cases():
    cases = []
    cases.append((
        "11_edge_empty",
        "Empty and whitespace-only input exits cleanly.",
        "   \n\n\t\n",
    ))
    cases.append((
        "12_edge_thresholds",
        "Exact lower and upper bounds for dates, weights, minutes and duration.",
        """
SET lo 1 Min
SET hi 99999999 Max
JOIN lo a r 1
JOIN lo b r 9
NOTE lo low 1 1
NOTE lo high 600 600
JOIN lo c r 0
JOIN lo d r 10
NOTE lo zero 0 1
NOTE lo over 601 1
SET bad 100000000 TooLate
STATS 1 99999999
TOP 64
""",
    ))
    cases.append((
        "13_edge_zero_neg_extremes",
        "Zero, negative and signed extremes are rejected with recovery.",
        """
SET z 0 Zero
SET z -4 Negative
JOIN z a r -2
NOTE z topic -3 5
TOP -1
STATS 5 1
UNDO
SET good 42 Fine
JOIN good a r 2
TOP -1
""",
    ))
    cases.append((
        "14_edge_single_and_ties",
        "Single meeting and exact score/date/id ties.",
        """
SET solo 20260909 Solo
JOIN solo a chair 1
NOTE solo one 1 1
TOP 9
LIST ALL
SET z2 20260910 Tie
SET z1 20260910 Tie
JOIN z2 x chair 1
JOIN z1 y chair 1
TOP 3
LIST ALL
STATS 20260910 20260910
""",
    ))
    return cases


def control_cases():
    cases = []
    cases.append((
        "15_cf_early_exits",
        "Validation guards reject before mutation and later commands recover.",
        """
SET a 20261001 Good
SET a bad Good
SET !bad 20261001 Good
JOIN a
JOIN a u
JOIN a u role 2
JOIN a v role 2
NOTE a t x 4
NOTE a t 4 x
NOTE a t 4 4
LIST nope
TOP
TOP 2
STATS 20261001
STATS 20261001 20261001
""",
    ))
    cases.append((
        "16_cf_alternating",
        "Alternating invalid and valid branches exercise continue/break paths.",
        """
SET m 20261101 One
SET m 20261101 Two
SET n 20261102 Three
JOIN m aa lead 1
JOIN m aa lead 2
JOIN m bb lead 2
NOTE m t1 3 5
NOTE m t1 4 6
NOTE m t2 4 6
CLOSE n
UNDO
CLOSE n
UNDO
CLOSE n
TOP 5
LIST CLOSED
""",
    ))
    return cases


def error_cases():
    cases = []
    cases.append((
        "17_err_syntax_args",
        "Malformed arity, numbers, identifiers, words and scopes.",
        """
SET
SET m
SET m 20261201
SET m nope Title
SET m 0 Title
SET bad! 20261201 Title
JOIN
JOIN m only
JOIN m only role
JOIN m only role nope
NOTE m topic 1
NOTE m topic 1 nope
NOTE bad! topic 1 2
LIST
LIST open
TOP
TOP abc
STATS 1
STATS abc 2
""",
    ))
    cases.append((
        "18_err_domain_recovery",
        "Missing, duplicate, closed and empty-history errors followed by recovery.",
        """
UNDO
SET m 20261205 Minutes
JOIN m alice lead 2
JOIN m alice lead 3
NOTE m plan 5 8
NOTE m plan 6 9
JOIN absent bob member 2
NOTE absent plan 1 2
CLOSE absent
CLOSE m
JOIN m late member 1
NOTE m late 2 3
CLOSE m
UNDO
LIST OPEN
TOP 3
""",
    ))
    return cases


def stress_scale():
    lines = []
    for index in range(1, 21):
        mid = "s%02d" % index
        lines.append("SET %s %d Scale%d" % (mid, 20260100 + index, index))
    for index in range(1, 21):
        mid = "s%02d" % index
        for slot in range(4):
            lines.append("JOIN %s u%d role%d %d" % (mid, slot, slot, 1 + (slot + index) % 9))
    for index in range(1, 21):
        mid = "s%02d" % index
        for slot in range(20):
            minutes = 1 + (slot * 3 + index) % 20
            duration = 2 + (slot * 5 + index) % 40
            lines.append("NOTE %s topic%d %d %d" % (mid, slot, minutes, duration))
    for index in range(1, 21):
        lines.append("CLOSE s%02d" % index)
    for step in range(80):
        mode = step % 5
        if mode == 0:
            lines.append("LIST ALL")
        elif mode == 1:
            lines.append("TOP 10")
        elif mode == 2:
            lines.append("STATS 20260101 20261231")
        elif mode == 3:
            lines.append("LIST CLOSED")
        else:
            lines.append("TOP 20")
    return "19_stress_scale", "stress", "600 deterministic commands across create, join, note, close and queries.", "\n".join(lines) + "\n"


def stress_churn():
    lines = []
    for index in range(1, 13):
        lines.append("SET c%02d %d Churn%d" % (index, 20260200 + index, index))
    for step in range(120):
        index = 1 + step % 12
        mid = "c%02d" % index
        title = RNG.choice(["Focus", "Review", "Retro", "Plan", "Ship"])
        lines.append("SET %s %d %s%d" % (mid, 20260200 + index + (step % 4), title, step))
    for step in range(80):
        index = 1 + step % 12
        lines.append("JOIN c%02d person%d member%d %d" % (index, step, step, 1 + step % 9))
    for step in range(80):
        index = 1 + step % 12
        lines.append("NOTE c%02d item%d %d %d" % (index, step, 1 + step % 15, 1 + step % 25))
    for step in range(30):
        index = 1 + step % 12
        lines.append("CLOSE c%02d" % index)
    for step in range(20):
        mode = step % 4
        if mode == 0:
            lines.append("TOP 8")
        elif mode == 1:
            lines.append("LIST ALL")
        elif mode == 2:
            lines.append("STATS 20260201 20261231")
        else:
            lines.append("UNDO")
    for step in range(20):
        mode = step % 5
        if mode == 0:
            lines.append("JOIN c%02d person-new member 3" % (1 + step % 12))
        elif mode == 1:
            lines.append("NOTE c%02d item-new 3 4" % (1 + step % 12))
        elif mode == 2:
            lines.append("SET c%02d 0 Broken" % (1 + step % 12))
        elif mode == 3:
            lines.append("TOP 0")
        else:
            lines.append("LIST BAD")
    return "20_stress_adversarial_churn", "stress", "Mixed updates, joins, notes, closes, undos, queries and errors.", "\n".join(lines) + "\n"


def infer_tag(case_id):
    if case_id.startswith(("03_", "04_", "05_", "06_", "07_", "08_", "09_", "10_")):
        return "functional"
    if case_id.startswith(("11_", "12_", "13_", "14_")):
        return "boundary"
    if case_id.startswith(("15_", "16_")):
        return "control_flow"
    if case_id.startswith(("17_", "18_")):
        return "error_handling"
    return "smoke"


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    cases.append(("01_smoke_basic", "smoke", "One meeting through join, note, ranking and stats.", """
SET m1 20260110 Kickoff
JOIN m1 alice chair 3
JOIN m1 bob scribe 2
NOTE m1 agenda 15 20
TOP 3
STATS 20260101 20260131
LIST ALL
""" ))
    cases.append(("02_smoke_workflow", "smoke", "Two meetings, close, list and undo.", """
SET m1 20260111 Alpha
SET m2 20260112 Beta
JOIN m1 a lead 4
NOTE m1 plan 10 12
CLOSE m1
JOIN m2 b lead 2
NOTE m2 plan 5 6
TOP 2
LIST ALL
UNDO
LIST OPEN
""" ))
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(stress_scale())
    cases.append(stress_churn())

    manifest_cases = []
    for case_data in cases:
        if len(case_data) == 3:
            case_id, description, text = case_data
            tag = infer_tag(case_id)
        else:
            case_id, tag, description, text = case_data
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(block(text))
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 4000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p327_office_meeting_minutes_recorder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    main()
