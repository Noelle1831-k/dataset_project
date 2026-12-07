"""Generate 20 deterministic TimeWise cases and the manifest."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p360_timewise"


def add(task_id, priority, duration, deadline, title):
    return "ADD %d %d %d %d %s" % (task_id, priority, duration, deadline, title)


def update(task_id, priority, duration, deadline):
    return "UPDATE %d %d %d %d" % (task_id, priority, duration, deadline)


def write_case(name, tag, description, lines):
    path = os.path.join(CASE_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    entry = {
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }
    return entry


def basic_cases():
    cases = []
    lines = [
        add(1, 5, 60, 300, "Write the launch checklist"),
        add(2, 2, 45, 900, "Archive  old   meeting notes"),
        "RANK 3",
        "QUERY TODO 1 5",
        "STATS",
    ]
    cases.append(write_case("01_smoke_basic", "smoke", "Create two tasks and read rank, query and stats", lines))

    lines = [
        add(11, 4, 120, 200, "Prepare budget review"),
        add(12, 3, 30, 100, "Reply to client email"),
        "PLAN 130",
        "DONE 12",
        "UNDO",
        "QUERY ALL 1 5",
        "STATS",
        "QUIT",
        add(13, 5, 10, 50, "Fix blocker"),
    ]
    cases.append(write_case("02_smoke_workflow", "smoke", "Plan, complete, undo and stop on QUIT", lines))
    return cases


def functional_cases():
    cases = []
    lines = [
        add(5, 4, 90, 400, "Draft quarterly report"),
        add(6, 2, 15, 1200, "Water the office plants"),
        update(5, 5, 120, 250),
        update(6, 1, 15, 1200),
        "QUERY TODO 4 5",
        "RANK 5",
        "STATS",
    ]
    cases.append(write_case("03_func_add_update", "functional", "Add and update tasks, then rank the survivors", lines))

    lines = [
        add(21, 3, 60, 500, "Triage bug queue"),
        add(22, 5, 25, 80, "Escalate outage"),
        add(23, 1, 200, 3000, "Read design doc"),
        "DONE 22",
        "DEL 21",
        "DONE 22",
        "DEL 21",
        update(21, 3, 60, 500),
        "DONE 22",
        add(21, 3, 60, 500, "Triage bug queue again"),
        "QUERY ALL 1 5",
        "STATS",
    ]
    cases.append(write_case("04_func_delete_done", "functional", "Delete, duplicate and repeated completion errors", lines))

    lines = [
        add(31, 2, 40, 700, "Book train tickets"),
        add(32, 3, 35, 650, "Review pull request"),
        add(33, 5, 80, 100, "Release hotfix"),
        update(31, 4, 40, 700),
        "DEL 32",
        "DONE 33",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "QUERY ALL 1 5",
    ]
    cases.append(write_case("05_func_undo_stack", "functional", "Deep undo replay back to the initial store", lines))

    lines = [
        add(41, 5, 120, 400, "Ship release"),
        add(42, 4, 60, 900, "Write docs"),
        add(43, 3, 90, 100, "Review code"),
        add(44, 5, 45, 200, "Fix critical bug"),
        add(45, 1, 30, 2000, "Clean inbox"),
        "PLAN 100000",
        "PLAN 0",
        "PLAN 165",
        "PLAN 160",
        "PLAN 120",
    ]
    cases.append(write_case("06_func_plan_capacity", "functional", "Greedy planning across several capacity windows", lines))

    lines = [
        add(51, 4, 20, 100, "Alpha"),
        add(52, 4, 20, 100, "Beta"),
        add(53, 4, 20, 200, "Gamma"),
        add(54, 5, 50, 500, "Delta"),
        add(55, 3, 10, 0, "Epsilon"),
        "RANK 2",
        "RANK 10",
        "RANK 1",
        "DONE 54",
        "RANK 3",
    ]
    cases.append(write_case("07_func_rank_ties", "functional", "Score ties resolved by ascending task id", lines))

    lines = [
        add(61, 1, 10, 10, "Low chore"),
        add(62, 3, 20, 20, "Medium task"),
        add(63, 5, 30, 30, "High task"),
        "DONE 62",
        "QUERY TODO 1 5",
        "QUERY DONE 1 5",
        "QUERY ALL 2 2",
        "QUERY ALL 1 1",
        "QUERY TODO 4 5",
    ]
    cases.append(write_case("08_func_query_filters", "functional", "Status filters and inclusive priority ranges", lines))

    lines = [
        add(71, 1, 10, 500, "One"),
        add(72, 2, 20, 300, "Two"),
        add(73, 3, 30, 300, "Three"),
        add(74, 4, 40, 100, "Four"),
        "STATS",
        "DONE 71",
        "DONE 72",
        "STATS",
        "DEL 74",
        "STATS",
    ]
    cases.append(write_case("09_func_stats_aggregate", "functional", "Integer mean, median and deadline stats", lines))

    lines = [
        add(81, 2, 30, 800, "Gather metrics"),
        add(82, 4, 50, 600, "Draft summary"),
        "DONE 81",
        "PLAN 60",
        "RANK 5",
        update(81, 5, 20, 100),
        "QUERY ALL 4 5",
        "PLAN 20",
        "DEL 82",
        "STATS",
        "UNDO",
        "QUERY ALL 1 5",
    ]
    cases.append(write_case("10_func_cross_command", "functional", "State carries across plan, rank, update and undo", lines))
    return cases


def boundary_cases():
    cases = []
    cases.append(write_case("11_edge_empty", "boundary", "Whitespace-only stdin yields no output", ["   ", "", "\t", "  "]))
    lines = [
        add(1, 1, 1, 0, "Minimum valid"),
        add(999999, 5, 1440, 20000, "Maximum valid"),
        add(2, 1, 1, 20000, "Deadline edge"),
        "RANK 2",
        "PLAN 100000",
        "QUERY ALL 1 5",
        "STATS",
    ]
    cases.append(write_case("12_edge_thresholds", "boundary", "Inclusive limits for every numeric field", lines))

    lines = [
        "ADD 0 3 60 100 Zero id",
        "ADD -5 3 60 100 Negative id",
        "ADD 1 0 60 100 Zero priority",
        "ADD 1 6 60 100 Priority too high",
        "ADD 1 1 0 100 Zero duration",
        "ADD 1 1 1441 100 Duration too high",
        "ADD 1 1 60 -1 Negative deadline",
        "ADD 1 1 60 20001 Deadline too high",
        "RANK 0",
        "RANK -2",
        "PLAN -1",
        "PLAN 100001",
        "ADD 7 5 60 0 Extreme survivor",
        "ADD 8 1 1 20000 Slow lane",
        "QUERY ALL 1 5",
        "STATS",
    ]
    cases.append(write_case("13_edge_zero_neg_extremes", "boundary", "Zero and negative extremes rejected before recovery", lines))

    lines = [
        add(90, 3, 45, 500, "Solo task"),
        "RANK 1",
        "PLAN 44",
        "PLAN 45",
        "PLAN 46",
        "DONE 90",
        "RANK 3",
        add(91, 3, 45, 500, "Twin task"),
        "RANK 2",
        "QUERY ALL 3 3",
        "STATS",
    ]
    cases.append(write_case("14_edge_single_and_ties", "boundary", "Single task, exact capacity boundary and twin ties", lines))
    return cases


def control_cases():
    cases = []
    lines = ["", add(1, 2, 30, 100, "Early task"), "QUERY TODO 1 5", "QUIT", add(2, 5, 10, 10, "Never added"), "STATS", "QUIT"]
    cases.append(write_case("15_cf_early_exits", "control_flow", "QUIT ends the stream before trailing commands", lines))

    lines = [
        add(1, 5, 100, 10, "Big urgent"),
        add(2, 4, 90, 20, "Big next"),
        add(3, 3, 10, 30, "Small third"),
        add(4, 2, 10, 40, "Small fourth"),
        add(5, 1, 10, 50, "Small fifth"),
        "PLAN 110",
        "QUERY TODO 3 3",
        "RANK 4",
        "DEL 3",
        "UNDO",
        "UNDO",
        "STATS",
    ]
    cases.append(write_case("16_cf_loop_recovery", "control_flow", "Planning skips oversized work and keeps scanning", lines))
    return cases


def error_cases():
    cases = []
    lines = [
        "ADD",
        "ADD 1 2 3",
        "ADD one 2 30 100 Broken",
        "ADD 2 3 30 100",
        "UPDATE 3 4 50",
        "UPDATE 3 4 50 100 9",
        "DEL",
        "DEL 1 2",
        "DONE",
        "UNDO extra",
        "STATS extra",
        "NOTACOMMAND 4 5",
        "QUERY MAYBE 1 5",
        "QUERY TODO 5 1",
        "RANK",
        "PLAN",
        "PLAN 1 2",
        "ADD 4 2 30 100 Good after errors",
        "STATS",
    ]
    cases.append(write_case("17_err_syntax_args", "error_handling", "Arity, type and domain failures then recovery", lines))

    lines = [
        add(1, 2, 30, 100, "Existing"),
        "ADD 1 3 40 200 Duplicate id",
        "UPDATE 9 3 40 200",
        "DEL 9",
        "DONE 9",
        "DONE 1",
        "DONE 1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY ALL 1 5",
        "STATS",
        add(2, 5, 10, 5, "Fresh after recovery"),
        "RANK 3",
    ]
    cases.append(write_case("18_err_domain_recovery", "error_handling", "Duplicate, missing and exhausted undo stay recoverable", lines))
    return cases


def stress_cases():
    rnd = random.Random(2026)
    cases = []
    lines = []
    for index in range(300):
        task_id = 1000 + index
        priority = 1 + (index * 7 + rnd.randint(0, 3)) % 5
        duration = 5 + (index * 13 + rnd.randint(0, 11)) % 240
        deadline = 50 + (index * 37) % 9000
        lines.append(add(task_id, priority, duration, deadline, "Stress task %d" % task_id))
    for index in range(60):
        task_id = 1000 + (index * 5) % 300
        priority = 1 + (index * 3) % 5
        duration = 10 + (index * 17) % 300
        deadline = 100 + (index * 41) % 8000
        lines.append(update(task_id, priority, duration, deadline))
    for index in range(60):
        lines.append("DONE %d" % (1000 + index))
    for index in range(40):
        lines.append("DEL %d" % (1100 + index))
    for index in range(40):
        lines.append("UNDO")
    for index in range(60):
        status = ["ALL", "TODO", "DONE"][index % 3]
        lines.append("QUERY %s %d %d" % (status, 1 + index % 3, 3 + index % 3))
    for index in range(30):
        lines.append("STATS")
    for index in range(30):
        lines.append("PLAN %d" % (60 + (index * 53) % 900))
    for index in range(30):
        lines.append("RANK %d" % (1 + (index * 11) % 40))
    cases.append(write_case("19_stress_scale", "stress", "Six hundred plus commands over a large task store", lines))

    lines = []
    live = []
    for index in range(120):
        task_id = 5000 + index
        priority = 1 + (index * 5 + rnd.randint(0, 2)) % 5
        duration = 10 + (index * 9) % 180
        deadline = 20 + (index * 23) % 5000
        lines.append(add(task_id, priority, duration, deadline, "Churn task %d" % task_id))
        live.append(task_id)
        if index % 3 == 0 and live:
            victim = live.pop(0)
            lines.append("DEL %d" % victim)
            lines.append("UNDO")
            live.append(victim)
        if index % 4 == 0:
            lines.append("DONE %d" % task_id)
        if index % 5 == 0:
            lines.append("UPDATE %d %d %d %d" % (task_id, 1 + index % 5, 15 + index % 100, index * 3 % 4000))
        if index % 2 == 0:
            lines.append("QUERY TODO 1 5")
        if index % 7 == 0:
            lines.append("PLAN %d" % (100 + index * 4))
        if index % 11 == 0:
            lines.append("RANK 7")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUERY ALL 1 5")
    cases.append(write_case("20_stress_churn", "stress", "Interleaved add, update, done, delete and undo churn", lines))
    return cases


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    cases = []
    cases.extend(basic_cases())
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.extend(stress_cases())
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
