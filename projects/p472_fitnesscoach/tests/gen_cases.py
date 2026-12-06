"""Deterministic case generator for the FitnessCoach semantic test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MUSCLES = ["chest", "back", "legs", "arms", "core", "cardio"]
EQUIPS = ["none", "dumbbell", "barbell", "machine", "band"]

LIBRARY = [
    "EX e01 Press chest barbell 40 4 9",
    "EX e02 Fly chest dumbbell 25 3 8",
    "EX e03 Pushup chest none 30 2 7",
    "EX e04 Row back band 20 3 9",
    "EX e05 Pullup back none 25 5 12",
    "EX e06 Deadlift back barbell 45 5 10",
    "EX e07 Squat legs none 25 4 11",
    "EX e08 Lunge legs dumbbell 30 3 8",
    "EX e09 Curl arms dumbbell 20 2 6",
    "EX e10 Dip arms machine 25 4 9",
    "EX e11 Plank core none 15 2 5",
    "EX e12 Crunch core band 20 3 7",
    "EX e13 Run cardio none 30 4 13",
    "EX e14 Bike cardio machine 40 3 10",
]

CASES = []


def add(cid, tag, desc, lines):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    CASES.append({"id": cid, "tag": tag, "description": desc,
                  "in_file": "cases/%s.in" % cid,
                  "out_file": "cases/%s.out" % cid, "text": text})


def lib():
    return list(LIBRARY)


def churn_case():
    rng = random.Random(2026)
    lines = ["USR u1 strength 3 none,dumbbell,band 300",
             "USR u2 endurance 2 none,band 120"]
    table = []
    for i in range(30):
        eid = "h%02d" % i
        muscle = MUSCLES[i % len(MUSCLES)]
        equip = EQUIPS[i % len(EQUIPS)]
        dur = 10 + (i % 5) * 10
        inten = 1 + i % 5
        cal = 4 + i % 15
        lines.append("EX %s H%02d %s %s %d %d %d" % (eid, i, muscle, equip, dur, inten, cal))
        table.append((eid, dur, equip))
    for step in range(60):
        eid, dur, equip = table[step % len(table)]
        uid = "u1" if step % 2 == 0 else "u2"
        lines.append("LOG %s %s %d" % (uid, eid, rng.randint(1, dur)))
        lines.append("PLAN %s %d" % (uid, rng.randint(1, 6)))
        lines.append("FIND %s * 1" % MUSCLES[step % len(MUSCLES)])
        lines.append("DEL %s" % eid)
        lines.append("UNDO")
        lines.append("STAT %s" % uid)
    return lines


def stress_case():
    rng = random.Random(2026)
    lines = []
    table = []
    for i in range(60):
        muscle = MUSCLES[i % len(MUSCLES)]
        equip = ["none", "dumbbell", "band"][i % 3]
        dur = 10 + (i % 9) * 5
        inten = 1 + i % 5
        cal = 4 + i % 13
        eid = "s%03d" % i
        lines.append("EX %s S%03d %s %s %d %d %d" % (eid, i, muscle, equip, dur, inten, cal))
        table.append((eid, dur))
    lines.append("USR s1 strength 3 none,dumbbell,band 300")
    lines.append("USR s2 weightloss 2 none,band 200")
    for i in range(120):
        uid = "s1" if i % 3 == 0 else "s2"
        lines.append("PLAN %s %d" % (uid, rng.randint(1, 6)))
    for i in range(250):
        eid, dur = table[rng.randrange(len(table))]
        uid = "s1" if i % 2 == 0 else "s2"
        lines.append("LOG %s %s %d" % (uid, eid, rng.randint(1, dur)))
    for i in range(30):
        lines.append("STAT %s" % ("s1" if i % 2 == 0 else "s2"))
        lines.append("FIND * %s %d" % (EQUIPS[i % len(EQUIPS)], rng.randint(1, 5)))
    for i in range(25):
        lines.append(rng.choice(["UNDO", "UNDO", "PLAN s1 12", "LOG s9 s001 5",
                                 "EX s001 dup chest none 20 2 5", "FIND legs * 3"]))
    for i in range(40):
        lines.append("UNDO")
    lines.append("FIND * * 1")
    return lines


def build():
    add("01_smoke_basic", "smoke", "Add exercises, list the library, empty stats",
        ["EX a1 Pushup chest none 30 2 7", "EX a2 Row back band 20 3 9", "FIND * * 1",
         "USR u1 strength 1 none 45", "STAT u1"])
    add("02_smoke_workflow", "smoke", "End-to-end plan, log, stats and undo",
        lib() + ["USR u1 strength 2 dumbbell,band 90", "PLAN u1 5", "LOG u1 e02 25",
                 "LOG u1 e04 20", "STAT u1", "UNDO", "STAT u1", "UNDO", "PLAN u1 3"])

    add("03_func_library_crud", "functional", "Exercise add, duplicate, delete and range scan",
        ["EX c1 Press chest barbell 40 4 9", "EX c1 Press chest barbell 40 4 9",
         "EX c2 Row back band 20 3 9", "EX c3 Run cardio none 30 4 13",
         "FIND * * 4", "DEL c2", "FIND * * 1", "DEL c2", "FIND back * 1"])
    add("04_func_profile_upsert", "functional", "Profile upsert keeps sessions and changes gating",
        lib() + ["USR u1 strength 1 none 60", "PLAN u1 8", "USR u1 strength 3 dumbbell,band,machine 150",
                 "PLAN u1 8", "LOG u1 e09 10", "STAT u1"])
    add("05_func_plan_roundrobin", "functional", "Round-robin muscle variety under a duration cap",
        lib() + ["USR u1 endurance 3 none,dumbbell,band 120", "PLAN u1 6", "PLAN u1 1",
                 "PLAN u1 12", "USR u2 strength 3 none,dumbbell 999999"])
    add("06_func_log_and_stats", "functional", "Session logging, calorie sums and muscle breakdown",
        lib() + ["USR u1 weightloss 2 none 300", "LOG u1 e03 30", "LOG u1 e03 15",
                 "LOG u1 e07 25", "LOG u1 e13 30", "STAT u1", "STAT u2"])
    add("07_func_undo_chain", "functional", "Undo add, profile, log and delete in LIFO order",
        lib()[:5] + ["USR u1 strength 2 none 60", "LOG u1 e03 20", "DEL e03", "UNDO",
                     "UNDO", "LOG u1 e03 10", "LOG u1 e01 20", "STAT u1", "UNDO", "UNDO",
                     "UNDO", "STAT u1", "UNDO", "UNDO"])
    add("08_func_find_filters", "functional", "Combined muscle, equipment and intensity filters",
        lib() + ["FIND chest * 3", "FIND * dumbbell 1", "FIND legs none 4", "FIND core band 3",
                 "FIND * * 5", "FIND * * 1", "FIND cardio machine 3"])
    add("09_func_plan_limits", "functional", "Item limits, tight duration and ineligible pools",
        lib() + ["USR u1 strength 1 none 40", "PLAN u1 1", "USR u2 strength 1 machine 600",
                 "PLAN u2 4", "USR u3 strength 1 none 10", "PLAN u3 3", "PLAN u9 2"])
    add("10_func_cross_state", "functional", "Delete invalidates logs, undo restores the plan",
        lib() + ["USR u1 strength 2 none,band 90", "PLAN u1 4", "DEL e04", "LOG u1 e04 10",
                 "PLAN u1 4", "UNDO", "PLAN u1 4", "LOG u1 e04 15", "STAT u1"])

    add("11_edge_empty", "boundary", "Empty and whitespace-only stdin exits cleanly", ["", "   ", "\t", ""])
    add("12_edge_thresholds", "boundary", "Exact minimum and maximum accepted values",
        ["EX t1 Edge chest none 240 1 1", "EX t2 Edge legs none 1 5 100",
         "USR u1 strength 3 none 10", "FIND * * 1", "FIND * * 5",
         "PLAN u1 12", "LOG u1 t2 1", "USR u2 endurance 1 none 600", "PLAN u2 3"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and oversized numeric arguments",
        ["EX z1 Z chest none 0 2 5", "EX z2 Z chest none 30 0 5", "EX z3 Z chest none 30 2 0",
         "EX z4 Z chest none 241 2 5", "EX z5 Z chest none 30 6 5", "EX z6 Z chest none 30 2 101",
         "EX z7 Z chest none -30 2 5", "USR u1 strength 0 none 60", "USR u1 strength 4 none 60",
         "USR u1 strength 1 none 9", "USR u1 strength 1 none 601", "LOG u1 z1 -5",
         "EX ok O chest none 30 2 5", "USR u1 strength 1 none 30", "LOG u1 ok 30", "STAT u1"])
    add("14_edge_single_ties", "boundary", "Ties resolved by calories then ascending id",
        ["EX k3 Tie chest none 20 3 8", "EX k1 Tie chest none 20 3 8", "EX k2 Tie chest none 20 3 8",
         "EX k4 Tie chest none 20 3 9", "FIND chest * 3", "USR u1 strength 2 none 60",
         "PLAN u1 4", "LOG u1 k1 20", "LOG u1 k3 20", "STAT u1"])

    add("15_cf_early_exits", "control_flow", "Unknown lookups exit early and QUIT stops the stream",
        ["PLAN no1 3", "STAT no1", "LOG no1 e01 5", "USR u1 strength 3 none 60",
         "DEL e01", "LOG u1 e01 5", "QUIT", "EX late L chest none 20 2 5", "FIND * * 1"])
    add("16_cf_loop_continue_break", "control_flow", "Plan loop skips used and oversized picks",
        lib() + ["USR u1 strength 3 none,band,dumbbell 95", "PLAN u1 12",
                 "USR u2 strength 1 none 10", "PLAN u2 5", "FIND * none 2",
                 "USR u3 strength 2 band 45", "PLAN u3 5"])

    add("17_err_syntax_args", "error_handling", "Arity, token and enum validation failures",
        ["EX", "EX a b c", "EX a b c d 30 2", "EX a b chest none 30 2 5 extra",
         "EX a b chest steel 30 2 5", "EX a b shoulders none 30 2 5", "EX a b chest none 30 2.5 5",
         "USR", "USR u1 power 2 none 60", "USR u1 strength 2 none,,dumbbell 60",
         "USR u1 strength 2 none 60 extra", "LOG", "LOG u1 e1 5 extra", "DEL", "PLAN",
         "PLAN u1 2 extra", "FIND", "FIND chest * 0", "STAT", "UNDO now", "NOPE a b"])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands",
        ["EX r1 Row back band 20 3 9", "EX r1 Row back band 20 3 9", "DEL r9", "LOG r9 r1 5",
         "USR u1 strength 2 band 60", "LOG u1 r1 99", "STAT u2", "USR u2 strength 1 none 30",
         "PLAN u2 3", "DEL r1", "LOG u1 r1 5", "UNDO", "LOG u1 r1 10", "STAT u1",
         "UNDO", "UNDO", "UNDO", "UNDO", "UNDO"])

    add("19_stress_scale", "stress", "Deterministic 550+ command mixed workload", stress_case())
    add("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn", churn_case())


def write_all():
    os.makedirs(CASES_DIR, exist_ok=True)
    for case in CASES:
        path = os.path.join(HERE, case["in_file"])
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(case["text"])
    manifest = {"schema_version": "2.0", "task_id": "p472_fitnesscoach",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        manifest["cases"].append({
            "id": case["id"], "tag": case["tag"],
            "in_file": case["in_file"], "out_file": case["out_file"],
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": case["description"]})
    out = os.path.join(HERE, "manifest.json")
    with open(out, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases", len(CASES))


if __name__ == "__main__":
    build()
    write_all()
