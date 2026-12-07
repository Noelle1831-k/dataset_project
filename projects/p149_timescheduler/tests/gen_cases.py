"""Deterministic fixture generator for TimeScheduler semantic-preservation tests."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)
CASES = []


def add(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text,
    })


def task_id(index):
    return "t%03d" % index


def add_line(index, priority=None, duration=None, deadline=None):
    priority = RNG.randint(1, 5) if priority is None else priority
    duration = RNG.randint(1, 120) if duration is None else duration
    deadline = RNG.randint(0, 5000) if deadline is None else deadline
    return "ADD %s T%03d %d %d %d" % (
        task_id(index), index, priority, duration, deadline)


add("01_smoke_basic", "smoke", "Basic add, rank and counters", [
    "ADD a Alpha 3 30 500",
    "ADD b Beta 1 60 200",
    "STATS",
    "RANK 5",
    "QUIT",
])

add("02_smoke_workflow", "smoke", "Planning and undo workflow", [
    "ADD a Alpha 4 40 20",
    "ADD b Beta 5 30 10",
    "ADD c Gamma 2 25 40",
    "PLAN 480 600",
    "STATS",
    "COMPLETE b",
    "RANK 5",
    "UNDO",
    "DELETE c",
    "STATS",
])

add("03_func_crud", "functional", "Create, update, complete and delete", [
    "ADD a Alpha 3 30 500",
    "ADD b Beta 1 60 200",
    "UPDATE a 5 20 100",
    "STATS",
    "COMPLETE a",
    "STATS",
    "DELETE b",
    "STATS",
    "RANK 10",
])

lines = [
    "ADD a A 2 40 50",
    "ADD b B 5 30 20",
    "ADD c C 4 20 10",
    "ADD d D 5 25 15",
    "PLAN 480 600",
    "STATS",
    "RANK 3",
]
add("04_func_priority_plan", "functional", "Priority ordering and sequential packing", lines)

lines = [
    "ADD big Big 5 80 10",
    "ADD med Med 4 60 20",
    "ADD small Small 3 20 30",
    "PLAN 0 100",
    "STATS",
    "RANK 5",
]
add("05_func_plan_skip", "functional", "A skipped block lets a later task fit exactly", lines)

lines = [
    "ADD z Zulu 3 10 4",
    "ADD a Alpha 3 10 4",
    "ADD m Mike 3 10 4",
    "ADD low Low 1 10 2",
    "RANK 10",
]
add("06_func_rank_ties", "functional", "Score ties fall back to deadline then id", lines)

lines = [
    "ADD a Alpha 2 30 100",
    "UPDATE a 5 10 20",
    "RANK 5",
    "COMPLETE a",
    "RANK 5",
    "UPDATE a 1 5 0",
    "UNDO",
    "RANK 5",
    "STATS",
]
add("07_func_update_complete", "functional", "Update, completion and failed-command undo isolation", lines)

lines = [
    "ADD a Alpha 3 10 5",
    "ADD b Beta 4 20 4",
    "DELETE b",
    "DELETE b",
    "DELETE a",
    "STATS",
    "DELETE a",
    "UNDO",
    "STATS",
    "RANK 5",
]
add("08_func_delete", "functional", "Delete, missing-id recovery and rollback", lines)

lines = [
    "ADD a Alpha 1 5 5",
    "ADD b Beta 2 6 6",
    "ADD c Gamma 3 7 7",
    "PLAN 0 60",
    "UPDATE a 5 8 8",
    "COMPLETE b",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
]
add("09_func_undo_chain", "functional", "Six state transitions replayed in reverse", lines)

lines = [
    "ADD a Alpha 5 30 5",
    "ADD b Beta 4 20 10",
    "ADD c Gamma 3 10 15",
    "PLAN 0 60",
    "STATS",
    "DELETE a",
    "PLAN 0 60",
    "STATS",
    "COMPLETE b",
    "STATS",
]
add("10_func_cross_state", "functional", "Cross-command interactions after schedule changes", lines)

add("11_edge_empty", "boundary", "Empty and whitespace-only input produces no output", ["", "   ", "\t"])

lines = [
    "ADD max Max 5 1440 0",
    "ADD min Min 1 1 100000",
    "ADD badp0 P 0 1 1",
    "ADD badp6 P 6 1 1",
    "ADD badp P nope 1 1",
    "ADD d0 D 3 0 1",
    "ADD d1441 D 3 1441 1",
    "ADD dl100001 D 3 1 100001",
    "ADD mark Mark 2 2 2",
    "PLAN 0 1441",
    "PLAN 1439 1440",
    "PLAN 0 0",
    "PLAN 0 1440",
    "STATS",
]
add("12_edge_thresholds", "boundary", "Inclusive limits, exact fit and invalid window ends", lines)

lines = [
    "ADD -bad Nope 1 10 0",
    "ADD z Zero 1 10 0",
    "UPDATE z -1 10 0",
    "UPDATE z 1 -10 0",
    "UPDATE z 1 10 -1",
    "ADD huge Huge 1 999999999999999999999999 0",
    "RANK -1",
    "PLAN -5 10",
    "ADD q Query 01 001 0",
    "STATS",
]
add("13_edge_zero_neg_extremes", "boundary", "Signs, zero and overflowing numeric tokens", lines)

lines = [
    "ADD one Only 3 15 5",
    "RANK 1",
    "RANK 2",
    "STATS",
    "ADD aa AA 2 10 10",
    "ADD bb BB 2 10 10",
    "PLAN 0 30",
    "STATS",
    "COMPLETE one",
]
add("14_edge_single_and_ties", "boundary", "One-task state and equal-key planning order", lines)

lines = [
    "bogus",
    "ADD a A 2 20 50",
    "ADD a Dup 2 20 50",
    "UPDATE a 0 20 50",
    "UPDATE a 3 10 20",
    "COMPLETE a",
    "COMPLETE a",
    "RANK 0",
    "RANK 3",
    "STATS",
    "QUIT",
    "ADD ignored I 1 1 1",
    "RANK 3",
]
add("15_cf_early_exits", "control_flow", "Guard failures, duplicate guard and QUIT short-circuit", lines)

lines = [
    "ADD big Big 5 80 100",
    "ADD mid Mid 4 60 90",
    "ADD small Small 3 20 80",
    "ADD exact Exact 2 10 70",
    "PLAN 0 100",
    "PLAN 0 90",
    "STATS",
    "QUIT",
]
add("16_cf_loop_continue_break", "control_flow", "Planning continue paths and exact boundary fills", lines)

lines = [
    "ADD",
    "ADD a A",
    "ADD a A 2 20 50 extra",
    "UPDATE",
    "UPDATE a",
    "UPDATE a x 20 50",
    "DELETE",
    "DELETE a b",
    "COMPLETE",
    "COMPLETE a",
    "PLAN",
    "PLAN 0",
    "PLAN 0 10 20",
    "RANK",
    "RANK a",
    "STATS now",
    "STATS extra",
    "UNDO extra",
    "UNKNOWN",
    "QUIT",
]
add("17_err_syntax_args", "error_handling", "Missing, extra and non-integer arguments", lines)

lines = [
    "ADD valid Task 3 40 200",
    "UPDATE missing 2 20 10",
    "UPDATE valid 9 20 10",
    "DELETE missing",
    "COMPLETE missing",
    "PLAN 100 100",
    "RANK 501",
    "ADD valid Duplicate 2 10 5",
    "PLAN 0 50",
    "COMPLETE valid",
    "UPDATE valid 1 10 1",
    "STATS",
    "UNDO",
    "STATS",
]
add("18_err_domain_recovery", "error_handling", "Domain errors do not poison later valid state", lines)

lines = []
for index in range(480):
    lines.append(add_line(index))
for _ in range(100):
    index = RNG.randrange(480)
    lines.append("UPDATE %s %d %d %d" % (
        task_id(index), RNG.randint(1, 5), RNG.randint(1, 120), RNG.randint(0, 5000)))
for _ in range(30):
    lines.append("COMPLETE " + task_id(RNG.randrange(480)))
lines.append("PLAN %d %d" % (RNG.randint(0, 500), RNG.randint(1000, 1440)))
lines.append("RANK 100")
lines.append("STATS")
for _ in range(20):
    lines.append("UNDO")
lines.append("STATS")
lines.append("QUIT")
add("19_stress_scale", "stress", "480 tasks, 100 updates, planning, ranking and 20 undos", lines)

lines = []
known = []
for index in range(80):
    lines.append("ADD s%03d Seed%03d %d %d %d" % (
        index, index, RNG.randint(1, 5), RNG.randint(1, 90), RNG.randint(0, 3000)))
    known.append("s%03d" % index)
for step in range(520):
    action = RNG.randrange(10)
    if action == 0:
        new_id = "x%03d" % step
        lines.append("ADD %s New%03d %d %d %d" % (
            new_id, step, RNG.randint(1, 5), RNG.randint(1, 90), RNG.randint(0, 3000)))
        known.append(new_id)
    elif action == 1:
        chosen = RNG.choice(known)
        lines.append("UPDATE %s %d %d %d" % (
            chosen, RNG.randint(1, 5), RNG.randint(1, 90), RNG.randint(0, 3000)))
    elif action == 2:
        chosen = RNG.choice(known)
        lines.append("DELETE " + chosen)
    elif action == 3:
        chosen = RNG.choice(known)
        lines.append("COMPLETE " + chosen)
    elif action == 4:
        start = RNG.randint(0, 800)
        lines.append("PLAN %d %d" % (start, start + RNG.randint(1, 640)))
    elif action == 5:
        lines.append("RANK %d" % RNG.randint(1, 12))
    elif action == 6:
        lines.append("STATS")
    elif action == 7:
        lines.append("UNDO")
    elif action == 8:
        lines.append("UPDATE ghost%03d 2 5 5" % step)
    else:
        lines.append("DELETE ghost%03d" % step)
lines.append("STATS")
lines.append("QUIT")
add("20_stress_adversarial_churn", "stress", "520 interleaved create/update/delete/complete/plan/undo actions", lines)

lines = [
    "ADD a A 1 1 0",
    "ADD b B 2 1 0",
    "PLAN 0 1",
    "STATS",
    "PLAN 10 11",
    "PLAN 1439 1440",
    "PLAN 0 2",
    "STATS",
    "QUIT",
]
add("21_func_plan_edges", "functional", "One-minute windows and exact slot boundaries", lines)

lines = [
    "UNDO",
    "STATS",
    "ADD a A 1 5 1",
    "UNDO",
    "STATS",
    "ADD b B 2 6 2",
    "RANK 5",
    "UNDO",
    "RANK 5",
    "UNDO",
    "UNDO",
    "QUIT",
]
add("22_err_undo_empty_recovery", "error_handling", "Empty history followed by valid add/undo cycles", lines)


def write_all():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        filename = case["id"] + ".in"
        path = os.path.join(CASE_DIR, filename)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + filename,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p149_timescheduler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    write_all()
