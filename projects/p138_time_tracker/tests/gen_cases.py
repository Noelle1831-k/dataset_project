"""Deterministic generator for the 22 Time Tracker semantic-preservation cases."""

import json
import os
import random

TASK_ID = "p138_time_tracker"
BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(BASE, "tests", "cases")
MANIFEST_PATH = os.path.join(BASE, "tests", "manifest.json")

CASES = []


def add(cid, tag, description, lines):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def task_lifecycle_case():
    return [
        "TASK 5 five 30",
        "TASK 3 three 15",
        "QUERY ALL",
        "DEL 5",
        "QUERY ALL",
        "DEL 3",
        "DEL 3",
        "QUERY ALL",
        "STATS",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "TASK 3 again 0",
        "START 3 4",
        "STOP 3 9",
        "QUERY NAME again",
    ]


def lifecycle_case():
    lines = [
        "TASK 1 alpha 60",
        "TASK 2 beta 120",
        "START 1 0",
        "STOP 1 25",
        "QUERY ALL",
        "RANK 2",
        "STATS",
        "UNDO",
        "STATS",
    ]
    return lines


def accumulation_case():
    lines = ["TASK 1 alpha 120", "TASK 2 beta 60"]
    for cycle in range(4):
        base = cycle * 100
        lines.append("START 1 %d" % (base + 10))
        lines.append("STOP 1 %d" % (base + 40))
        lines.append("QUERY ALL")
        lines.append("START 2 %d" % (base + 5))
        lines.append("STOP 2 %d" % (base + 9))
    lines.append("STATS")
    lines.append("RANK 3")
    return lines


def alarm_case():
    lines = [
        "TASK 1 alarms 40",
        "START 1 0",
        "STOP 1 30",
        "ALARM 1 30",
        "ALARM 1 10",
        "ALARM 1 10",
        "ALARM 1 20",
        "ALARM 1 5",
        "QUERY ALL",
        "STATS",
        "START 1 40",
        "STOP 1 60",
        "STATS",
        "ALARM 1 60",
        "ALARM 1 1",
        "ALARM 1 2",
        "ALARM 1 3",
        "ALARM 1 4",
        "ALARM 1 5",
        "STATS",
    ]
    return lines


def query_case():
    return [
        "TASK 3 gamma 30",
        "TASK 1 gamma_x 0",
        "TASK 2 delta 90",
        "TASK 5 egamma 15",
        "TASK 4 zeta 60",
        "START 3 0",
        "STOP 3 15",
        "START 4 0",
        "STOP 4 60",
        "QUERY ALL",
        "QUERY RUNNING",
        "QUERY NAME gamma",
        "QUERY NAME x",
        "QUERY NAME nomatch",
        "QUERY OVER 0",
        "QUERY OVER 5000",
        "QUERY OVER 10000",
        "RANK 6",
        "RANK 2",
    ]


def rank_case():
    return [
        "TASK 9 nine 30",
        "TASK 4 four 30",
        "TASK 7 seven 30",
        "TASK 1 one 30",
        "START 9 0",
        "STOP 9 10",
        "START 4 0",
        "STOP 4 10",
        "START 7 0",
        "STOP 7 5",
        "START 1 0",
        "STOP 1 10",
        "RANK 4",
        "RANK 0",
        "RANK 10",
        "QUERY ALL",
    ]


def stats_case():
    return [
        "TASK 1 a 10",
        "TASK 2 b 20",
        "TASK 3 c 0",
        "START 1 0",
        "STOP 1 1",
        "START 2 0",
        "STOP 2 5",
        "START 3 0",
        "STOP 3 9",
        "STATS",
        "START 1 10",
        "STATS",
        "STOP 1 30",
        "STATS",
        "TASK 4 d 100",
        "STATS",
    ]


def undo_case():
    return [
        "TASK 1 keep 50",
        "START 1 0",
        "TASK 2 scratch 20",
        "ALARM 1 25",
        "STOP 1 20",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "STATS",
        "UNDO",
        "QUERY ALL",
    ]


def budget_case():
    return [
        "TASK 1 zero 0",
        "START 1 5",
        "STOP 1 5",
        "QUERY ALL",
        "START 1 6",
        "STOP 1 7",
        "QUERY ALL",
        "TASK 2 capped 3",
        "START 2 0",
        "STOP 2 4",
        "TASK 3 exact 10",
        "START 3 0",
        "STOP 3 10",
        "TASK 4 under 10",
        "START 4 0",
        "STOP 4 9",
        "QUERY OVER 9999",
        "STATS",
        "UNDO",
        "STATS",
    ]


