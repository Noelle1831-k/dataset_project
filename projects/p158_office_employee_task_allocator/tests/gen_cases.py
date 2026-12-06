"""Deterministic generator for the 22-case semantic-preservation suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
TASK_ID = "p158_office_employee_task_allocator"


def add(bucket, cid, tag, desc, lines):
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines) + "\n"
    bucket.append({"id": cid, "tag": tag, "desc": desc, "text": text})


def stress_scale():
    rng = random.Random(2026)
    skills = ["code", "ops", "doc", "test"]
    lines = []
    for i in range(1, 17):
        lines.append("EMP %d emp%d code,ops,doc,test 150" % (i, i))
    for i in range(130):
        tid = 1000 + i
        lines.append("TASK %d task%d %s %d %d %d" % (
            tid, i, skills[rng.randrange(4)], rng.randint(1, 9),
            rng.randint(1, 5), rng.randint(1, 60)))
        lines.append("ASSIGN %d %d" % (tid, rng.randint(1, 16)))
    for i in range(90):
        lines.append("PROG %d %d" % (
            1000 + rng.randrange(130),
            rng.choice([10, 25, 40, 55, 70, 85, 100])))
    for i in range(40):
        tid = 1000 + rng.randrange(130)
        if rng.randrange(2) == 0:
            lines.append("MOVE %d" % tid)
        else:
            lines.append("ASSIGN %d %d" % (tid, rng.randint(1, 16)))
    for i in range(20):
        lines.append("REPORT SEARCH %s" % skills[rng.randrange(4)])
    for i in range(80):
        pick = rng.randrange(6)
        if pick == 0:
            lines.append("REPORT EMP")
        elif pick == 1:
            lines.append("REPORT TASKS")
        elif pick == 2:
            lines.append("REPORT STATS %d" % rng.randint(1, 60))
        elif pick == 3:
            lines.append("REPORT RANK %d" % rng.randint(1, 6))
        elif pick == 4:
            lines.append("REPORT OVERDUE %d" % rng.randint(1, 60))
        else:
            lines.append("UNDO")
    lines.append("REPORT STATS 30")
    return lines


def stress_churn():
    rng = random.Random(4242)
    lines = []
    for i in range(1, 9):
        lines.append("EMP %d churn%d code,ops,doc,test 400" % (i, i))
    for i in range(40):
        tid = 2000 + i
        lines.append("TASK %d job%d %s %d %d %d" % (
            tid, i, ["code", "ops", "doc", "test"][rng.randrange(4)],
            rng.randint(1, 12), rng.randint(1, 5), rng.randint(1, 50)))
    for i in range(300):
        pick = rng.randrange(7)
        tid = 2000 + rng.randrange(40)
        eid = rng.randint(1, 8)
        if pick == 0:
            lines.append("ASSIGN %d %d" % (tid, eid))
        elif pick == 1:
            lines.append("PROG %d %d" % (tid, rng.choice([5, 20, 45, 60, 80, 100])))
        elif pick == 2:
            lines.append("MOVE %d" % tid)
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append("REPORT EMP %d" % eid)
        elif pick == 5:
            lines.append("REPORT OVERDUE %d" % rng.randint(5, 45))
        else:
            lines.append("REPORT SEARCH %s" % ["code", "ops", "doc", "test"][rng.randrange(4)])
    lines.append("REPORT STATS 25")
    lines.append("UNDO")
    lines.append("REPORT TASKS")
    return lines


def build():
    cases = []
    add(cases, "01_smoke_basic", "smoke", "one employee, one task, assign and drill-down", [
        "EMP 1 alice code,test 8",
        "TASK 101 login code 4 3 20",
        "ASSIGN 101 1",
        "REPORT EMP 1",
    ])
    add(cases, "02_smoke_workflow", "smoke", "two employees, two tasks, progress and stats", [
        "EMP 1 alice code 10",
        "EMP 2 bob code,doc 7",
        "TASK 201 feature code 5 4 12",
        "TASK 202 manual doc 2 2 8",
        "ASSIGN 201 1",
        "ASSIGN 202 2",
        "PROG 201 30",
        "PROG 201 70",
        "REPORT TASKS",
        "REPORT STATS 10",
    ])
    add(cases, "03_func_emp_crud", "functional", "employee create, duplicate guard and undo delete", [
        "EMP 5 carol ops 12",
        "EMP 3 dave dev,ops 9",
        "EMP 5 carol ops 12",
        "REPORT EMP",
        "UNDO",
        "REPORT EMP",
        "REPORT EMP 99",
        "REPORT EMP -3",
    ])
    add(cases, "04_func_task_crud", "functional", "task create, duplicate guard, listings and skill scan", [
        "EMP 1 alice code,doc 20",
        "TASK 10 build code 6 4 30",
        "TASK 11 review doc 2 2 12",
        "TASK 10 again code 1 1 1",
        "REPORT TASKS",
        "REPORT SEARCH doc",
        "UNDO",
        "REPORT SEARCH doc",
        "REPORT TASKS",
    ])
    add(cases, "05_func_assign_reassign", "functional", "assignment transfer moves load between employees", [
        "EMP 1 alice code,qa 8",
        "EMP 2 bob code 20",
        "TASK 10 parser code 4 3 15",
        "ASSIGN 10 1",
        "ASSIGN 10 1",
        "ASSIGN 10 2",
        "REPORT EMP 1",
        "REPORT EMP 2",
        "MOVE 10",
        "REPORT EMP 2",
        "ASSIGN 10 2",
        "UNDO",
        "REPORT TASKS",
    ])
    add(cases, "06_func_capacity_skill", "functional", "skill mismatch and exact capacity boundaries", [
        "EMP 1 alice code 6",
        "EMP 2 bob doc 10",
        "TASK 10 impl code 4 3 9",
        "TASK 11 impl2 code 3 3 9",
        "ASSIGN 10 2",
        "ASSIGN 10 1",
        "ASSIGN 11 1",
        "PROG 10 50",
        "PROG 11 100",
        "MOVE 10",
        "ASSIGN 11 1",
        "ASSIGN 10 1",
        "REPORT EMP",
    ])
    add(cases, "07_func_progress_lifecycle", "functional", "monotonic progress, completion and done guards", [
        "EMP 1 alice code 10",
        "TASK 10 t1 code 5 2 20",
        "ASSIGN 10 1",
        "PROG 10 0",
        "PROG 10 25",
        "PROG 10 25",
        "PROG 10 75",
        "PROG 10 100",
        "ASSIGN 10 1",
        "PROG 10 100",
        "REPORT EMP 1",
        "MOVE 10",
        "REPORT TASKS",
    ])
    add(cases, "08_func_report_listings", "functional", "all listing modes over mixed task states", [
        "EMP 2 bob qa,code 12",
        "EMP 1 alice code 8",
        "EMP 3 cara doc 5",
        "TASK 30 zeta doc 2 1 4",
        "TASK 10 alpha code 3 5 9",
        "TASK 20 beta qa 4 3 7",
        "ASSIGN 10 2",
        "ASSIGN 20 2",
        "PROG 20 100",
        "ASSIGN 30 3",
        "REPORT TASKS",
        "REPORT EMP",
        "REPORT OVERDUE 8",
        "REPORT SEARCH code",
        "REPORT SEARCH doc",
        "REPORT SEARCH missing",
    ])
    add(cases, "09_func_rank_tiebreak", "functional", "utilization ties broken by load then id", [
        "EMP 2 two code 20",
        "EMP 1 one code 10",
        "EMP 4 four code 8",
        "EMP 3 three code 4",
        "EMP 5 five code 8",
        "TASK 102 t102 code 10 2 9",
        "TASK 101 t101 code 5 3 9",
        "TASK 104 t104 code 4 1 9",
        "TASK 103 t103 code 2 5 9",
        "ASSIGN 102 2",
        "ASSIGN 101 1",
        "ASSIGN 104 4",
        "ASSIGN 103 3",
        "REPORT RANK 3",
        "REPORT RANK 10",
        "REPORT RANK 1",
    ])
    add(cases, "10_func_undo_chain", "functional", "deep undo chain restoring pct, holder and entities", [
        "EMP 1 alice code 10",
        "TASK 10 t code 4 3 8",
        "TASK 11 u code 2 1 8",
        "ASSIGN 10 1",
        "PROG 10 50",
        "UNDO",
        "REPORT TASKS",
        "UNDO",
        "REPORT TASKS",
        "ASSIGN 11 1",
        "PROG 11 100",
        "UNDO",
        "UNDO",
        "REPORT EMP",
        "UNDO",
        "REPORT TASKS",
        "UNDO",
        "UNDO",
        "UNDO",
        "REPORT TASKS",
    ])
    add(cases, "11_edge_empty", "boundary", "whitespace-only stdin produces no output", "  \n\n\t\n   \n")
    add(cases, "12_edge_thresholds", "boundary", "exact equality sweeps for capacity, deadline and pct", [
        "EMP 1 alice code 5",
        "TASK 10 exact code 5 5 10",
        "ASSIGN 10 1",
        "REPORT EMP 1",
        "PROG 10 100",
        "ASSIGN 10 1",
        "MOVE 10",
        "REPORT TASKS",
        "TASK 11 big code 1000 1 100000",
        "ASSIGN 11 1",
        "TASK 12 zero code 1 1 0",
        "ASSIGN 12 1",
        "REPORT OVERDUE 0",
        "REPORT OVERDUE 1",
        "REPORT OVERDUE 12",
        "REPORT RANK 5",
        "REPORT STATS 10",
    ])
    add(cases, "13_edge_zero_neg_extremes", "boundary", "zero, negative and out-of-domain extremes", [
        "EMP 0 zero code 5",
        "EMP -1 neg code 5",
        "EMP 1000001 big code 5",
        "EMP 1 ok code 0",
        "EMP 1 ok code 5",
        "TASK 0 t code 1 1 1",
        "TASK 10 t code 1 1 1",
        "TASK 10 t code 1 1 1",
        "TASK 11 t code 0 1 1",
        "TASK 12 t code 1 6 1",
        "TASK 13 t code 1 1 -1",
        "TASK 14 t code 1 1 100001",
        "PROG 10 -5",
        "PROG 10 101",
        "ASSIGN 10 -1",
        "ASSIGN -10 1",
        "REPORT RANK 0",
        "REPORT RANK 1001",
        "REPORT OVERDUE -1",
        "REPORT STATS 100001",
        "REPORT EMP 0",
    ])
    add(cases, "14_edge_single_and_ties", "boundary", "single employee, identical tasks and repeated ties", [
        "EMP 7 solo code 9",
        "TASK 21 a code 1 3 5",
        "TASK 22 b code 1 3 5",
        "TASK 23 c code 1 3 5",
        "ASSIGN 21 7",
        "ASSIGN 22 7",
        "ASSIGN 23 7",
        "REPORT SEARCH code",
        "REPORT RANK 1",
        "REPORT TASKS",
        "REPORT EMP 7",
        "REPORT STATS 5",
    ])
    add(cases, "15_cf_early_exits", "control_flow", "QUIT short circuit and case-sensitive dispatch", [
        "",
        "bogus",
        "EMP 1 alice code 5",
        "report EMP",
        "REPORT EMP",
        "REPORT",
        "QUIT",
        "TASK 10 ignored code 1 1 1",
    ])
    add(cases, "16_cf_loop_continue_break", "control_flow", "guard clauses interleaved with valid recovery", [
        "EMP 1 alice code,qa 10",
        "EMP 2 bob qa 4",
        "TASK 10 a code 4 5 6",
        "TASK 11 b qa 3 4 7",
        "TASK 12 c code 2 3 8",
        "ASSIGN 10 1",
        "ASSIGN 11 2",
        "ASSIGN 12 2",
        "PROG 11 100",
        "ASSIGN 12 2",
        "PROG 12 40",
        "MOVE 10",
        "ASSIGN 10 2",
        "REPORT EMP 2",
        "REPORT RANK 5",
        "UNDO",
        "UNDO",
        "REPORT TASKS",
        "REPORT OVERDUE 7",
        "REPORT STATS 7",
    ])
    add(cases, "17_err_syntax_args", "error_handling", "malformed numbers, words and arity", [
        "EMP +5 plus code 5",
        "EMP 5 5bad code 5",
        "EMP 5 good bad$$skill 5",
        "EMP 5 good code, 5",
        "EMP 5 good code 5 5",
        "TASK 1e3 t code 1 1 1",
        "TASK 10 title-with-dash code 1 1 1",
        "TASK 11 t code 1.5 1 1",
        "TASK 12 t code 1 1 1 1",
        "ASSIGN 10",
        "MOVE",
        "PROG 10",
        "UNDO extra",
        "REPORT NOPE",
        "REPORT RANK",
        "REPORT SEARCH bad$$",
        "",
        "REPORT STATS",
    ])
    add(cases, "18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", [
        "ASSIGN 10 1",
        "MOVE 10",
        "PROG 10 50",
        "UNDO",
        "EMP 1 alice code 4",
        "EMP 2 bob code 4",
        "TASK 10 job code 4 5 3",
        "ASSIGN 10 9",
        "ASSIGN 10 1",
        "ASSIGN 10 1",
        "ASSIGN 10 2",
        "PROG 10 60",
        "MOVE 10",
        "ASSIGN 10 2",
        "PROG 10 100",
        "PROG 10 40",
        "UNDO",
        "REPORT EMP",
        "REPORT TASKS",
    ])
    add(cases, "19_stress_scale", "stress", "530 mixed commands at team scale", stress_scale())
    add(cases, "20_stress_adversarial_churn", "stress", "interleaved churn of assigns, progress, moves and undo", stress_churn())
    add(cases, "21_func_search_filter", "functional", "skill filtering ordered by priority and deadline", [
        "EMP 1 alice code,ops 30",
        "EMP 2 bob ops,doc 30",
        "TASK 40 low code 1 1 40",
        "TASK 30 high code 2 5 30",
        "TASK 20 mid code 3 3 20",
        "TASK 10 urgent ops 1 5 10",
        "TASK 50 doc doc 2 2 50",
        "ASSIGN 20 1",
        "PROG 20 100",
        "REPORT SEARCH code",
        "REPORT SEARCH ops",
        "REPORT RANK 2",
        "REPORT EMP 1",
        "REPORT STATS 25",
    ])
    add(cases, "22_cf_status_matrix", "control_flow", "status matrix: open, done, released, restored", [
        "EMP 3 coder code 50",
        "TASK 60 alpha code 5 4 20",
        "TASK 61 beta code 6 3 10",
        "ASSIGN 60 3",
        "ASSIGN 61 3",
        "PROG 60 50",
        "MOVE 60",
        "REPORT EMP 3",
        "ASSIGN 60 3",
        "PROG 60 100",
        "PROG 61 100",
        "UNDO",
        "REPORT TASKS",
        "UNDO",
        "UNDO",
        "REPORT EMP 3",
        "ASSIGN 61 3",
        "MOVE 61",
        "ASSIGN 61 3",
        "PROG 61 100",
        "REPORT STATS 10",
    ])
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in cases:
        name = entry["id"]
        (CASES / (name + ".in")).write_text(entry["text"], encoding="utf-8")
        manifest["cases"].append({
            "id": name,
            "tag": entry["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["desc"],
        })
    payload = json.dumps(manifest, indent=2)
    (BASE / "manifest.json").write_text(payload + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
