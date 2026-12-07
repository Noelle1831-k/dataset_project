"""Generate the deterministic 22-case TimePlan semantic-preservation suite."""

import json
import random
from pathlib import Path


ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def lines_of(text):
    return [line for line in text.strip("\n").splitlines() if line.strip()]


def case_01():
    return "\n".join([
        "ADD 1 100 30 5", "ADD 2 200 15 8", "ADD 3 50 10 3",
        "LIST all", "STATS", "SCHEDULE 100", "QUIT",
    ]) + "\n"


def case_02():
    return "\n".join([
        "ADD 7 90 25 6", "ADD 8 120 20 9", "UPDATE 7 60 30 7",
        "COMPLETE 8", "LIST all", "UNDO 1", "LIST done", "STATS 80",
        "SCHEDULE 80", "QUIT",
    ]) + "\n"


def case_03():
    return "\n".join([
        "ADD 10 300 40 4", "ADD 20 200 20 7", "UPDATE 10 250 35 5",
        "COMPLETE 20", "DELETE 10", "LIST all", "STATS 240",
        "UNDO 1", "LIST open", "END-NOT-A-COMMAND",
    ]) + "\n"


def case_04():
    return "\n".join([
        "ADD 3 40 10 2", "ADD 4 40 10 9", "ADD 5 100 50 5",
        "UPDATE 3 55 25 8", "COMPLETE 4", "COMPLETE 5",
        "LIST done", "STATS 100", "UNDO 1", "STATS 100",
    ]) + "\n"


def case_05():
    return "\n".join([
        "ADD 1 50 10 1", "ADD 2 70 20 2", "ADD 3 90 30 3",
        "DELETE 2", "DELETE 1", "LIST all", "UNDO 2", "LIST all",
        "UNDO 1", "LIST all", "UNDO 5", "LIST all",
    ]) + "\n"


def case_06():
    return "\n".join([
        "ADD 11 10 5 4", "ADD 12 30 5 4", "ADD 13 50 5 4",
        "ADD 14 80 5 4", "ADD 15 100 5 4", "COMPLETE 13",
        "LIST all 30 80", "LIST open 0 60", "list DONE",
        "LIST done 0 1000000000", "LIST all 50 50",
    ]) + "\n"


def case_07():
    return "\n".join([
        "ADD 1 100 20 5", "ADD 2 80 15 9", "ADD 3 60 10 9",
        "ADD 4 200 30 7", "ADD 5 90 15 9", "ADD 6 30 10 9",
        "SCHEDULE 80", "SCHEDULE 200", "COMPLETE 3",
        "SCHEDULE 80", "STATS 70",
    ]) + "\n"


def case_08():
    return "\n".join([
        "ADD 1 10 20 10", "ADD 2 40 15 9", "ADD 3 100 5 8",
        "ADD 4 8 25 7", "SCHEDULE 50", "SCHEDULE 40",
        "SCHEDULE 100", "SCHEDULE 0", "LIST open 0 100",
    ]) + "\n"


def case_09():
    return "\n".join([
        "ADD 21 100 10 2", "ADD 22 200 20 4", "ADD 23 300 30 6",
        "ADD 24 400 40 8", "COMPLETE 21", "COMPLETE 22",
        "STATS", "STATS 250", "UPDATE 23 250 35 9",
        "STATS 250", "AVG-NOT-A-COMMAND",
    ]) + "\n"


def case_10():
    return "\n".join([
        "ADD 1 50 10 3", "ADD 2 60 20 7", "COMPLETE 1",
        "UNDO 1", "UPDATE 1 45 12 8", "DELETE 2",
        "UNDO 1", "LIST all 0 60", "SCHEDULE 60",
        "STATS 50", "UNDO 3", "LIST all",
    ]) + "\n"


def case_11():
    return "\n   \n\t\n\n"


def case_12():
    return "\n".join([
        "ADD 1 0 1 1", "ADD 2 1000000000 1440 10",
        "ADD 3 1 1 10", "LIST all 0 0", "LIST all 1000000000 1000000000",
        "UPDATE 1 0 1 10", "LIST open 0 1", "STATS 1", "SCHEDULE 1440",
        "SCHEDULE 1441",
    ]) + "\n"


