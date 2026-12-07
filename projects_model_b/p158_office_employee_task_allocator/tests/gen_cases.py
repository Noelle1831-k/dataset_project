"""Deterministic case generator for the office task allocator (seed 7777)."""

import json
import os
import random

TASK_ID = "p158_office_employee_task_allocator"
ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
RND = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description):
    """Register one case whose trailing newline is added on write."""
    CASES.append((case_id, tag, lines, description))


def employee(ident, name, skill, capacity):
    return "REGISTER emp=%s name=%s skill=%d capacity=%d" % (ident, name, skill, capacity)


def task(ident, title, skill, effort, priority):
    return "ADD task=%s title=%s skill=%d effort=%d priority=%d" % (
        ident, title, skill, effort, priority,
    )


def register_block(count, base_skill, base_capacity):
    """Uniform employees used by the filtering and metric cases."""
    lines = []
    for index in range(count):
        lines.append(employee("E%d" % (index + 1), "Name%d" % (index + 1),
                              base_skill + index * 10, base_capacity + index * 4))
    return lines


add("01_smoke_basic", "smoke", [
    employee("E1", "Ann", 80, 20),
    employee("E2", "Bob", 45, 12),
    task("T1", "Deck", 40, 5, 2),
    task("T2", "Audit", 30, 3, 4),
    "ASSIGN task=T1 emp=E1",
    "PROGRESS task=T1 delta=50",
    "FILTER",
    "REPORT",
    "EXIT",
], "Two employees, two tasks, one assignment, one progress update and a summary report.")

add("02_smoke_workflow", "smoke", [
    employee("E1", "Ann", 90, 24),
    employee("E2", "Bob", 70, 16),
    employee("E3", "Cid", 50, 10),
    task("T1", "Deck", 80, 6, 5),
    task("T2", "Budget", 60, 4, 3),
    task("T3", "Archive", 20, 2, 1),
    "ASSIGN task=T1 emp=E1",
    "PROGRESS task=T1 delta=40",
    "AUTO",
    "PROGRESS task=T1 delta=60",
    "FILTER status=COMPLETE sort=priority order=desc",
    "REPORT",
    "ROLLBACK n=2",
    "FILTER status=ALL sort=task",
    "QUIT",
], "End-to-end workflow mixing manual assignment, auto scheduling, completion and rollback.")

add("03_func_register_lookup", "functional", [
    employee("E1", "Ann", 70, 20),
    employee("E2", "Bob", 70, 20),
    "REGISTER emp=E1 name=Ann skill=70 capacity=20",
    "ASSIGN task=T9 emp=E1",
    task("T1", "Deck", 70, 4, 3),
    "ASSIGN task=T1 emp=E9",
    "ASSIGN task=T1 emp=E1",
    "ASSIGN task=T1 emp=E2",
    "REMOVE emp=E9",
    "FILTER",
], "Duplicate registration plus missing task and employee lookups.")

add("04_func_assign_policy", "functional", [
    employee("A", "Ann", 50, 10),
    employee("B", "Bob", 80, 6),
    task("T1", "Low", 50, 10, 1),
    task("T2", "High", 90, 2, 5),
    task("T3", "Mid", 60, 3, 3),
    "ASSIGN task=T1 emp=A",
    "ASSIGN task=T3 emp=A",
    "ASSIGN task=T3 emp=B",
    "ASSIGN task=T2 emp=B",
    "PROGRESS task=T3 delta=100",
    "ASSIGN task=T2 emp=B",
    task("T4", "Fill", 70, 5, 2),
    "ASSIGN task=T4 emp=B",
    "ASSIGN task=T4 emp=A",
    "REPORT",
], "Exact capacity and skill thresholds, blocked assignments and freed capacity.")

