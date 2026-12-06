import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
rng = random.Random(2026)
manifest = []


def case(cid, tag, lines, description):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + ("\n" if lines else ""))
    manifest.append({"id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
                     "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
                     "timeout_ms": 2000, "description": description})


os.makedirs(CASES, exist_ok=True)

case("01_smoke_basic", "smoke", [
    "EX ADD e1 Squat strength 30 3 home 180",
    "EX ADD e2 Run cardio 25 4 none 220",
    "USER SET u1 3 weight 50 home",
    "USER SHOW u1",
    "EX LIST",
    "STATS",
], "Exercise and profile basics")

case("02_smoke_workflow", "smoke", [
    "EX ADD e1 Squat strength 30 3 home 180",
    "EX ADD e2 Run cardio 25 4 none 220",
    "EX ADD e3 Yoga mobility 20 2 home 60",
    "USER SET u1 3 weight 50 home",
    "GEN u1 p1",
    "LOG u1 p1 30",
    "USER SHOW u1",
    "TOP 3",
    "STATS",
], "End-to-end routine generation and completion")

case("03_func_exercise_crud", "functional", [
    "EX ADD e1 Press strength 20 3 gym 120",
    "EX ADD e2 Bike cardio 30 2 home 200",
    "EX LIST",
    "EX UPD e1 25 4 160",
    "EX LIST",
    "EX ADD e1 Duplicate strength 10 1 none 20",
    "EX DEL e2",
    "EX LIST",
    "UNDO",
    "EX LIST",
    "UNDO",
    "EX LIST",
], "Exercise CRUD and inverse updates")

case("04_func_profile_upsert", "functional", [
    "USER SET u1 2 cardio 40 home",
    "USER SHOW u1",
    "USER SET u1 4 strength 70 gym",
    "USER SHOW u1",
    "UNDO",
    "USER SHOW u1",
    "USER SET u2 5 flex 20 none",
    "UNDO",
    "USER SHOW u2",
    "STATS",
], "Profile replacement and undo")

case("05_func_gen_goal_selection", "functional", [
    "EX ADD a1 Burpee cardio 10 5 gym 120",
    "EX ADD a2 Press strength 15 3 gym 100",
    "EX ADD a3 Yoga mobility 20 2 home 60",
    "EX ADD a4 Row cardio 12 3 home 90",
    "EX ADD a5 Sprint cardio 8 5 gym 110",
    "EX ADD a6 Stretch mobility 10 1 none 30",
    "USER SET u1 3 strength 40 gym",
    "GEN u1 plan1",
    "LOG u1 plan1 30",
    "USER SHOW u1",
    "TOP 4 strength",
], "Goal-affinity and intensity-fit selection")

case("06_func_gen_budget_skip", "functional", [
    "EX ADD big Row strength 45 3 gym 300",
    "EX ADD mid Press strength 10 3 gym 90",
    "EX ADD tiny Curl strength 5 3 gym 40",
    "USER SET u1 3 strength 50 gym",
    "GEN u1 p1",
    "LOG u1 p1 50",
    "USER SHOW u1",
    "STATS p1",
], "Greedy budget scan skips an item then continues")

case("07_func_log_accounting", "functional", [
    "EX ADD e1 Run cardio 20 4 none 200",
    "EX ADD e2 Walk cardio 10 2 none 50",
    "USER SET u1 3 cardio 30 none",
    "GEN u1 p1",
    "LOG u1 p1 15",
    "USER SHOW u1",
    "TOP 2",
    "LOG u1 p1 10",
    "STATS",
    "STATS u1",
], "Exact duration-scaled calories and one-time logging")

case("08_func_ranking_ties", "functional", [
    "EX ADD z9 Lift strength 10 3 none 100",
    "EX ADD a1 Lift strength 10 3 none 100",
    "EX ADD m5 Lift strength 10 3 none 100",
    "USER SET u1 3 strength 10 none",
    "GEN u1 p1",
    "LOG u1 p1 10",
    "TOP 3",
    "TOP 2 strength",
    "TOP 5 cardio",
], "Lexicographic tie-break and category filters")

case("09_func_undo_chain", "functional", [
    "EX ADD e1 Press strength 20 3 gym 100",
    "EX UPD e1 30 4 180",
    "USER SET u1 4 strength 60 gym",
    "GEN u1 p1",
    "LOG u1 p1 45",
    "STATS",
    "UNDO",
    "STATS",
    "UNDO",
    "EX LIST",
    "UNDO",
    "USER SHOW u1",
    "UNDO",
    "EX LIST",
    "UNDO",
    "EX LIST",
], "Nested inverse replay across all mutation kinds")

case("10_func_cross_state_delete", "functional", [
    "EX ADD e1 Run cardio 20 4 none 200",
    "EX ADD e2 Row strength 15 3 home 100",
    "USER SET u1 3 weight 40 home",
    "GEN u1 p1",
    "EX DEL e1",
    "LOG u1 p1 20",
    "USER SHOW u1",
    "TOP 5",
    "UNDO",
    "UNDO",
    "EX LIST",
    "STATS",
], "Generated plans retain snapshots after library deletion")

