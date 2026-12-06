#!/usr/bin/env python3
"""Deterministic semantic-preservation suite for the SocialSkills CLI."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SKILLS = ["communication", "empathy", "listening"]

CASES = []


def add(cid, tag, desc, lines):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": desc,
        "lines": lines,
    })


add("01_smoke_basic", "smoke", "Create members, log practice, rank and report.",
    ["USER alice Alice", "USER bob Bob", "LOG alice communication 55",
     "SCORE bob empathy -30", "GOAL alice communication 250", "TOP 3 communication", "STATS"])

add("02_smoke_workflow", "smoke", "Full lifecycle including delete and rollback.",
    ["USER dana Dana", "USER eric Eric", "LOG dana listening 90", "LOG eric empathy 40",
     "GOAL eric empathy 240", "TOP 2 listening", "DEL dana", "UNDO 1", "TOP 1 listening",
     "STATS"])

add("03_func_user_crud", "functional", "Create, duplicate rejection, delete and restore.",
    ["USER a1 Ann", "USER b2 Ben", "USER a1 Ann", "USER c3 Cid", "DEL b2", "DEL b2",
     "TOP 5 communication", "UNDO 1", "TOP 5 communication", "STATS"])

add("04_func_score_clamp", "functional", "Signed score deltas clamp at both bounds.",
    ["USER s1 Sam", "SCORE s1 communication 100", "SCORE s1 communication 100",
     "SCORE s1 communication 100", "SCORE s1 empathy -100", "SCORE s1 listening -100",
     "SCORE s1 listening 50", "TOP 2 communication", "TOP 2 listening", "STATS"])

add("05_func_log_progress", "functional", "Minutes convert to score gains and xp.",
    ["USER l1 Lea", "LOG l1 communication 9", "LOG l1 communication 10", "LOG l1 empathy 600",
     "LOG l1 listening 125", "TOP 3 empathy", "STATS", "UNDO 2", "STATS"])

add("06_func_goal_tracking", "functional", "Goal definition, achievement and clearing.",
    ["USER g1 Gus", "GOAL g1 communication 200", "GOAL g1 empathy 300",
     "GOAL g1 listening 500", "SCORE g1 empathy 100", "LOG g1 listening 400",
     "STATS", "GOAL g1 empathy 0", "STATS"])

add("07_func_ranking_ties", "functional", "Multi-key ranking with xp and uid tie breaks.",
    ["USER t1 Tom", "USER t2 Tim", "USER t3 Tam", "SCORE t1 empathy 40",
     "SCORE t2 empathy 40", "LOG t2 listening 50", "LOG t3 empathy 0",
     "SCORE t3 empathy 40", "TOP 3 empathy", "TOP 2 empathy"])

add("08_func_undo_replay", "functional", "Stacked undo replays inverse states newest first.",
    ["USER u1 Uma", "LOG u1 empathy 100", "SCORE u1 empathy 20", "GOAL u1 empathy 260",
     "UNDO 1", "STATS", "UNDO 2", "STATS", "UNDO 10", "STATS"])

add("09_func_delete_restore", "functional", "Delete removes derived aggregates and undo rebuilds.",
    ["USER d1 Dee", "USER d2 Dot", "LOG d1 communication 200", "LOG d2 communication 300",
     "GOAL d1 communication 300", "STATS", "DEL d1", "STATS", "UNDO 1", "STATS"])

add("10_func_stats_aggregate", "functional", "Averages use floor division over live members.",
    ["USER a1 A", "USER a2 B", "USER a3 C", "SCORE a1 communication 50",
     "SCORE a2 communication -50", "SCORE a3 empathy 70", "LOG a3 listening 25",
     "GOAL a1 communication 260", "GOAL a2 empathy 100", "STATS"])

add("11_edge_empty", "boundary", "Empty input and blank-only input terminate silently.",
    [])

add("12_edge_thresholds", "boundary", "Exact equality at goal, clamp, arity and range bounds.",
    ["USER e1 Ed", "GOAL e1 communication 200", "SCORE e1 communication 0",
     "SCORE e1 empathy 100", "GOAL e1 empathy 300", "SCORE e1 listening -100",
     "GOAL e1 listening 100", "SCORE e1 listening 100", "LOG e1 communication 1",
     "LOG e1 communication 600", "TOP 1 communication", "TOP 100 communication", "STATS"])

add("13_edge_zero_neg_extremes", "boundary", "Zero deltas, negatives, extremes and clearing goals.",
    ["USER z1 Zed", "SCORE z1 communication 0", "SCORE z1 communication -100",
     "SCORE z1 empathy -100", "SCORE z1 empathy -100", "SCORE z1 listening -100",
     "GOAL z1 listening 0", "GOAL z1 communication 1000", "LOG z1 listening 600",
     "TOP 2 listening", "STATS"])

add("14_edge_single_and_ties", "boundary", "Single member and fully tied members.",
    ["USER q1 Q", "TOP 1 communication", "TOP 5 empathy", "USER q2 Q",
     "USER q3 Q", "TOP 3 listening", "UNDO 1", "TOP 3 listening", "STATS"])

add("15_cf_early_exits", "control_flow", "QUIT and quit stop the stream mid-input.",
    ["USER x1 X", "TOP 1 empathy", "QUIT", "USER ignored Nope", "BOGUS"])

add("16_cf_loop_continue_break", "control_flow", "Blank, tab and padded lines are skipped or split.",
    ["", "   ", "\tUSER  w1\tWalt", "LOG w1\tcommunication\t30", "",
     "SCORE w1 empathy 15", "GOAL w1 empathy 250", "", "TOP 2 empathy", "EOF",
     "USER late Late"])

add("17_err_syntax_args", "error_handling", "Malformed tokens, arity and numeric literals.",
    ["USER", "USER bad-name Name", "USER ok_name bad@name", "USER ok_name Ok",
     "SCORE ok_name", "SCORE ok_name flying 10", "SCORE ok_name empathy ten",
     "SCORE ok_name empathy 10 20", "LOG ok_name listening 0", "TOP 0 empathy",
     "TOP two empathy", "UNDO -1", "STATS extra", "WAT ok"])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.",
    ["SCORE ghost empathy 10", "GOAL ghost empathy 100", "DEL ghost", "UNDO 0",
     "USER r1 Rae", "USER r1 Rae", "SCORE r1 empathy 101", "LOG r1 listening 601",
     "GOAL r1 listening 1001", "UNDO 1", "TOP 3 empathy", "STATS"])


def build_stress_scale():
    rng = random.Random(2026)
    ids = ["u%02d" % index for index in range(1, 41)]
    lines = []
    step = 0
    while step < 600:
        uid = ids[rng.randrange(len(ids))]
        skill = SKILLS[rng.randrange(3)]
        verb = rng.randrange(10)
        if verb < 3:
            lines.append("USER %s User%s" % (uid, uid))
        elif verb < 5:
            lines.append("SCORE %s %s %d" % (uid, skill, rng.randrange(-100, 101)))
        elif verb < 7:
            lines.append("LOG %s %s %d" % (uid, skill, rng.randrange(1, 61)))
        elif verb < 8:
            lines.append("GOAL %s %s %d" % (uid, skill, rng.randrange(0, 1001)))
        elif verb < 9:
            lines.append("TOP %d %s" % (rng.randrange(1, 6), skill))
        else:
            lines.append("STATS")
        step += 1
    lines.append("UNDO 25")
    lines.append("STATS")
    return lines


def build_churn():
    rng = random.Random(2026)
    ids = ["c%02d" % index for index in range(1, 21)]
    lines = []
    step = 0
    while step < 320:
        uid = ids[rng.randrange(len(ids))]
        skill = SKILLS[rng.randrange(3)]
        verb = rng.randrange(8)
        if verb == 0:
            lines.append("USER %s N%s" % (uid, uid))
        elif verb == 1:
            lines.append("SCORE %s %s %d" % (uid, skill, rng.randrange(-40, 41)))
        elif verb == 2:
            lines.append("LOG %s %s %d" % (uid, skill, rng.randrange(5, 240)))
        elif verb == 3:
            lines.append("GOAL %s %s %d" % (uid, skill, rng.randrange(0, 501)))
        elif verb == 4:
            lines.append("DEL %s" % uid)
        elif verb == 5:
            lines.append("UNDO %d" % rng.randrange(1, 4))
        elif verb == 6:
            lines.append("TOP %d %s" % (rng.randrange(1, 5), skill))
        else:
            lines.append("STATS")
        step += 1
    lines.append("STATS")
    return lines


add("19_stress_scale", "stress", "600 deterministic mixed commands over a 40 member pool.",
    build_stress_scale())
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/delete/undo/query churn.",
    build_churn())


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p497_socialskills",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        name = case["id"]
        text = "\n".join(case["lines"])
        if text:
            text += "\n"
        path = os.path.join(CASES_DIR, name + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": name,
            "tag": case["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
