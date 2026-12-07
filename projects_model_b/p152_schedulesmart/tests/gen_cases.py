"""Generate the deterministic ScheduleSmart case corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
rng = random.Random(7777)


def block(*lines):
    return "\n".join(lines) + "\n"


def task(task_id, name, duration, priority, deadline):
    return "REGISTER id=%s name=%s duration=%d priority=%d deadline=%d" % (
        task_id, name, duration, priority, deadline)


cases = []
def add(case_id, tag, text, description):
    cases.append((case_id, tag, text, description))


add("01_smoke_basic", "smoke", block(
    task("alpha", "Alpha", 45, 70, 3),
    task("beta", "Beta", 30, 95, 1),
    "INSPECT id=alpha",
    "FILTER sort=priority",
    "REPORT",
    "EXIT"), "Register two tasks, inspect, filter and report.")

add("02_smoke_workflow", "smoke", block(
    task("a", "Design", 90, 80, 4),
    task("b", "Review", 40, 60, 2),
    task("c", "Ship", 25, 100, 1),
    "SCHEDULE start=0 days=4 capacity=120",
    "UPDATE id=b priority=90 deadline=3",
    "FILTER min_priority=90 sort=deadline limit=2",
    "REMOVE id=a",
    "ROLLBACK steps=1",
    "REPORT",
    "QUIT"), "Exercise cross-command state, schedule, rollback and quit.")

add("03_func_register_inspect", "functional", block(
    task("t1", "Plan", 15, 0, 0),
    task("t2", "Build", 60, 55, 5),
    task("t3", "Test", 35, 100, 9),
    "INSPECT id=t1", "INSPECT id=t2", "INSPECT id=t3",
    "FILTER sort=id limit=2", "EXIT"), "Cover full registration and inspect rendering.")

add("04_func_update_partial", "functional", block(
    task("u1", "Draft", 50, 30, 6),
    "UPDATE id=u1 name=Final",
    "INSPECT id=u1",
    "UPDATE id=u1 duration=20 priority=85",
    "UPDATE id=u1 deadline=2",
    "REPORT", "EXIT"), "Apply partial updates one field group at a time.")

add("05_func_remove_rollback", "functional", block(
    task("r1", "One", 10, 20, 1),
    task("r2", "Two", 20, 40, 2),
    task("r3", "Three", 30, 60, 3),
    "REMOVE id=r2",
    "ROLLBACK steps=1",
    "INSPECT id=r2",
    "REMOVE id=r1",
    "REMOVE id=r3",
    "ROLLBACK steps=2",
    "FILTER sort=id", "EXIT"), "Remove and replay multi-step rollback chains.")

add("06_func_schedule_priority", "functional", block(
    task("p1", "Low", 20, 10, 4),
    task("p2", "High", 20, 99, 4),
    task("p3", "Mid", 20, 60, 1),
    task("p4", "Tie", 20, 60, 2),
    "SCHEDULE start=0 days=4 capacity=60",
    "SCHEDULE start=2 days=3 capacity=40", "EXIT"), "Check priority-first greedy placement.")

add("07_func_schedule_capacity", "functional", block(
    task("c1", "Long", 55, 50, 3),
    task("c2", "Short", 25, 40, 3),
    task("c3", "Tiny", 10, 30, 3),
    task("c4", "Huge", 200, 90, 2),
    "SCHEDULE start=1 days=4 capacity=80",
    "UPDATE id=c4 duration=80",
    "SCHEDULE start=0 days=2 capacity=80", "EXIT"), "Exercise overflow, exact fit and day rollover.")

add("08_func_filter_bounds", "functional", block(
    task("f1", "A", 10, 20, 1),
    task("f2", "B", 20, 50, 3),
    task("f3", "C", 30, 80, 5),
    task("f4", "D", 40, 100, 7),
    "FILTER min_priority=50 max_deadline=5",
    "FILTER min_priority=80 sort=deadline",
    "FILTER max_deadline=1 sort=duration",
    "FILTER min_priority=101",
    "FILTER limit=2 sort=id", "EXIT"), "Test combined inclusive filter predicates.")

add("09_func_sort_ties", "functional", block(
    task("z9", "Zed", 30, 50, 2),
    task("a9", "Aye", 30, 50, 2),
    task("m9", "Em", 30, 50, 2),
    task("d9", "Dee", 10, 50, 4),
    "FILTER sort=priority",
    "FILTER sort=deadline",
    "FILTER sort=duration",
    "FILTER sort=id limit=3", "EXIT"), "Verify four sort modes and id tie-breaking.")

add("10_func_report_stats", "functional", block(
    task("s1", "S1", 5, 10, 1),
    task("s2", "S2", 10, 30, 2),
    task("s3", "S3", 15, 60, 3),
    task("s4", "S4", 20, 80, 4),
    task("s5", "S5", 25, 100, 5),
    "REPORT",
    "REMOVE id=s1",
    "REMOVE id=s2",
    "REPORT",
    "FILTER min_priority=60", "EXIT"), "Check means, median floor, p90 and high-priority count.")

add("11_edge_empty", "boundary", block(
    "", "REPORT", "FILTER", "FILTER limit=0",
    "SCHEDULE start=8 days=3 capacity=10",
    "ROLLBACK steps=1", "EXIT"), "All read commands on an empty registry.")

add("12_edge_thresholds", "boundary", block(
    task("e1", "Zero", 10, 0, 0),
    task("e2", "Hundred", 10, 100, 0),
    task("e3", "Bound", 10, 99, 1),
    "FILTER min_priority=0 max_deadline=0",
    "FILTER min_priority=100 max_deadline=0",
    "FILTER min_priority=99 max_deadline=1",
    "SCHEDULE start=0 days=2 capacity=10",
    "SCHEDULE start=0 days=2 capacity=9",
    "UPDATE id=e3 priority=100",
    "REPORT", "EXIT"), "Sweep exact inclusive and capacity thresholds.")

add("13_edge_zero_neg_extremes", "boundary", block(
    task("n1", "Minimal", 1, 0, 0),
    "UPDATE id=n1 duration=100000 priority=100 deadline=1000000",
    task("n2", "Large", 100000, 100, 1000000),
    "FILTER min_priority=100 max_deadline=1000000 sort=duration",
    "SCHEDULE start=0 days=1 capacity=100000",
    "UPDATE id=n2 duration=-1",
    "UPDATE id=n1 priority=101",
    "UPDATE id=n1 deadline=-5",
    "REGISTER id=n3 name=Bad duration=0 priority=0 deadline=0",
    "INSPECT id=n1", "EXIT"), "Probe zero, maxima and rejected negative/zero extremes.")

add("14_edge_single_and_ties", "boundary", block(
    "REGISTER id=one name=Solo duration=7 priority=33 deadline=2",
    "REPORT", "FILTER", "INSPECT id=one",
    "SCHEDULE start=0 days=1 capacity=7",
    task("tie1", "Tie", 7, 33, 2),
    task("tie2", "Tie", 7, 33, 2),
    "FILTER sort=priority", "REPORT",
    "SCHEDULE start=0 days=2 capacity=7", "EXIT"), "Single record, then equal-key records.")

add("15_cf_early_exits", "control_flow", block(
    task("x1", "Before", 20, 50, 2),
    "REPORT",
    "EXIT",
    task("x2", "Never", 20, 50, 2),
    "REPORT"), "Prove EXIT short-circuits every following line.")

add("16_cf_loop_continue_break", "control_flow", block(
    task("l1", "One", 10, 10, 1),
    "BOGUS",
    task("l2", "Two", 20, 80, 2),
    "UPDATE id=l1",
    "FILTER min_priority=0 max_deadline=10 sort=duration limit=1",
    "ROLLBACK steps=3",
    "FILTER sort=id limit=0",
    "SCHEDULE start=2 days=2 capacity=20",
    "QUIT extra=1",
    "REPORT",
    "EXIT"), "Alternate success/error paths and truncation controls.")

add("17_err_syntax_args", "error_handling", block(
    "NOPE",
    "REGISTER",
    "REGISTER id=bad name=x duration=9 priority=9 deadline=9 extra=1",
    "REGISTER id=bad name=x duration=9 duration=8 priority=9 deadline=9",
    "REGISTER id=bad name=x duration=abc priority=9 deadline=9",
    "FILTER min_priority=9 limit=wat",
    "FILTER sort=unknown",
    "SCHEDULE start=-1 days=2 capacity=5",
    "REPORT extra=1",
    "EXIT extra=1",
    "EXIT"), "Malformed syntax, duplicates, types and argument shape.")

add("18_err_domain_recovery", "error_handling", block(
    task("ok1", "Good", 25, 50, 3),
    "INSPECT id=missing",
    "REMOVE id=missing",
    "UPDATE id=missing duration=10",
    "UPDATE id=ok1 priority=200",
    "ROLLBACK steps=1",
    "ROLLBACK steps=99",
    task("ok1", "Duplicate", 10, 10, 1),
    task("ok2", "Recovered", 15, 70, 2),
    "FILTER sort=id",
    "ROLLBACK steps=0",
    "REGISTER id=ok3 name=After duration=5 priority=5 deadline=1",
    "REPORT", "EXIT"), "Invalid domain commands followed by valid recovery.")

stress = [task("x%03d" % i, "Job%03d" % i, rng.randint(5, 120),
               rng.randint(0, 100), rng.randint(1, 12)) for i in range(60)]
known = ["x%03d" % i for i in range(60)]
next_id = 60
for step in range(500):
    choice = rng.randint(0, 9)
    if choice <= 2:
        chosen = rng.choice(known)
        stress.append("UPDATE id=%s duration=%d priority=%d" % (
            chosen, rng.randint(5, 120), rng.randint(0, 100)))
    elif choice == 3:
        chosen = rng.choice(known)
        stress.append("REMOVE id=%s" % chosen)
        known.remove(chosen)
    elif choice == 4:
        stress.append("ROLLBACK steps=%d" % rng.randint(1, 4))
        known = ["x%03d" % i for i in range(next_id)]
    elif choice == 5:
        stress.append("SCHEDULE start=%d days=%d capacity=%d" % (
            rng.randint(0, 3), rng.randint(2, 20), rng.randint(40, 300)))
    elif choice == 6:
        stress.append("FILTER min_priority=%d max_deadline=%d sort=%s limit=%d" % (
            rng.randint(0, 90), rng.randint(1, 12),
            rng.choice(["priority", "deadline", "duration", "id"]),
            rng.randint(0, 25)))
    elif choice == 7:
        stress.append("REPORT")
    elif choice == 8:
        new_id = "x%03d" % next_id
        next_id += 1
        stress.append(task(new_id, "New%03d" % next_id, rng.randint(5, 120),
                           rng.randint(0, 100), rng.randint(1, 12)))
        known.append(new_id)
    else:
        chosen = rng.choice(known)
        stress.append("INSPECT id=%s" % chosen)
stress.append("EXIT")
add("19_stress_scale", "stress", block(*stress),
    "Roughly 560 deterministic interleaved scale commands.")

churn = []
for cycle in range(32):
    for slot in range(3):
        tid = "c%02d_%d" % (cycle, slot)
        churn.append(task(tid, "Churn%d" % slot, rng.randint(4, 50),
                          rng.randint(0, 100), rng.randint(0, 8)))
    churn.append("UPDATE id=c%02d_0 priority=%d deadline=%d" % (
        cycle, rng.randint(0, 100), rng.randint(0, 8)))
    churn.append("REMOVE id=c%02d_1" % cycle)
    churn.append("ROLLBACK steps=%d" % rng.randint(1, 3))
    churn.append("FILTER min_priority=%d max_deadline=%d sort=%s limit=3" % (
        rng.randint(0, 80), rng.randint(1, 8),
        rng.choice(["priority", "deadline", "duration", "id"])))
    churn.append("SCHEDULE start=%d days=%d capacity=%d" % (
        rng.randint(0, 2), rng.randint(1, 5), rng.randint(20, 120)))
    churn.append("INSPECT id=c%02d_2" % cycle)
churn.append("REPORT")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", block(*churn),
    "Create/update/remove/rollback/query cycles for every miniature epoch.")

CASES.mkdir(parents=True, exist_ok=True)
for old in list(CASES.glob("*.in")) + list(CASES.glob("*.out")):
    old.unlink()
manifest_cases = []
for case_id, tag, text, description in cases:
    in_file = "cases/%s.in" % case_id
    out_file = "cases/%s.out" % case_id
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    manifest_cases.append({
        "id": case_id, "tag": tag, "in_file": in_file, "out_file": out_file,
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description})
manifest = {"schema_version": "2.0", "task_id": "p152_schedulesmart",
            "default_timeout_ms": 2000, "float_tol": None,
            "cases": manifest_cases}
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(cases))