case("11_edge_empty", "boundary", [
    "",
    "   ",
    "\t",
    "",
], "Whitespace-only input produces no output")

case("12_edge_thresholds", "boundary", [
    "EX ADD lo Low cardio 1 1 none 0",
    "EX ADD hi High strength 240 5 gym 5000",
    "EX UPD lo 240 5 5000",
    "EX UPD hi 1 1 0",
    "EX ADD x0 Bad cardio 0 3 none 10",
    "EX ADD x1 Bad cardio 241 3 none 10",
    "EX ADD x2 Bad cardio 10 0 none 10",
    "EX ADD x3 Bad cardio 10 6 none 10",
    "EX ADD x4 Bad cardio 10 3 none 5001",
    "USER SET u0 1 cardio 5 none",
    "USER SET u1 5 cardio 600 none",
    "USER SET u2 0 cardio 30 none",
    "USER SET u3 2 cardio 4 none",
    "GEN u0 p0",
    "TOP 50 cardio",
], "Exact inclusive limits and neighboring failures")

case("13_edge_zero_neg_extremes", "boundary", [
    "EX ADD zero Zero cardio 10 3 none 0",
    "EX ADD neg Bad cardio -1 3 none 10",
    "EX ADD negi Bad cardio 10 -2 none 10",
    "EX ADD negc Bad cardio 10 3 none -5",
    "USER SET u1 -1 cardio 20 none",
    "USER SET u1 2 cardio -30 none",
    "USER SET u1 2 cardio 20 none",
    "GEN u1 p1",
    "LOG u1 p1 -1",
    "LOG u1 p1 0",
    "LOG u1 p1 1",
    "STATS",
], "Zero calorie valid boundary and negative rejection")

case("14_edge_single_and_ties", "boundary", [
    "EX ADD only Solo strength 10 3 none 50",
    "USER SET u1 3 strength 10 none",
    "GEN u1 p1",
    "LOG u1 p1 1",
    "TOP 5",
    "USER SHOW u1",
    "TOP 1 mobility",
], "Single entity and empty category ties")

case("15_cf_early_exits", "control_flow", [
    "GEN ghost p1",
    "USER SET u1 2 cardio 20 none",
    "GEN u1 p1",
    "GEN u1 p1",
    "LOG ghost p1 5",
    "LOG u1 missing 5",
    "LOG u1 p1 0",
    "LOG u1 p1 20",
    "QUIT",
    "EX ADD ignored ShouldIgnore cardio 10 1 none 10",
], "Guard clauses and QUIT short-circuit")

case("16_cf_loop_continue_break", "control_flow", [
    "EX ADD big Big strength 40 3 gym 400",
    "EX ADD t1 T1 strength 5 3 gym 20",
    "EX ADD t2 T2 strength 5 3 gym 20",
    "EX ADD t3 T3 strength 5 3 gym 20",
    "EX ADD t4 T4 strength 5 3 gym 20",
    "EX ADD t5 T5 strength 5 3 gym 20",
    "EX ADD t6 T6 strength 5 3 gym 20",
    "EX ADD t7 T7 strength 5 3 gym 20",
    "EX ADD t8 T8 strength 5 3 gym 20",
    "EX ADD t9 T9 strength 5 3 gym 20",
    "USER SET u1 3 strength 45 gym",
    "GEN u1 p1",
    "TOP 50",
    "LOG u1 p1 20",
], "Continue on oversized item and break at eight items")

case("17_err_syntax_args", "error_handling", [
    "EX",
    "EX NOPE",
    "EX ADD e1",
    "EX ADD bad! Name cardio 10 2 none 20",
    "EX ADD e1 Name magic 10 2 none 20",
    "EX ADD e1 Name cardio 10 2 cloud 20",
    "EX UPD e1 10 2",
    "EX DEL",
    "USER",
    "USER SET u1 2 cardio 20",
    "USER SHOW",
    "GEN u1",
    "LOG u1 p1",
    "TOP",
    "TOP 0",
    "STATS a b c",
    "UNDO now",
    "EX ADD ok Name cardio 10 2 none 20",
    "EX LIST",
], "Malformed arity, types, identifiers and recovery")

case("18_err_domain_recovery", "error_handling", [
    "UNDO",
    "EX UPD ghost 10 2 20",
    "EX DEL ghost",
    "USER SHOW ghost",
    "GEN ghost p1",
    "EX ADD e1 Solo strength 20 3 none 50",
    "USER SET u1 1 cardio 10 none",
    "GEN u1 p1",
    "USER SET u1 1 flex 10 none",
    "GEN u1 p2",
    "GEN u1 p1",
    "USER SET u2 2 strength 10 none",
    "LOG u2 p1 5",
    "LOG u1 nope 5",
    "LOG u1 p1 5",
    "LOG u1 p1 5",
    "UNDO",
    "USER SHOW u2",
    "TOP 1",
    "STATS",
], "Missing entities, ownership, duplicates and recovery")