def thresholds_case():
    return [
        "TASK 1 exact 100",
        "START 1 0",
        "STOP 1 100",
        "QUERY OVER 9999",
        "QUERY OVER 10000",
        "QUERY OVER 10001",
        "TASK 2 tiny 3",
        "START 2 0",
        "STOP 2 1",
        "QUERY OVER 3333",
        "QUERY OVER 3334",
        "TASK 3 zero 100",
        "START 3 7",
        "STOP 3 7",
        "ALARM 3 0",
        "ALARM 1 100",
        "ALARM 1 101",
        "STATS",
        "RANK 1",
    ]


def extremes_case():
    return [
        "TASK 0 zero 10",
        "TASK -1 neg 10",
        "TASK 1 a -5",
        "TASK 1 b 10",
        "TASK 1000000 big 1000000",
        "START 1000000 0",
        "STOP 1000000 1000000",
        "START 1 -1",
        "TASK 2 abcdefghijklmnopq 5",
        "TASK 3 bad!name 5",
        "QUERY ALL",
        "QUERY OVER -1",
        "QUERY OVER 10001",
        "RANK -1",
        "ALARM 1000000 0",
        "ALARM 1000000 1000000",
        "STATS",
        "DEL 1000000",
        "STATS",
    ]


def ties_case():
    return [
        "TASK 1 solo 7",
        "START 1 0",
        "STOP 1 6",
        "STATS",
        "TASK 2 pair_a 7",
        "START 2 0",
        "STOP 2 3",
        "STATS",
        "TASK 3 pair_b 7",
        "START 3 0",
        "STOP 3 2",
        "STATS",
        "RANK 2",
        "STATS",
    ]


def early_exit_case():
    return [
        "",
        "   ",
        "TASK 7 quitme 30",
        "QUIT",
        "TASK 8 after 10",
        "STATS",
    ]


def loop_case():
    lines = []
    for step in range(18):
        tid = 1 + step % 3
        if step % 2 == 0:
            lines.append("START %d %d" % (tid, step * 10))
            if step % 4 == 0:
                lines.append("START %d %d" % (tid, step * 10 + 1))
            else:
                lines.append("STOP %d %d" % (tid, step * 10 + 7))
        else:
            lines.append("STOP %d %d" % (tid, step * 10))
            if step % 3 == 0:
                lines.append("START %d %d" % (tid, step * 10 + 20))
    lines.append("QUERY ALL")
    lines.append("STATS")
    return lines


def syntax_case():
    return [
        "TASK",
        "TASK 1",
        "TASK 1 onlyname",
        "TASK one name 5",
        "TASK 1 name five",
        "task 1 lower 5",
        "TASK 1 ok_name 5 extra",
        "ALARM 1",
        "ALARM 1 x",
        "START 1",
        "STOP",
        "QUERY",
        "QUERY ALL extra",
        "QUERY NAME",
        "QUERY BOGUS x",
        "RANK",
        "RANK 1 2",
        "STATS x",
        "UNDO x",
        "TASK 1 ok_name 5",
        "STATS",
    ]


def recovery_case():
    return [
        "TASK 1 one 20",
        "TASK 1 two 30",
        "START 2 0",
        "STOP 1 0",
        "STOP 1 5",
        "TASK 2 two 40",
        "ALARM 2 9",
        "START 1 0",
        "START 1 1",
        "STOP 1 3",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "DEL 2",
        "DEL 2",
        "QUERY ALL",
        "RANK 5",
        "RANK x",
        "STATS",
        "UNDO",
        "STATS",
    ]


def depth_case():
    lines = []
    for tid in range(1, 81):
        lines.append("TASK %d t%d 20" % (tid, tid))
    for _ in range(80):
        lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUERY ALL")
    return lines


def cross_state_case():
    return [
        "TASK 1 runner 30",
        "START 1 5",
        "STATS",
        "ALARM 1 4",
        "QUERY RUNNING",
        "UNDO",
        "QUERY RUNNING",
        "UNDO",
        "STATS",
        "START 1 5",
        "STOP 1 11",
        "STATS",
        "UNDO",
        "STATS",
        "RANK 1",
    ]