add("05_func_auto_scheduling", "functional", [
    employee("E1", "Amy", 40, 10),
    employee("E2", "Ben", 60, 10),
    employee("E3", "Cara", 60, 6),
    task("T1", "Alpha", 40, 4, 1),
    task("T2", "Beta", 40, 4, 3),
    task("T3", "Gamma", 60, 4, 3),
    task("T4", "Delta", 60, 6, 5),
    task("T5", "Eps", 90, 1, 5),
    task("T6", "Zeta", 20, 2, 2),
    "AUTO",
    "FILTER status=ACTIVE sort=emp",
    "FILTER status=OPEN",
    "REPORT",
    "AUTO",
], "Priority-first greedy scheduling, skill-surplus tie-breaks and unschedulable task.")

add("06_func_progress_complete", "functional", [
    employee("E1", "Ann", 100, 10),
    task("T1", "One", 50, 4, 2),
    task("T2", "Two", 50, 6, 2),
    "PROGRESS task=T1 delta=10",
    "ASSIGN task=T1 emp=E1",
    "PROGRESS task=T1 delta=99",
    "PROGRESS task=T1 delta=5",
    "PROGRESS task=T1 delta=1",
    "ASSIGN task=T2 emp=E1",
    "PROGRESS task=T2 delta=0",
    "REPORT",
], "Progress capping at 100, completion state, capacity release and delta bounds.")

add("07_func_remove_restore", "functional", [
    employee("E1", "Ann", 50, 10),
    employee("E2", "Bob", 50, 10),
    task("T1", "Open", 40, 2, 1),
    task("T2", "Work", 40, 3, 2),
    task("T3", "Done", 40, 1, 3),
    "ASSIGN task=T2 emp=E1",
    "ASSIGN task=T3 emp=E2",
    "PROGRESS task=T3 delta=100",
    "REMOVE task=T2",
    "REMOVE emp=E1",
    "REMOVE task=T3",
    "REMOVE task=T1",
    "ROLLBACK n=2",
    "FILTER",
    "REMOVE emp=E2",
    "ROLLBACK n=1000",
    "REPORT",
], "Removal guards for busy entities, deletion of open and completed tasks, full undo.")

sort_block = register_block(5, 40, 8)
sort_block += [
    task("A1", "Aaa", 30, 2, 2),
    task("A2", "Bbb", 50, 5, 4),
    task("A3", "Ccc", 60, 3, 1),
    task("A4", "Ddd", 70, 6, 5),
    task("A5", "Eee", 40, 1, 3),
    "ASSIGN task=A2 emp=E1",
    "ASSIGN task=A3 emp=E2",
    "ASSIGN task=A4 emp=E3",
    "ASSIGN task=A1 emp=E4",
    "PROGRESS task=A4 delta=100",
    "FILTER status=ALL sort=skill order=desc limit=3",
    "FILTER sort=effort order=asc limit=2",
    "FILTER sort=priority order=desc",
    "FILTER sort=progress order=desc",
    "FILTER sort=emp order=asc",
    "FILTER sort=name limit=4",
    "FILTER status=COMPLETE",
    "FILTER limit=0",
]
add("08_func_filter_sort", "functional", sort_block,
    "Every FILTER sort key, ascending and descending order, limits and statuses.")

add("09_func_rollback_chain", "functional", [
    employee("E1", "Ann", 60, 20),
    employee("E2", "Bob", 60, 20),
    employee("E3", "Cid", 60, 20),
    task("T1", "One", 40, 5, 1),
    task("T2", "Two", 40, 5, 2),
    task("T3", "Three", 40, 5, 3),
    "ASSIGN task=T1 emp=E1",
    "ASSIGN task=T2 emp=E2",
    "PROGRESS task=T1 delta=100",
    "REMOVE task=T3",
    "REPORT",
    "ROLLBACK n=1",
    "REPORT",
    "ROLLBACK n=2",
    "FILTER",
    "ROLLBACK n=100",
    "REPORT",
    "ROLLBACK n=5",
], "Layered rollback of removal, completion and assignment records down to empty state.")