stress = []
for i in range(40):
    stress.append("EX ADD s%02d Ex%02d %s %d %d %s %d" % (
        i, i, ["strength", "cardio", "mobility"][i % 3],
        rng.randint(5, 40), rng.randint(1, 5),
        ["none", "home", "gym"][i % 3], rng.randint(10, 400)))
for i in range(10):
    stress.append("USER SET u%d %d %s %d %s" % (
        i, rng.randint(1, 5), ["strength", "cardio", "weight", "flex"][i % 4],
        rng.choice([20, 30, 45, 60, 90]), ["none", "home", "gym"][i % 3]))
plans = []
for step in range(560):
    pick = rng.randrange(9)
    if pick == 0:
        idx = 40 + step // 3
        stress.append("EX ADD s%02d Ex%02d %s %d %d %s %d" % (
            idx, idx, ["strength", "cardio", "mobility"][idx % 3],
            rng.randint(5, 50), rng.randint(1, 5),
            ["none", "home", "gym"][idx % 3], rng.randint(0, 500)))
    elif pick == 1:
        stress.append("EX UPD s%02d %d %d %d" % (
            rng.randrange(40), rng.randint(1, 120), rng.randint(1, 5), rng.randint(0, 800)))
    elif pick == 2:
        stress.append("USER SET u%d %d %s %d %s" % (
            rng.randrange(10), rng.randint(1, 5),
            ["strength", "cardio", "weight", "flex"][step % 4],
            rng.choice([10, 25, 40, 75]), ["none", "home", "gym"][step % 3]))
    elif pick == 3:
        uid = rng.randrange(10)
        pid = "p%04d" % step
        plans.append((uid, pid))
        stress.append("GEN u%d %s" % (uid, pid))
    elif pick == 4 and plans:
        uid, pid = plans[rng.randrange(len(plans))]
        stress.append("LOG u%d %s %d" % (uid, pid, rng.randint(1, 90)))
    elif pick == 5:
        stress.append("UNDO")
    elif pick == 6:
        stress.append("TOP %d %s" % (rng.randint(1, 20), ["strength", "cardio", "mobility"][step % 3]))
    elif pick == 7:
        stress.append("STATS" if step % 4 else "STATS u%d" % rng.randrange(10))
    else:
        stress.append("EX LIST" if step % 2 else "EX DEL s%02d" % rng.randrange(40))
case("19_stress_scale", "stress", stress, "600 deterministic mixed operations")

churn = []
present = set()
for i in range(12):
    eid = "c%d" % i
    present.add(eid)
    churn.append("EX ADD %s C%d %s %d %d %s %d" % (
        eid, i, ["strength", "cardio", "mobility"][i % 3],
        5 + i, 1 + i % 5, ["none", "home", "gym"][i % 3], 20 + i * 10))
for i in range(4):
    churn.append("USER SET u%d %d %s %d %s" % (
        i, 1 + i, ["strength", "cardio", "weight", "flex"][i],
        15 + i * 5, ["none", "home", "gym"][i % 3]))
plans = []
next_id = 12
for step in range(360):
    pick = rng.randrange(10)
    if pick == 0:
        eid = "c%d" % next_id
        next_id += 1
        present.add(eid)
        churn.append("EX ADD %s C %s %d %d %s %d" % (
            eid, ["strength", "cardio", "mobility"][step % 3],
            rng.randint(3, 35), rng.randint(1, 5),
            ["none", "home", "gym"][step % 3], rng.randint(0, 300)))
    elif pick == 1 and present:
        churn.append("EX UPD %s %d %d %d" % (
            sorted(present)[rng.randrange(len(present))],
            rng.randint(1, 100), rng.randint(1, 5), rng.randint(0, 500)))
    elif pick == 2 and present:
        eid = sorted(present)[rng.randrange(len(present))]
        present.remove(eid)
        churn.append("EX DEL " + eid)
    elif pick == 3:
        churn.append("USER SET u%d %d %s %d %s" % (
            rng.randrange(4), rng.randint(1, 5),
            ["strength", "cardio", "weight", "flex"][step % 4],
            rng.choice([10, 20, 30, 50]), ["none", "home", "gym"][step % 3]))
    elif pick == 4:
        uid = rng.randrange(4)
        pid = "q%04d" % step
        plans.append((uid, pid))
        churn.append("GEN u%d %s" % (uid, pid))
    elif pick == 5 and plans:
        uid, pid = plans[rng.randrange(len(plans))]
        churn.append("LOG u%d %s %d" % (uid, pid, rng.randint(1, 60)))
    elif pick == 6:
        churn.append("UNDO")
    elif pick == 7:
        churn.append("TOP %d" % rng.randint(1, 10))
    elif pick == 8:
        churn.append("EX LIST " + ["strength", "cardio", "mobility"][step % 3])
    else:
        churn.append("STATS" if step % 3 else "STATS u%d" % rng.randrange(4))
case("20_stress_adversarial_churn", "stress", churn, "Interleaved CRUD, generation, logging and undo")

with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump({"schema_version": "2.0", "task_id": "p429_smartroutines",
               "default_timeout_ms": 2000, "float_tol": None, "cases": manifest},
              handle, indent=2)
    handle.write("\n")
print("generated", len(manifest), "cases")