def stress_scale():
    rng = random.Random(2026)
    lines = []
    running = {}
    for tid in range(1, 26):
        budget = rng.choice([0, 5, 15, 30, 60, 120])
        running[tid] = False
        lines.append("TASK %d t%d %d" % (tid, tid, budget))
    clock = 0
    steps = 0
    while steps < 560:
        tid = rng.randint(1, 28)
        clock += rng.randint(1, 9)
        kind = rng.random()
        if kind < 0.22 and not running.get(tid, False):
            lines.append("START %d %d" % (tid, clock))
            if tid in running:
                running[tid] = True
        elif kind < 0.42 and running.get(tid, False):
            lines.append("STOP %d %d" % (tid, clock + rng.randint(0, 6)))
            running[tid] = False
        elif kind < 0.55:
            lines.append("ALARM %d %d" % (tid, rng.choice([5, 10, 20, 40, 80, 160])))
        elif kind < 0.68:
            lines.append("QUERY %s" % rng.choice(["ALL", "RUNNING", "NAME t1", "OVER 3000"]))
        elif kind < 0.78:
            lines.append("RANK %d" % rng.randint(0, 8))
        elif kind < 0.86:
            lines.append("STATS")
        elif kind < 0.93:
            lines.append("UNDO")
        else:
            lines.append("STOP %d %d" % (tid, clock))
        steps += 1
    lines.append("STATS")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = []
    for tid in range(1, 9):
        lines.append("TASK %d c%d %d" % (tid, tid, rng.choice([10, 25, 50, 100])))
    clock = 0
    for _ in range(300):
        op = rng.randint(0, 9)
        tid = rng.randint(1, 10)
        clock += 1
        if op == 0:
            lines.append("TASK %d c%d %d" % (tid, tid, rng.randint(0, 60)))
        elif op == 1:
            lines.append("DEL %d" % tid)
        elif op == 2:
            lines.append("START %d %d" % (tid, clock))
        elif op == 3:
            lines.append("STOP %d %d" % (tid, clock))
        elif op == 4:
            lines.append("ALARM %d %d" % (tid, rng.choice([3, 6, 12, 24, 48])))
        elif op == 5:
            lines.append("UNDO")
        elif op == 6:
            lines.append("QUERY ALL")
        elif op == 7:
            lines.append("RANK 4")
        elif op == 8:
            lines.append("STATS")
        else:
            lines.append("QUERY OVER 5000")
    lines.append("QUERY ALL")
    return lines


def build():
    add("01_smoke_basic", "smoke",
        "Create two tasks, run one timer and print a listing plus stats.", lifecycle_case())
    add("02_smoke_workflow", "smoke",
        "Full mini workflow: create, start, stop, query, rank and undo.",
        accumulation_case())
    add("03_func_task_lifecycle", "functional",
        "Task creation, deletion round trips and id reuse.", task_lifecycle_case())
    add("04_func_timer_accumulation", "functional",
        "Repeated start/stop cycles accumulate elapsed minutes per task.",
        accumulation_case())
    add("05_func_alarm_alerts", "functional",
        "Alarm insertion, duplicate rejection, capacity and alert counts.", alarm_case())
    add("06_func_query_modes", "functional",
        "ALL, RUNNING, NAME and OVER filters including empty result sets.", query_case())
    add("07_func_rank_ties", "functional",
        "Ranking ties broken by ascending id, plus k=0 and k>n.", rank_case())
    add("08_func_stats_report", "functional",
        "Mean, median, max, running and over aggregates across snapshots.", stats_case())
    add("09_func_undo_rollback", "functional",
        "Long undo chain restoring timer, alarm and deletion state.", undo_case())
    add("10_func_budget_thresholds", "functional",
        "Budget usage basis points for zero, capped and exact budgets.", budget_case())
    add("11_edge_empty", "boundary",
        "Whitespace-only stdin yields no output and exit code 0.", ["", "   ", "\t", ""])
    add("12_edge_thresholds", "boundary",
        "Exact boundary sweeps for bps, OVER limits and alarm firing.", thresholds_case())
    add("13_edge_zero_neg_extremes", "boundary",
        "Zero, negative and maximum ids, budgets, timestamps and names.", extremes_case())
    add("14_edge_single_and_ties", "boundary",
        "Single-task median and lower-middle median for even counts.", ties_case())
    add("21_edge_history_depth", "boundary",
        "History depth cap of 64 snapshots with exhausted undo.", depth_case())
    add("15_cf_early_exits", "control_flow",
        "Blank lines ignored and QUIT terminating the stream early.", early_exit_case())
    add("16_cf_loop_continue_break", "control_flow",
        "Alternating valid/invalid timer transitions across several tasks.", loop_case())
    add("17_err_syntax_args", "error_handling",
        "Unknown commands, bad arity, bad names and non-integer literals.", syntax_case())
    add("18_err_domain_recovery", "error_handling",
        "Domain errors followed by successful recovery commands.", recovery_case())
    add("19_stress_scale", "stress",
        "585 deterministic commands over 25 tasks with mixed operations.", stress_scale())
    add("20_stress_adversarial_churn", "stress",
        "309 interleaved add/start/stop/del/undo/query operations.", stress_churn())
    add("22_func_cross_state", "functional",
        "Undo restores running timers and alarms across queries and stats.", cross_state_case())


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        cid = case["id"]
        in_name = "%s.in" % cid
        out_name = "%s.out" % cid
        path = os.path.join(CASES_DIR, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]))
            if case["lines"]:
                handle.write("\n")
        manifest["cases"].append({
            "id": cid,
            "tag": case["tag"],
            "in_file": "cases/%s" % in_name,
            "out_file": "cases/%s" % out_name,
            "expected_exit_code": 0,
            "timeout_ms": 4000 if case["tag"] == "stress" else 2000,
            "description": case["description"],
        })
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