add("10_func_report_metrics", "functional", [
    "REPORT",
    employee("A", "Ann", 60, 20),
    employee("B", "Bob", 90, 10),
    employee("C", "Cid", 50, 30),
    employee("D", "Dee", 70, 8),
    task("T1", "One", 40, 5, 1),
    task("T2", "Two", 40, 3, 2),
    task("T3", "Three", 40, 8, 3),
    task("T4", "Four", 40, 2, 4),
    task("T5", "Five", 40, 4, 5),
    "ASSIGN task=T1 emp=A",
    "ASSIGN task=T2 emp=B",
    "ASSIGN task=T3 emp=C",
    "ASSIGN task=T4 emp=D",
    "PROGRESS task=T4 delta=100",
    "REPORT",
], "Empty report plus means, even median, nearest-rank p90 and outlier detection.")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "REPORT",
    "FILTER",
    "FILTER status=ALL limit=0",
    "FILTER status=OPEN",
    "EXIT",
    "REPORT",
], "Blank lines and queries against a completely empty workspace.")

add("12_edge_thresholds", "boundary", [
    employee("Z", "Zero", 0, 0),
    task("E1", "Max", 100, 40, 5),
    "ASSIGN task=E1 emp=Z",
    employee("M", "Max", 100, 80),
    "ASSIGN task=E1 emp=M",
    task("E2", "Fill", 0, 40, 1),
    "ASSIGN task=E2 emp=M",
    task("E3", "Over", 0, 1, 1),
    "ASSIGN task=E3 emp=M",
    "PROGRESS task=E2 delta=100",
    "ASSIGN task=E3 emp=M",
    "FILTER status=ACTIVE limit=200",
    "FILTER limit=200",
    "ROLLBACK n=0",
    "REMOVE task=E3",
    "PROGRESS task=E1 delta=61",
    "PROGRESS task=E1 delta=39",
    "REGISTER emp=X name=Xen skill=101 capacity=80",
    "REGISTER emp=Y name=Yan skill=0 capacity=81",
    task("E4", "Bad", 0, 0, 1),
    task("E5", "BadP", 0, 1, 6),
    "FILTER limit=201",
    "ROLLBACK n=1001",
    "REPORT",
], "Exact lower and upper bounds accepted, adjacent overflows rejected as RANGE.")

add("13_edge_zero_neg_extremes", "boundary", [
    employee("Z", "Zero", 0, 0),
    task("T0", "Zero", 0, 1, 1),
    "ASSIGN task=T0 emp=Z",
    "PROGRESS task=T0 delta=-5",
    "ADD task=T1 title=Neg skill=-1 effort=1 priority=1",
    "ADD task=T2 title=Plus skill=+5 effort=1 priority=1",
    "ADD task=T3 title=Big skill=0 effort=40 priority=5",
    "FILTER",
    "REGISTER emp=N name=Neg skill=-10 capacity=0",
    "REMOVE task=T0",
    "REMOVE task=T0",
    "REPORT",
], "Zero capacity, negative and signed arguments, double removal and empty-state zeroes.")

add("14_edge_single_and_ties", "boundary", [
    employee("A", "Aaa", 50, 10),
    employee("B", "Bbb", 50, 10),
    "ASSIGN task=Q1 emp=B",
    task("Q1", "One", 50, 4, 2),
    task("Q2", "Two", 50, 4, 2),
    task("Q3", "Three", 20, 2, 2),
    task("Q4", "Four", 20, 2, 2),
    "AUTO",
    "FILTER status=OPEN sort=priority",
    "FILTER sort=effort",
    "FILTER sort=name order=desc limit=2",
    "REPORT",
], "Single-entity ties resolved by identifier and identical task keys sorted stably.")

