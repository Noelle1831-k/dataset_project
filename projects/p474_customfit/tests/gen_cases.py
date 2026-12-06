#!/usr/bin/env python3
"""Generate the deterministic semantic-preservation corpus for CustomFit."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
MANIFEST = os.path.join(ROOT, "tests", "manifest.json")


def block(commands):
    return "\n".join(commands) + "\n"


def stress_scale(rng):
    commands = []
    for i in range(8):
        commands.append("PROFILE u%d %d %s %d" % (
            i, 1 + i % 8, ("strength", "cardio", "mobility", "loss")[i % 4], 30 + i * 15))
    categories = ("strength", "cardio", "mobility")
    for i in range(18):
        commands.append("ADD e%d move%d %s %d %d" % (
            i, i, categories[i % 3], 1 + i % 10, 5 + (i * 7) % 110))
    for i in range(620):
        kind = rng.randrange(6)
        if kind == 0:
            commands.append("LOG u%d e%d %d %d" % (
                rng.randrange(8), rng.randrange(18), 1 + rng.randrange(90), 5 + rng.randrange(50)))
        elif kind == 1:
            commands.append("PLAN u%d" % rng.randrange(8))
        elif kind == 2:
            commands.append("LIST u%d %s" % (rng.randrange(8), ("all", "strength", "cardio", "mobility")[rng.randrange(4)]))
        elif kind == 3:
            commands.append("STATS u%d" % rng.randrange(8))
        elif kind == 4:
            commands.append("UNDO")
        else:
            commands.append("PROFILE u%d %d %s %d" % (
                rng.randrange(8), 1 + rng.randrange(10), ("strength", "cardio", "mobility", "loss")[rng.randrange(4)], 15 + rng.randrange(166)))
    commands.append("QUIT")
    return block(commands)


def stress_churn(rng):
    commands = []
    categories = ("strength", "cardio", "mobility")
    for i in range(3):
        commands.append("PROFILE p%d %d strength %d" % (i + 1, 2 + i * 2, 40 + i * 10))
    for i in range(6):
        commands.append("ADD x%d ex%d %s %d %d" % (i + 1, i + 1, categories[i % 3], 2 + i, 10 + i * 5))
    for i in range(320):
        action = rng.randrange(8)
        if action == 0:
            commands.append("LOG p%d x%d %d %d" % (1 + rng.randrange(3), 1 + rng.randrange(6), 1 + rng.randrange(50), 5 + rng.randrange(60)))
        elif action == 1:
            commands.append("UNDO")
        elif action == 2:
            commands.append("PROFILE p%d %d %s %d" % (1 + rng.randrange(3), 1 + rng.randrange(10), ("strength", "cardio", "mobility", "loss")[rng.randrange(4)], 15 + rng.randrange(166)))
        elif action == 3:
            commands.append("ADD x%d ex%d cardio %d %d" % (7 + i, 7 + i, 1 + rng.randrange(10), 5 + rng.randrange(100)))
        elif action == 4:
            commands.append("PLAN p%d" % (1 + rng.randrange(3)))
        elif action == 5:
            commands.append("LIST p%d %s" % (1 + rng.randrange(3), ("all", "strength", "cardio")[rng.randrange(3)]))
        elif action == 6:
            commands.append("STATS p%d" % (1 + rng.randrange(3)))
        else:
            commands.append("LOG p%d x%d %d %d" % (1 + rng.randrange(3), 90 + i, 1 + rng.randrange(50), 10 + rng.randrange(40)))
    commands.append("QUIT")
    return block(commands)


def main():
    rng = random.Random(2026)
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []

    def add(case_id, tag, description, text):
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
        with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write(text)

    add("01_smoke_basic", "smoke", "Profile, exercise, plan, log, list, and stats.",
        block([
            "PROFILE alice 5 strength 60",
            "ADD squat squat strength 6 15",
            "ADD row row strength 5 20",
            "PLAN alice",
            "LOG alice squat 3 15",
            "LOG alice row 4 20",
            "LIST alice all",
            "STATS alice",
            "QUIT",
        ]))

    add("02_smoke_workflow", "smoke", "Cross-command state updates with undo.",
        block([
            "PROFILE bob 3 cardio 45",
            "PROFILE bob 7 strength 90",
            "ADD run run cardio 6 25",
            "ADD lift lift strength 8 40",
            "PLAN bob",
            "LOG bob run 10 25",
            "LOG bob lift 11 40",
            "STATS bob",
            "UNDO",
            "LIST bob all",
            "PLAN bob",
            "QUIT",
        ]))

    add("03_func_profiles", "functional", "Create, update, and rollback profile snapshots.",
        block([
            "PROFILE p1 3 cardio 45",
            "PROFILE p1 8 strength 120",
            "STATS p1",
            "PLAN p1",
            "PROFILE p2 6 mobility 30",
            "UNDO",
            "PLAN p2",
            "UNDO",
            "PLAN p1",
            "STATS p1",
            "QUIT",
        ]))

    add("04_func_plan_rank", "functional", "Goal preference score and deterministic plan ordering.",
        block([
            "PROFILE z 5 strength 100",
            "ADD a core strength 5 15",
            "ADD b jog cardio 4 25",
            "ADD c stretch mobility 9 10",
            "ADD d lift strength 8 35",
            "ADD e sprint cardio 8 20",
            "ADD f yoga mobility 2 30",
            "PLAN z",
            "PROFILE z 5 loss 100",
            "PLAN z",
            "PROFILE z 5 mobility 100",
            "PLAN z",
            "QUIT",
        ]))

    add("05_func_listing", "functional", "Category filtering and descending day ordering.",
        block([
            "PROFILE l1 4 cardio 90",
            "ADD s1 push strength 4 20",
            "ADD c1 run cardio 4 30",
            "ADD m1 yoga mobility 4 15",
            "LOG l1 s1 5 20",
            "LOG l1 c1 7 25",
            "LOG l1 m1 5 15",
            "LOG l1 s1 2 18",
            "LIST l1 all",
            "LIST l1 strength",
            "LIST l1 cardio",
            "LIST l1 mobility",
            "QUIT",
        ]))

    add("06_func_stats", "functional", "Totals, integer average, active days, streak, and favorite.",
        block([
            "PROFILE s1 4 strength 60",
            "ADD a alpha strength 4 10",
            "ADD b beta cardio 4 20",
            "LOG s1 a 1 30",
            "LOG s1 b 2 15",
            "LOG s1 a 3 30",
            "LOG s1 b 3 15",
            "LOG s1 a 6 10",
            "LOG s1 b 8 20",
            "STATS s1",
            "UNDO",
            "STATS s1",
            "QUIT",
        ]))

    add("07_func_undo_stack", "functional", "LIFO undo across profile, add, and plan-visible state.",
        block([
            "PROFILE q 5 strength 50",
            "ADD x xray strength 5 10",
            "PLAN q",
            "UNDO",
            "PLAN q",
            "UNDO",
            "PLAN q",
            "PROFILE q 9 loss 70",
            "PLAN q",
            "UNDO",
            "PLAN q",
            "STATS q",
            "QUIT",
        ]))

    add("08_func_undo_logs", "functional", "Undo removes one matching session and preserves duplicates.",
        block([
            "PROFILE r 5 strength 60",
            "ADD e ena strength 5 10",
            "LOG r e 4 20",
            "LOG r e 4 20",
            "LIST r all",
            "UNDO",
            "LIST r all",
            "UNDO",
            "LIST r all",
            "UNDO",
            "LIST r all",
            "STATS r",
            "QUIT",
        ]))

    add("09_func_plan_fit", "functional", "Greedy fit skip behavior, five-item cap, and tie ordering.",
        block([
            "PROFILE fit 10 strength 180",
            "ADD t1 tie1 strength 10 5",
            "ADD t2 tie2 strength 10 5",
            "ADD t3 tie3 strength 10 5",
            "ADD t4 tie4 strength 10 5",
            "ADD t5 tie5 strength 10 5",
            "ADD t6 tie6 strength 10 5",
            "ADD huge huge strength 10 120",
            "PLAN fit",
            "PROFILE fit 1 mobility 15",
            "ADD tiny tiny mobility 1 5",
            "ADD wide wide mobility 1 120",
            "PLAN fit",
            "QUIT",
        ]))

    add("10_func_empty_lists", "functional", "Empty categories and zero totals on a populated user.",
        block([
            "PROFILE u 3 strength 40",
            "ADD a alpha strength 3 10",
            "LOG u a 2 10",
            "LIST u cardio",
            "LIST u mobility",
            "STATS u",
            "PROFILE v 3 cardio 40",
            "LIST v all",
            "STATS v",
            "QUIT",
        ]))

    add("11_edge_empty", "boundary", "Whitespace-only input exits cleanly.",
        "\n   \n\t\n\n")

    add("12_edge_thresholds", "boundary", "Exact minimum and maximum bounds for every numeric field.",
        block([
            "PROFILE a 1 strength 15",
            "PROFILE b 10 loss 180",
            "ADD lo squat strength 1 5",
            "ADD hi run cardio 10 120",
            "LOG a lo 1 1",
            "LOG b hi 366 240",
            "PLAN a",
            "PLAN b",
            "STATS a",
            "LIST b all",
            "UNDO",
            "LOG a lo 0 1",
            "LOG a lo 367 1",
            "LOG a lo 1 0",
            "LOG b hi 1 241",
            "PROFILE c 0 strength 30",
            "PROFILE c 11 strength 30",
            "PROFILE c 5 strength 14",
            "PROFILE c 5 strength 181",
            "ADD bad x strength 0 10",
            "ADD bad x strength 6 4",
            "ADD bad x strength 6 121",
            "QUIT",
        ]))

    add("13_edge_negatives", "boundary", "Signed and negative values rejected without arithmetic hazards.",
        block([
            "PROFILE neg -2 strength 30",
            "PROFILE neg +3 strength +30",
            "ADD z zero strength -1 10",
            "ADD z zero strength 1 -5",
            "LOG neg z -1 -10",
            "LOG neg z +7 +20",
            "LIST neg all",
            "STATS neg",
            "QUIT",
        ]))

    add("14_edge_ties", "boundary", "Single entities, equal scores, and identical logs.",
        block([
            "PROFILE only 5 cardio 15",
            "ADD b bee cardio 5 5",
            "ADD a aye cardio 5 5",
            "PLAN only",
            "LOG only b 9 7",
            "LOG only b 9 7",
            "LOG only a 9 7",
            "LIST only all",
            "STATS only",
            "QUIT",
        ]))

    add("15_cf_early_exits", "control_flow", "Guard clauses reject bad lines before later valid state changes.",
        block([
            "BOGUS",
            "PROFILE",
            "PROFILE early 4 cardio 30",
            "PLAN",
            "PLAN early extra",
            "PLAN early",
            "LIST missing all",
            "ADD one first cardio 4 10",
            "ADD one second cardio 4 10",
            "LOG early one 1 10",
            "LOG early one 2 10",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS early",
            "QUIT",
        ]))

    add("16_cf_loop_edges", "control_flow", "Alternating invalid and valid lines exercise continue/break paths.",
        block([
            "ADD e1 ex1 cardio 3 11",
            "ADD e1 dup cardio 3 11",
            "PROFILE p 3 cardio 40",
            "LOG p nope 1 10",
            "LOG p e1 1 11",
            "LOG p e1 2 11",
            "LOG p e1 3 11",
            "LIST p all",
            "LIST p bad",
            "STATS p",
            "UNDO",
            "UNDO",
            "UNDO",
            "LOG p e1 4 12",
            "STATS p",
            "QUIT",
        ]))

    add("17_err_syntax", "error_handling", "Missing and extra arguments for every command.",
        block([
            "PROFILE",
            "PROFILE a",
            "PROFILE a 1",
            "PROFILE a 1 strength",
            "PROFILE a 1 strength 30 extra",
            "ADD e",
            "ADD e name",
            "ADD e name strength",
            "ADD e name strength 5",
            "ADD e name strength 5 10 extra",
            "PLAN",
            "PLAN a b",
            "LOG a e",
            "LOG a e 1",
            "LOG a e 1 2 extra",
            "UNDO extra",
            "LIST",
            "LIST a",
            "LIST a all extra",
            "STATS",
            "STATS a b",
            "QUIT extra",
            "QUIT",
        ]))

    add("18_err_recovery", "error_handling", "Domain errors followed by valid recovery commands.",
        block([
            "LOG ghost e 1 10",
            "ADD e ex strength 5 10",
            "PROFILE p 5 strength 40",
            "LOG p missing 1 10",
            "ADD e again strength 4 10",
            "STATS ghost",
            "UNDO",
            "LOG p e 1 10",
            "STATS p",
            "UNDO",
            "UNDO",
            "PLAN p",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS p",
            "QUIT",
        ]))

    add("19_stress_scale", "stress", "620 deterministic mixed commands over many users and exercises.",
        stress_scale(rng))

    add("20_stress_churn", "stress", "Interleaved mutation, rollback, planning, listing, and failing lookups.",
        stress_churn(rng))

    add("21_func_rest", "functional", "Rest-day and target-minute boundaries across plan totals.",
        block([
            "PROFILE r0 5 strength 15",
            "ADD zero zero strength 5 5",
            "PLAN r0",
            "PROFILE r1 5 strength 30",
            "PLAN r1",
            "PROFILE r2 5 strength 59",
            "ADD half half strength 5 30",
            "PLAN r2",
            "PROFILE r3 5 strength 180",
            "PLAN r3",
            "QUIT",
        ]))

    add("22_cf_guards", "control_flow", "Compound guards, state rollback, and recovery after failures.",
        block([
            "PROFILE c 2 mobility 25",
            "ADD m1 m1 mobility 2 10",
            "ADD m2 m2 mobility 8 20",
            "ADD m3 m3 mobility 3 5",
            "PLAN c",
            "LOG c m1 1 10",
            "LOG c m2 2 20",
            "LOG c m3 3 5",
            "LOG c m1 1 999",
            "LOG c m1 0 10",
            "LIST c mobility",
            "STATS c",
            "UNDO",
            "UNDO",
            "STATS c",
            "QUIT",
        ]))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p474_customfit",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