def case_13():
    return "\n".join([
        "ADD 0 0 1 1", "ADD -1 5 1 1", "ADD 1 -1 1 1",
        "ADD 2 5 0 1", "ADD 3 5 1441 1", "ADD 4 5 1 0",
        "ADD 5 5 1 11", "ADD 6 1000000001 1 1",
        "UPDATE 1 5 1 1", "DELETE 999", "COMPLETE 999",
        "UNDO", "SCHEDULE -1", "STATS -1", "LIST all 0 -1",
        "LIST all", "STATS 0",
    ]) + "\n"


def case_14():
    return "\n".join([
        "ADD 5 100 20 5", "ADD 3 100 20 5", "ADD 4 100 20 5",
        "ADD 1 100 20 5", "ADD 2 100 20 5", "SCHEDULE 100",
        "LIST all", "COMPLETE 3", "SCHEDULE 80", "STATS 100",
    ]) + "\n"


def case_15():
    return "\n".join([
        "BOGUS", "ADD 1 20 5 5", "ADD 1 30 5 5", "UPDATE 9 10 10 10",
        "DELETE 9", "COMPLETE 9", "ADD 2 50 10 7",
        "LIST open 0 20", "UNDO 2", "STATS", "QUIT",
        "ADD 9 1 1 1",
    ]) + "\n"


def case_16():
    return "\n".join([
        "ADD 1 100 10 5", "ADD 2 90 10 5", "ADD 3 80 10 9",
        "ADD 4 70 10 9", "ADD 5 60 10 9", "ADD 6 50 10 9",
        "ADD 7 40 10 9", "ADD 8 30 10 9",
        "SCHEDULE 100", "LIST open 0 50", "LIST done",
        "LIST all 90 100", "STATS 55", "UNDO 0",
        "LIST all 80 80", "SCHEDULE 30", "LIST open 30 100",
    ]) + "\n"


def case_17():
    return "\n".join([
        "add 1 100 20 3", "Add 2 80 15 9", "COMPLETE 2",
        "UnDo 1", "list Open 0 100", "SCHEDULE 0",
        "STATS 0", "DELETE 2", "undo 2", "list ALL",
    ]) + "\n"


def case_18():
    return "\n".join([
        "FROBNICATE", "ADD", "ADD 1 2 3", "ADD 1 2 3 4 5",
        "ADD x 10 5 5", "ADD 1 2x 5 5", "LIST", "LIST bad",
        "LIST all 9 2", "LIST all 0 1 2", "SCHEDULE", "SCHEDULE -5",
        "SCHEDULE 2 3", "STATS -1", "STATS 0 0", "UNDO 0",
        "UNDO 101", "ADD 1 10 5 5", "LIST all",
    ]) + "\n"


def case_19():
    return "\n".join([
        "ADD 1 50 10 5", "ADD 1 60 10 5", "COMPLETE 1",
        "COMPLETE 1", "DELETE 8", "UPDATE 8 1 1 1",
        "UNDO 10", "STATS 50", "ADD 2 80 20 7",
        "DELETE 1", "UNDO 1", "LIST all", "COMPLETE 2",
        "UNDO 2", "LIST all", "SCHEDULE 100",
    ]) + "\n"


def case_22():
    return "\n".join([
        "ADD 9 50 10 6", "ADD 7 50 10 6", "ADD 11 40 10 6",
        "ADD 10 40 5 6", "ADD 8 40 5 6", "ADD 12 40 5 6",
        "SCHEDULE 35", "LIST all", "UPDATE 9 40 5 6",
        "SCHEDULE 25", "STATS 45",
    ]) + "\n"