add("15_cf_early_exits", "control_flow", [
    "",
    "   ",
    "EXIT",
    employee("E1", "Ann", 70, 20),
    task("T1", "Deck", 40, 5, 2),
    "ASSIGN task=T1 emp=E1",
], "Early EXIT terminates the stream immediately; later commands never run.")

add("16_cf_loop_continue_break", "control_flow", [
    employee("E1", "Ann", 100, 12),
    task("T1", "A", 50, 4, 1),
    task("T2", "B", 50, 4, 1),
    task("T3", "C", 50, 4, 1),
    task("T4", "D", 50, 4, 1),
    "ASSIGN task=T1 emp=E1",
    "ASSIGN task=T2 emp=E1",
    "ASSIGN task=T3 emp=E1",
    "ASSIGN task=T4 emp=E1",
    "PROGRESS task=T3 delta=99",
    "PROGRESS task=T3 delta=1",
    "PROGRESS task=T3 delta=1",
    "PROGRESS task=T3 delta=1",
    "PROGRESS task=T2 delta=50",
    "FILTER status=ACTIVE sort=effort order=desc",
    "AUTO",
    "REPORT",
    "QUIT",
    "REPORT",
], "Repeated capacity rejections, capped completion, continue-on-error and QUIT stop.")

add("17_err_syntax_args", "error_handling", [
    employee("E1", "Ann", 80, 20),
    "BOGUS",
    "register emp=E2 name=Bob skill=50 capacity=10",
    "REGISTER emp=E3 name=Eve skill=50 capacity=10 extra=1",
    "REGISTER emp=E3 name=Eve skill=50",
    "REGISTER emp= name=Eve skill=50 capacity=10",
    "REGISTER emp=E3 name=Eve skill=abc capacity=10",
    "REGISTER emp=E3 name=Eve skill=50 capacity=10=20",
    "REGISTER =E4 name=Ned skill=50 capacity=10",
    "ADD task=T1 title=Deck skill=50 effort=2 priority=1 junk=1",
    "ASSIGN task=T1",
    "PROGRESS task=T1",
    "REGISTER emp=E4 name=Ned skill=50 capacity=10",
    "FILTER sort=bogus",
    "FILTER status=OPEN extra=1",
    "ROLLBACK",
    "REMOVE",
    "REMOVE emp=E4 task=T1",
    "FILTER",
], "Malformed tokens, duplicate keys, missing arguments and unknown verbs, then recovery.")

add("18_err_domain_recovery", "error_handling", [
    employee("E1", "Ann", 30, 5),
    "REGISTER emp=E1 name=Dup skill=30 capacity=5",
    task("T1", "Big", 80, 9, 5),
    "ASSIGN task=T1 emp=E1",
    task("T2", "Fit", 20, 5, 1),
    "ASSIGN task=T2 emp=E1",
    "PROGRESS task=T2 delta=50",
    "ASSIGN task=T2 emp=E1",
    "REMOVE emp=E1",
    employee("E2", "Bob", 90, 10),
    "ASSIGN task=T1 emp=E2",
    "PROGRESS task=T1 delta=100",
    "REPORT",
    "ROLLBACK n=3",
    "REPORT",
], "Skill and capacity rejections leave state untouched; later successes roll back cleanly.")

scale_lines = []
for index in range(1, 25):
    scale_lines.append(employee("E%02d" % index, "Emp%02d" % index,
                                30 + (index * 7) % 70, 12 + (index * 5) % 40))
for index in range(1, 101):
    scale_lines.append(task("T%03d" % index, "Task%03d" % index,
                            (index * 11) % 101, 1 + (index * 3) % 8, 1 + (index * 5) % 5))
for _ in range(300):
    scale_lines.append("ASSIGN task=T%03d emp=E%02d" % (RND.randrange(1, 101), RND.randrange(1, 25)))
for _ in range(120):
    scale_lines.append("PROGRESS task=T%03d delta=%d" % (RND.randrange(1, 101), 5 + RND.randrange(96)))
