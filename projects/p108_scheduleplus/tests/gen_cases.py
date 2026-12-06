"""Deterministic generator for the SchedulePlus semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
ENTRIES = []


def add(cid, tag, desc, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


add("01_smoke_basic", "smoke", "three adds, full listing and stats", [
    "ADD t1 plan 5 540 60",
    "ADD t2 sync 4 600 30",
    "ADD t3 write 3 660 45",
    "LIST 0 1440",
    "STATS",
])

add("02_smoke_workflow", "smoke", "create, update, undo and re-aggregate", [
    "ADD a design 4 480 90",
    "ADD b review 2 600 30",
    "UPDATE a 5 500 60",
    "LIST 400 700",
    "UNDO",
    "STATS",
    "UNDO",
    "STATS",
])

add("03_func_add_list", "functional", "window filtering across four listing ranges", [
    "ADD a1 alpha 3 0 120",
    "ADD b2 beta 5 90 30",
    "ADD c3 gamma 1 240 240",
    "ADD d4 delta 4 700 100",
    "ADD e5 eps 2 1300 140",
    "LIST 0 1440",
    "LIST 100 250",
    "LIST 480 700",
    "LIST 1200 1440",
    "STATS",
])

add("04_func_update_undo", "functional", "update replay restores previous slots", [
    "ADD k1 draft 2 100 60",
    "ADD k2 build 4 200 90",
    "UPDATE k1 5 300 120",
    "LIST 0 1440",
    "STATS",
    "UNDO",
    "LIST 0 1440",
    "UPDATE k2 1 0 45",
    "UNDO",
    "STATS",
])

add("05_func_delete_undo", "functional", "delete removes and undo re-inserts", [
    "ADD p1 one 3 60 30",
    "ADD p2 two 4 120 45",
    "ADD p3 three 5 200 60",
    "DEL p2",
    "LIST 0 1440",
    "STATS",
    "UNDO",
    "LIST 0 1440",
    "CONFLICT",
    "RANK 2",
])

add("06_func_rank_ties", "functional", "score collisions tie by start then id", [
    "ADD zz late 5 1439 1",
    "ADD aa early 4 439 10",
    "ADD bb twin 3 100 20",
    "ADD cc twin 3 100 30",
    "ADD dd high 5 0 60",
    "RANK 5",
    "RANK 2",
    "RANK 10",
])

add("07_func_conflict_pairs", "functional", "nested, chained and touching intervals", [
    "ADD a outer 3 0 200",
    "ADD b inner 4 50 50",
    "ADD c chain 2 200 100",
    "ADD d next 5 300 60",
    "ADD e tail 1 360 40",
    "CONFLICT",
    "DEL b",
    "CONFLICT",
    "STATS",
])

add("08_func_stats_aggregate", "functional", "integer mean, utilisation and priority buckets", [
    "ADD s1 a 1 0 7",
    "ADD s2 b 2 10 11",
    "ADD s3 c 3 30 13",
    "ADD s4 d 4 60 17",
    "ADD s5 e 5 90 19",
    "STATS",
    "UPDATE s1 5 0 1000",
    "STATS",
    "DEL s5",
    "STATS",
])

add("09_func_plan_weighted", "functional", "weighted interval selection beats greedy", [
    "ADD x1 a 4 0 120",
    "ADD x2 b 3 120 120",
    "ADD x3 c 5 0 240",
    "ADD x4 d 2 240 60",
    "PLAN 0 400",
    "PLAN 0 120",
    "PLAN 240 400",
    "PLAN 0 1440",
])

add("10_func_cross_state", "functional", "interleaved commands keep one coherent state", [
    "ADD q1 a 2 0 30",
    "ADD q2 b 5 30 30",
    "RANK 3",
    "UPDATE q1 4 15 45",
    "CONFLICT",
    "LIST 0 100",
    "UNDO",
    "DEL q2",
    "PLAN 0 1440",
    "STATS",
    "UNDO",
    "STATS",
])

add("11_edge_empty", "boundary", "empty stdin and whitespace-only stdin", [])

add("12_edge_thresholds", "boundary", "exact boundary acceptance and rejection", [
    "ADD edge ok 5 1439 1",
    "ADD over bad 5 1440 1",
    "ADD zero bad 5 0 0",
    "ADD p0 bad 0 0 10",
    "ADD p6 bad 6 0 10",
    "ADD last ok2 1 1430 10",
    "LIST 1439 1440",
    "LIST 1440 1440",
    "LIST 0 1440",
    "RANK 0",
    "RANK 1",
    "PLAN 1439 1440",
])

add("13_edge_zero_neg_extremes", "boundary", "negative and non-numeric fields rejected", [
    "ADD n1 neg -1 0 10",
    "ADD n2 neg2 3 -5 10",
    "ADD n3 neg3 3 0 -10",
    "ADD n4 zero 3 0 +10",
    "LIST -1 100",
    "LIST 0 -1",
    "PLAN -10 100",
    "STATS",
])

add("14_edge_single_and_ties", "boundary", "single task plus full tie ladders", [
    "ADD only one 3 720 10",
    "LIST 720 730",
    "RANK 1",
    "PLAN 0 1440",
    "ADD t1 tie 2 100 10",
    "ADD t2 tie 2 100 10",
    "ADD t3 tie 2 100 10",
    "RANK 9",
    "CONFLICT",
    "PLAN 0 1440",
])

add("15_cf_early_exits", "control_flow", "unknown command, quit barrier and recovery", [
    "ADD e1 a 3 0 20",
    "BOGUS 1 2",
    "ADD",
    "QUIT",
    "ADD e2 b 4 0 20",
    "STATS",
])

add("16_cf_loop_continue_break", "control_flow", "guards skip entries inside long scans", [
    "ADD f1 a 1 0 50",
    "ADD f2 b 5 50 50",
    "ADD f3 c 2 100 50",
    "ADD f4 d 4 150 50",
    "ADD f5 e 3 200 50",
    "LIST 60 260",
    "RANK 4",
    "PLAN 50 260",
    "PLAN 0 100",
    "DEL f2",
    "PLAN 0 260",
    "CONFLICT",
    "STATS",
])

add("17_err_syntax_args", "error_handling", "syntax, arity and type failures then recovery", [
    "ADD",
    "ADD a",
    "ADD a t 3 0",
    "ADD a t x 0 10",
    "ADD a t 3 0 10 extra",
    "UPDATE",
    "UPDATE a 3 0",
    "UPDATE a three 0 10",
    "DEL",
    "DEL a b",
    "LIST 1",
    "LIST 1 x",
    "RANK",
    "RANK two",
    "PLAN 1",
    "ADD ok good 3 0 10",
    "STATS",
])

add("18_err_domain_recovery", "error_handling", "duplicate and missing ids recover cleanly", [
    "ADD a t 3 0 10",
    "ADD a u 4 0 10",
    "UPDATE missing 3 0 10",
    "DEL missing",
    "ADD b t 2 10 10",
    "UPDATE b 0 0 10",
    "UPDATE b 9 0 10",
    "UPDATE b 3 2000 10",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "LIST 0 1440",
])

add("19_stress_scale", "stress", "hundreds of deterministic chained operations", [])

add("20_stress_adversarial_churn", "stress", "interleaved add/update/del/undo/query churn", [])

add("21_edge_plan_boundaries", "boundary", "plan windows clipped at task edges", [
    "ADD g1 a 5 100 100",
    "ADD g2 b 4 100 100",
    "ADD g3 c 3 200 100",
    "PLAN 100 200",
    "PLAN 101 200",
    "PLAN 100 199",
    "PLAN 0 1439",
    "PLAN 0 1440",
    "DEL g1",
    "PLAN 0 1440",
])

add("22_edge_stats_empty", "boundary", "stats and queries on an empty store", [
    "STATS",
    "LIST 0 1440",
    "RANK 5",
    "CONFLICT",
    "PLAN 0 1440",
    "UNDO",
    "STATS",
    "ADD tmp x 1 0 1",
    "DEL tmp",
    "STATS",
])

rng = random.Random(2026)
lines19 = []
for i in range(190):
    tid = "s%03d" % i
    prio = rng.randint(1, 5)
    start = rng.randrange(0, 1440)
    dur = rng.choice([15, 30, 45, 60, 90, 120])
    if start + dur > 1440:
        dur = 1440 - start
    lines19.append("ADD %s t%s %d %d %d" % (tid, tid, prio, start, dur))
    if i % 9 == 4:
        lines19.append("RANK %d" % rng.randint(1, 8))
    if i % 11 == 5:
        lines19.append("STATS")
    if i % 13 == 6:
        lines19.append("CONFLICT")
for i in range(190):
    tid = "s%03d" % i
    if i % 3 == 0:
        lines19.append("UPDATE %s %d %d %d" % (tid, rng.randint(1, 5), rng.randrange(0, 1400), 20))
    elif i % 3 == 1:
        lines19.append("DEL %s" % tid)
    else:
        lines19.append("LIST %d %d" % (rng.randrange(0, 1200), rng.randrange(600, 1441)))
for i in range(80):
    lines19.append("UNDO")
for i in range(60):
    lo = rng.randrange(0, 1200)
    lines19.append("PLAN %d %d" % (lo, lo + rng.randint(60, 240)))
lines19.append("STATS")
add("19_stress_scale", "stress", "hundreds of deterministic chained operations", lines19)

lines20 = []
for i in range(50):
    tid = "c%02d" % i
    base = (i * 37) % 1400
    lines20.append("ADD %s n%d %d %d 30" % (tid, i, (i % 5) + 1, base))
    lines20.append("UPDATE %s %d %d 45" % (tid, (i % 4) + 2, (base + 11) % 1400))
    lines20.append("UNDO")
    if i % 2 == 0:
        lines20.append("DEL %s" % tid)
        lines20.append("UNDO")
    lines20.append("LIST %d %d" % (base, base + 120))
    if i % 5 == 0:
        lines20.append("RANK 4")
        lines20.append("CONFLICT")
    if i % 7 == 0:
        lines20.append("PLAN 0 1440")
        lines20.append("STATS")
lines20.append("STATS")
add("20_stress_adversarial_churn", "stress", "interleaved add/update/del/undo/query churn", lines20)

manifest = {
    "schema_version": "2.0",
    "task_id": "p108_scheduleplus",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as fh:
    json.dump(manifest, fh, indent=2)
    fh.write("\n")
print("generated %d cases" % len(ENTRIES))
