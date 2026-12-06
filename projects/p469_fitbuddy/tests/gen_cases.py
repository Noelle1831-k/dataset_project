"""Deterministic case generator for the FitBuddy protocol engine."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)
MUSCLES = ["chest", "back", "legs", "shoulders", "arms", "core"]
EQUIPS = ["none", "dumbbell", "barbell", "machine"]
NAMES = ["pushup", "row", "squat", "press", "curl", "plank", "lunge",
         "bridge", "dip", "raise", "swing", "deadlift", "clean", "shrug"]

MANIFEST = []


def emit(case_id, tag, description, lines):
    """Write one .in file and register its manifest entry."""
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def ex_line(eid, name, muscle, equip, intensity, minutes, sets, cal):
    """Render one ADDEX protocol line from numeric fields."""
    return "ADDEX %s %s %s %s %d %d %d %d" % (
        eid, name, muscle, equip, intensity, minutes, sets, cal)


def build_library(count, prefix, seed_names=True):
    """Create a deterministic library command block plus its id list."""
    lines = []
    ids = []
    for i in range(count):
        eid = "%s%d" % (prefix, i)
        name = NAMES[i % len(NAMES)]
        muscle = MUSCLES[i % len(MUSCLES)]
        equip = EQUIPS[(i * 3) % len(EQUIPS)]
        intensity = 1 + (i % 5)
        minutes = 10 + (i * 7) % 90
        sets = 1 + (i % 4)
        cal = (i * 23) % 400
        lines.append(ex_line(eid, name, muscle, equip, intensity, minutes, sets, cal))
        ids.append(eid)
    return lines, ids


def smoke_basic():
    lines = [
        ex_line("w1", "pushup", "chest", "none", 2, 20, 3, 60),
        ex_line("w2", "row", "back", "dumbbell", 3, 25, 3, 90),
        "LIST all",
        "STATS",
        "LIST muscle chest",
    ]
    emit("01_smoke_basic", "smoke", "three adds plus list and stats", lines)


def smoke_workflow():
    lines = [
        ex_line("a1", "squat", "legs", "barbell", 4, 40, 4, 150),
        ex_line("a2", "plank", "core", "none", 2, 15, 2, 40),
        ex_line("a3", "press", "shoulders", "dumbbell", 3, 30, 3, 110),
        "SETGOAL endurance intermediate dumbbell",
        "PLAN 2",
        "LOG 1 a1 45",
        "LOG 2 a3 30",
        "RANK cal 3",
        "STATS",
        "UNDO 1",
        "STATS",
    ]
    emit("02_smoke_workflow", "smoke", "goal plan log rank stats and undo", lines)


def func_catalog_crud():
    lines, ids = build_library(6, "c")
    lines.append("LIST all")
    lines.append("UPDEX c1 5 60 5 480")
    lines.append("DELEX c4")
    lines.append("LIST all")
    lines.append("LIST intensity 5")
    lines.append("LIST equip none")
    lines.append("ADDEX c9 fly chest dumbbell 2 18 3 70")
    lines.append("LIST muscle chest")
    lines.append("STATS")
    emit("03_func_catalog_crud", "functional", "crud across create update delete list", lines)


def func_plan_diversity():
    lines, ids = build_library(12, "p")
    lines.append("SETGOAL loss beginner none")
    lines.append("PLAN 3")
    lines.append("SETGOAL gain advanced barbell")
    lines.append("PLAN 4")
    lines.append("SETGOAL endurance intermediate dumbbell")
    lines.append("PLAN 6")
    emit("04_func_plan_diversity", "functional", "goal-dependent plans with muscle diversity", lines)


def func_ranking_ties():
    lines, ids = build_library(8, "r")
    lines.append("UPDEX r2 3 30 3 100")
    lines.append("UPDEX r5 3 30 3 100")
    lines.append("RANK cal 8")
    lines.append("RANK intensity 8")
    lines.append("RANK minutes 3")
    lines.append("DELEX r3")
    lines.append("RANK cal 20")
    emit("05_func_ranking_ties", "functional", "multi-key ranking with ascending id tie-break", lines)


def func_goal_variants():
    lines = [
        ex_line("g1", "sprint", "legs", "none", 5, 30, 3, 220),
        ex_line("g2", "curl", "arms", "dumbbell", 2, 25, 4, 60),
        ex_line("g3", "clean", "core", "barbell", 4, 45, 5, 300),
        ex_line("g4", "stretch", "back", "none", 1, 60, 1, 20),
        ex_line("g5", "dip", "chest", "machine", 3, 35, 4, 150),
        "SETGOAL gain beginner none",
        "PLAN 4",
        "SETGOAL loss advanced barbell",
        "PLAN 4",
        "SETGOAL endurance beginner machine",
        "PLAN 2",
        "SETGOAL gain advanced machine",
        "PLAN 5",
    ]
    emit("06_func_goal_variants", "functional", "three goal formulas and level caps", lines)


def func_log_analytics():
    lines, ids = build_library(5, "l")
    for day in (3, 3, 7, 12, 12):
        for eid in (ids[0], ids[2]):
            lines.append("LOG %d %s %d" % (day, eid, 15 + day))
    lines.append("LOG 40 l1 300")
    lines.append("LOG 3 l9 20")
    lines.append("STATS")
    lines.append("DELEX l2")
    lines.append("STATS")
    lines.append("UNDO 1")
    lines.append("STATS")
    emit("07_func_log_analytics", "functional", "session logging, burn totals and restore", lines)


def func_undo_chain():
    lines, ids = build_library(4, "u")
    lines.append("UPDEX u0 5 180 10 500")
    lines.append("DELEX u1")
    lines.append("SETGOAL loss advanced barbell")
    lines.append("LOG 9 u2 60")
    lines.append("ADDEX u5 kick core none 1 12 2 35")
    lines.append("UNDO 2")
    lines.append("LIST all")
    lines.append("STATS")
    lines.append("UNDO 3")
    lines.append("LIST all")
    lines.append("STATS")
    lines.append("UNDO 20")
    lines.append("LIST all")
    emit("08_func_undo_chain", "functional", "undo stack replay in reverse order", lines)


def func_filter_matrix():
    lines, ids = build_library(10, "f")
    for muscle in MUSCLES:
        lines.append("LIST muscle " + muscle)
    for equip in EQUIPS:
        lines.append("LIST equip " + equip)
    for level in ("1", "2", "3", "4", "5"):
        lines.append("LIST intensity " + level)
    lines.append("LIST all")
    emit("09_func_filter_matrix", "functional", "filter sweeps over muscle equipment intensity", lines)


def func_cross_state():
    lines = [
        ex_line("x1", "row", "back", "dumbbell", 4, 20, 3, 80),
        ex_line("x2", "lunge", "legs", "none", 3, 25, 2, 90),
        "SETGOAL gain intermediate dumbbell",
        "LOG 2 x1 30",
        "LOG 4 x2 40",
        "PLAN 2",
        "DELEX x1",
        "PLAN 2",
        "STATS",
        "ADDEX x1 row back dumbbell 4 20 3 80",
        "STATS",
        "LIST all",
    ]
    emit("10_func_cross_state", "functional", "deleted rows drop from plans until restored", lines)


def edge_empty():
    emit("11_edge_empty", "boundary", "blank and whitespace-only stdin yields empty output",
         ["", "   ", "\t", ""])


def edge_thresholds():
    lines = [
        ex_line("t1", "min", "core", "none", 1, 5, 1, 0),
        ex_line("t2", "max", "legs", "barbell", 5, 180, 10, 500),
        "UPDEX t1 0 5 1 0",
        "UPDEX t1 1 4 1 0",
        "UPDEX t1 1 181 10 500",
        "UPDEX t1 5 180 10 500",
        "LOG 0 t1 10",
        "LOG 1 t1 0",
        "LOG 366 t1 300",
        "LOG 367 t1 10",
        "PLAN 0",
        "PLAN 12",
        "PLAN 13",
        "RANK cal 1",
        "RANK cal 20",
        "RANK cal 21",
        "UNDO 20",
        "STATS",
    ]
    emit("12_edge_thresholds", "boundary", "exact min and max boundaries on every field", lines)


def edge_zero_neg_extremes():
    lines = [
        "ADDEX z1 neg chest none -1 20 3 60",
        "ADDEX z2 neg chest none 2 -5 3 60",
        "ADDEX z3 neg chest none 2 20 0 60",
        "ADDEX z4 neg chest none 2 20 3 -1",
        "ADDEX z5 plus core none +2 +20 +3 +60",
        "ADDEX z6 huge legs none 2 20 3 600",
        "ADDEX z7 big back none 2 200 3 60",
        "LOG -4 z5 10",
        "LOG +5 z5 +20",
        "STATS",
        "UNDO +1",
        "STATS",
    ]
    emit("13_edge_zero_neg_extremes", "boundary", "negative, signed and oversized values", lines)


def edge_single_and_ties():
    lines = [
        ex_line("s1", "only", "core", "none", 3, 30, 3, 100),
        "SETGOAL gain beginner none",
        "PLAN 1",
        "PLAN 5",
        "RANK cal 5",
        "LOG 8 s1 15",
        "STATS",
        "DELEX s1",
        "PLAN 1",
        "STATS",
        "UNDO 1",
        "STATS",
        "LIST all",
    ]
    emit("14_edge_single_and_ties", "boundary", "single record, empty pool and rescaling", lines)


def control_early_exits():
    lines = [
        ex_line("q1", "dip", "chest", "none", 2, 20, 3, 60),
        "QUIT",
        ex_line("q2", "row", "back", "none", 2, 20, 3, 60),
        "STATS",
    ]
    emit("15_cf_early_exits", "control_flow", "QUIT stops the loop before later commands", lines)
    emit("15b_cf_eof_exit", "control_flow", "EOF right after a valid command exits cleanly",
         [ex_line("q3", "plank", "core", "none", 1, 10, 1, 20), "STATS"])


def control_loop_break():
    lines, ids = build_library(9, "b")
    lines.append("SETGOAL loss advanced machine")
    for n in ("1", "2", "4", "7", "12"):
        lines.append("PLAN " + n)
    lines.append("RANK minutes 2")
    lines.append("RANK minutes 9")
    lines.append("LIST muscle legs")
    lines.append("STATS")
    emit("16_cf_loop_continue_break", "control_flow",
         "plan fill loop with continue/break on diversity", lines)


def err_syntax_args():
    lines = [
        "ADDEX",
        "ADDEX a1",
        "ADDEX a1 name chest none 2 20 3",
        "ADDEX a1 name chest none two 20 3 60",
        "ADDEX a1 name chest none 2 20 3 60 extra",
        "UPDEX",
        "UPDEX a1 2 20 3",
        "DELEX",
        "SETGOAL loss beginner",
        "LOG 1 a1",
        "UNDO",
        "LIST",
        "LIST all extra",
        "RANK cal",
        "STATS extra",
        "ADDEX a1 valid chest none 2 20 3 60",
        "LIST all",
        "UPDEX a1 3 25 4 90",
        "UNDO 1",
        "STATS",
    ]
    emit("17_err_syntax_args", "error_handling", "arity and type errors followed by recovery", lines)


def err_domain_recovery():
    lines = [
        "ADDEX d1 name bogus none 2 20 3 60",
        "ADDEX d2 name chest kite 2 20 3 60",
        "ADDEX d3 name chest none 9 20 3 60",
        "DELEX nosuch",
        "LOG 5 nosuch 10",
        "SETGOAL bulk beginner none",
        "SETGOAL loss guru none",
        "SETGOAL loss beginner kite",
        "ADDEX d1 name chest none 2 20 3 60",
        "ADDEX d1 dup chest none 2 20 3 60",
        "SETGOAL loss beginner none",
        "PLAN 2",
        "LOG 5 d1 30",
        "UPDEX d1 1 10 1 10",
        "STATS",
        "UNDO 1",
        "UNDO 2",
        "STATS",
    ]
    emit("18_err_domain_recovery", "error_handling", "domain errors then valid recovery commands", lines)


def stress_scale():
    lines = []
    ids = []
    for i in range(640):
        pick = RNG.random()
        if pick < 0.22 or len(ids) < 4:
            eid = "s%d" % i
            lines.append(ex_line(eid, NAMES[i % len(NAMES)], MUSCLES[i % len(MUSCLES)],
                                 EQUIPS[(i * 3) % len(EQUIPS)], 1 + i % 5,
                                 5 + (i * 3) % 170, 1 + i % 10, (i * 31) % 500))
            ids.append(eid)
        elif pick < 0.44:
            eid = RNG.choice(ids)
            lines.append("UPDEX %s %d %d %d %d" % (eid, 1 + RNG.randrange(5),
                                                  5 + RNG.randrange(170),
                                                  1 + RNG.randrange(10), RNG.randrange(500)))
        elif pick < 0.55:
            eid = RNG.choice(ids)
            lines.append("DELEX " + eid)
            ids.remove(eid)
        elif pick < 0.65:
            lines.append("SETGOAL %s %s %s" % (RNG.choice(["loss", "gain", "endurance"]),
                                              RNG.choice(["beginner", "intermediate", "advanced"]),
                                              RNG.choice(EQUIPS)))
        elif pick < 0.82:
            lines.append("LOG %d %s %d" % (1 + RNG.randrange(366), RNG.choice(ids),
                                           1 + RNG.randrange(300)))
        elif pick < 0.9:
            lines.append("RANK %s %d" % (RNG.choice(["cal", "intensity", "minutes"]),
                                         1 + RNG.randrange(20)))
        elif pick < 0.96:
            lines.append("PLAN %d" % (1 + RNG.randrange(12)))
        else:
            lines.append("STATS")
    lines.append("STATS")
    emit("19_stress_scale", "stress", "640 deterministic mixed operations", lines)


def stress_churn():
    lines = []
    ids = []
    for i in range(680):
        pick = RNG.random()
        if pick < 0.3:
            eid = "k%d" % (i % 30)
            lines.append(ex_line(eid, NAMES[i % len(NAMES)], MUSCLES[i % len(MUSCLES)],
                                 EQUIPS[i % len(EQUIPS)], 1 + (i % 5), 10 + i % 100,
                                 1 + i % 6, i % 400))
            if eid not in ids:
                ids.append(eid)
        elif pick < 0.5 and ids:
            eid = RNG.choice(ids)
            lines.append("UPDEX %s %d %d %d %d" % (eid, 1 + RNG.randrange(5),
                                                  5 + RNG.randrange(170),
                                                  1 + RNG.randrange(10), RNG.randrange(500)))
        elif pick < 0.62 and ids:
            eid = RNG.choice(ids)
            lines.append("DELEX " + eid)
            ids.remove(eid)
        elif pick < 0.76:
            lines.append("UNDO %d" % (1 + RNG.randrange(5)))
        elif pick < 0.86 and ids:
            lines.append("LOG %d %s %d" % (1 + RNG.randrange(366), RNG.choice(ids),
                                           1 + RNG.randrange(120)))
        elif pick < 0.94:
            lines.append("SETGOAL %s %s %s" % (RNG.choice(["loss", "gain", "endurance"]),
                                              RNG.choice(["beginner", "intermediate", "advanced"]),
                                              RNG.choice(EQUIPS)))
        else:
            lines.append("LIST " + RNG.choice(["all", "muscle legs", "intensity 3", "equip none"]))
    lines.append("STATS")
    lines.append("LIST all")
    emit("20_stress_adversarial_churn", "stress", "interleaved churn with stacked undos", lines)


def func_plan_dedup():
    lines, ids = build_library(10, "m")
    lines.append("UPDEX m0 3 30 3 100")
    lines.append("UPDEX m1 3 30 3 100")
    lines.append("UPDEX m2 3 30 3 100")
    lines.append("SETGOAL gain beginner none")
    lines.append("PLAN 5")
    lines.append("RANK cal 5")
    lines.append("PLAN 1")
    lines.append("UNDO 4")
    lines.append("PLAN 5")
    lines.append("STATS")
    emit("21_func_plan_dedup", "functional", "equal scores and undo of plan inputs", lines)


def func_mixed_matrix():
    lines = [
        ex_line("y1", "swing", "core", "dumbbell", 4, 45, 3, 200),
        ex_line("y2", "shrug", "shoulders", "barbell", 2, 55, 4, 120),
        ex_line("y3", "bridge", "legs", "none", 1, 90, 1, 30),
        "SETGOAL endurance advanced barbell",
        "PLAN 3",
        "LOG 1 y2 240",
        "LOG 1 y1 60",
        "LOG 2 y3 90",
        "STATS",
        "DELEX y2",
        "STATS",
        "UNDO 2",
        "PLAN 3",
        "STATS",
        "RANK minutes 3",
    ]
    emit("22_func_mixed_matrix", "functional", "plan log delete undo combined matrix", lines)


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    smoke_basic()
    smoke_workflow()
    func_catalog_crud()
    func_plan_diversity()
    func_ranking_ties()
    func_goal_variants()
    func_log_analytics()
    func_undo_chain()
    func_filter_matrix()
    func_cross_state()
    edge_empty()
    edge_thresholds()
    edge_zero_neg_extremes()
    edge_single_and_ties()
    control_early_exits()
    control_loop_break()
    err_syntax_args()
    err_domain_recovery()
    stress_scale()
    stress_churn()
    func_plan_dedup()
    func_mixed_matrix()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p469_fitbuddy",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    tags = {}
    for case in MANIFEST:
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
    print("cases=%d tags=%s" % (len(MANIFEST), sorted(tags.items())))


if __name__ == "__main__":
    main()