for _ in range(40):
    status = RND.choice(["OPEN", "ACTIVE", "COMPLETE", "ALL"])
    sort = RND.choice(["task", "skill", "effort", "priority", "progress", "emp", "name"])
    order = RND.choice(["asc", "desc"])
    scale_lines.append("FILTER status=%s sort=%s order=%s limit=%d"
                       % (status, sort, order, RND.randrange(0, 201)))
for _ in range(20):
    scale_lines.append("REPORT")
for _ in range(10):
    scale_lines.append("ROLLBACK n=%d" % (1 + RND.randrange(3)))
scale_lines.append("EXIT")
add("19_stress_scale", "stress", scale_lines,
    "615 deterministic commands: 24 employees, 100 tasks, 300 assignments, filters and reports.")

churn_lines = []
for cycle in range(40):
    churn_lines.append(employee("C%02d" % cycle, "Temp%02d" % cycle,
                                40 + (cycle * 9) % 61, 8 + (cycle * 4) % 30))
    churn_lines.append(task("U%02d" % cycle, "Unit%02d" % cycle,
                            (cycle * 13) % 80, 1 + (cycle * 3) % 12, 1 + (cycle * 7) % 5))
    churn_lines.append("ASSIGN task=U%02d emp=C%02d" % (cycle, cycle))
    churn_lines.append("PROGRESS task=U%02d delta=%d" % (cycle, 20 + (cycle * 11) % 90))
    churn_lines.append("FILTER status=ALL sort=priority order=desc limit=%d" % (5 + cycle % 6))
    churn_lines.append("REMOVE task=U%02d" % cycle)
    churn_lines.append("REMOVE emp=C%02d" % cycle)
    churn_lines.append("ROLLBACK n=%d" % (cycle % 4 + 1))
    churn_lines.append("REPORT")
churn_lines += ["FILTER sort=emp order=desc limit=200", "ROLLBACK n=40", "EXIT"]
add("20_stress_adversarial_churn", "stress", churn_lines,
    "40 interleaved create/assign/progress/remove/rollback cycles with guarded removals.")

add("21_func_reuse_identity", "functional", [
    employee("E1", "Ann", 60, 10),
    task("T1", "First", 40, 4, 2),
    "ASSIGN task=T1 emp=E1",
    "PROGRESS task=T1 delta=100",
    "REMOVE task=T1",
    task("T1", "Second", 50, 3, 3),
    employee("E1", "Ann", 60, 10),
    "ASSIGN task=T1 emp=E1",
    "REMOVE emp=E1",
    "ROLLBACK n=3",
    "FILTER",
    "REPORT",
], "Identifier reuse after deletion, duplicate guard and rollback that restores the old task.")

add("22_func_percentiles", "functional", [
    employee("E1", "Ann", 40, 12),
    employee("E2", "Bob", 50, 12),
    employee("E3", "Cid", 60, 12),
    employee("E4", "Dee", 70, 20),
    task("P1", "One", 10, 1, 1),
    task("P2", "Two", 10, 2, 2),
    task("P3", "Three", 10, 3, 3),
    task("P4", "Four", 10, 4, 4),
    task("P5", "Five", 10, 5, 5),
    task("P6", "Six", 10, 6, 1),
    "ASSIGN task=P1 emp=E1",
    "ASSIGN task=P2 emp=E2",
    "ASSIGN task=P3 emp=E3",
    "ASSIGN task=P4 emp=E4",
    "REPORT",
    task("P7", "Seven", 10, 8, 2),
    "ASSIGN task=P7 emp=E4",
    "PROGRESS task=P1 delta=100",
    "REPORT",
], "Even-count load median, six-value effort percentile and outlier threshold shift.")


def main():
    """Write every .in file plus the manifest with fixed review metadata."""
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, lines, description in CASES:
        rel_in = "cases/%s.in" % case_id
        with open(os.path.join(ROOT, rel_in), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": rel_in,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