def stress_scale():
    rows = []
    for task_id in range(1, 41):
        deadline = 50 + (task_id * 17) % 400
        duration = 5 + (task_id * 7) % 60
        priority = 1 + (task_id * 3) % 10
        rows.append("ADD %d %d %d %d" % (task_id, deadline, duration, priority))
    new_id = 100
    for step in range(610):
        kind = step % 14
        pick = 1 + (step * 37) % 40
        if kind == 0:
            rows.append("UPDATE %d %d %d %d" % (
                pick, 60 + step % 500, 5 + step % 90, 1 + step % 10))
        elif kind == 1:
            rows.append("COMPLETE %d" % pick)
        elif kind == 2:
            rows.append("LIST open 0 %d" % (100 + step % 600))
        elif kind == 3:
            rows.append("LIST done")
        elif kind == 4:
            rows.append("STATS %d" % (step % 700))
        elif kind == 5:
            rows.append("SCHEDULE %d" % (50 + step % 300))
        elif kind == 6:
            rows.append("UNDO 1")
        elif kind == 7:
            rows.append("LIST all 0 1000000000")
        elif kind == 8:
            rows.append("UPDATE %d %d %d %d" % (
                1 + step % 40, 100 + step % 300, 1 + step % 70, 1 + step % 10))
        elif kind == 9:
            rows.append("COMPLETE %d" % (1 + step % 40))
        elif kind == 10:
            rows.append("SCHEDULE %d" % (step % 201))
        elif kind == 11:
            rows.append("LIST all %d %d" % (step % 500, step % 500 + 25))
        elif kind == 12:
            new_id += 1
            rows.append("ADD %d %d %d %d" % (
                new_id, 200 + step % 200, 5 + step % 40, 1 + step % 10))
        else:
            rows.append("UNDO %d" % (1 + step % 3))
    return "\n".join(rows) + "\nQUIT\n"


def stress_churn():
    rows = []
    for task_id in range(1, 13):
        rows.append("ADD %d %d %d %d" % (
            task_id, 20 + task_id * 9, 2 + task_id % 8, 1 + task_id % 10))
    next_id = 12
    for step in range(688):
        kind = step % 10
        pick = 1 + (step * 41) % 80
        if kind == 0:
            next_id += 1
            rows.append("ADD %d %d %d %d" % (
                next_id, 25 + step % 300, 2 + step % 20, 1 + step % 10))
        elif kind == 1:
            rows.append("UPDATE %d %d %d %d" % (
                pick, 30 + step % 250, 2 + step % 25, 1 + step % 10))
        elif kind == 2:
            rows.append("DELETE %d" % pick)
        elif kind == 3:
            rows.append("COMPLETE %d" % pick)
        elif kind == 4:
            rows.append("UNDO")
        elif kind == 5:
            rows.append("UNDO %d" % (1 + step % 4))
        elif kind == 6:
            mode = ("all", "open", "done")[step % 3]
            rows.append("LIST %s %d %d" % (mode, step % 180, step % 180 + 80))
        elif kind == 7:
            rows.append("SCHEDULE %d" % (step % 260))
        elif kind == 8:
            rows.append("STATS %d" % (step % 220))
        else:
            rows.append("LIST all 0 1000000000")
    return "\n".join(rows) + "\nQUIT\n"


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    definitions = [
        ("01_smoke_basic", "smoke", case_01),
        ("02_smoke_workflow", "smoke", case_02),
        ("03_func_crud_lifecycle", "functional", case_03),
        ("04_func_update_complete", "functional", case_04),
        ("05_func_delete_undo_chain", "functional", case_05),
        ("06_func_list_filters", "functional", case_06),
        ("07_func_schedule_priority", "functional", case_07),
        ("08_func_schedule_skip", "functional", case_08),
        ("09_func_stats_progress", "functional", case_09),
        ("10_func_cross_command", "functional", case_10),
        ("11_edge_empty", "boundary", case_11),
        ("12_edge_thresholds", "boundary", case_12),
        ("13_edge_zero_neg_extremes", "boundary", case_13),
        ("14_edge_single_and_ties", "boundary", case_14),
        ("15_cf_early_exits", "control_flow", case_15),
        ("16_cf_loop_continue_break", "control_flow", case_16),
        ("17_cf_mixed_guards", "control_flow", case_17),
        ("18_err_syntax_args", "error_handling", case_18),
        ("19_err_domain_recovery", "error_handling", case_19),
        ("20_stress_scale", "stress", stress_scale),
        ("21_stress_adversarial_churn", "stress", stress_churn),
        ("22_func_tie_break_order", "functional", case_22),
    ]
    manifest_cases = []
    for case_id, tag, builder in definitions:
        text = builder()
        if not text.endswith("\n"):
            text += "\n"
        in_name = case_id + ".in"
        (CASES / in_name).write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": "%s scenario for TimePlan protocol behavior" % tag,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p137_timeplan",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
