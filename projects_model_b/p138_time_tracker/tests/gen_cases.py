"""Generate the deterministic 20-case protocol suite for the time tracker."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description):
    """Write one input case and register its manifest record."""
    body = "\n".join(lines).rstrip() + "\n"
    in_file = CASE_DIR / (case_id + ".in")
    in_file.write_text(body, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


CASE_DIR.mkdir(parents=True, exist_ok=True)

add("01_smoke_basic", "smoke", [
    "REGISTER alpha Alpha work 60 30",
    "REPORT alpha",
    "START alpha 0",
    "REPORT alpha",
    "STOP alpha 12",
    "REPORT alpha",
    "REPORT ALL",
    "LEADERBOARD ALL 2",
    "EXIT",
], "Register, time, report, rank, and exit.")

add("02_smoke_workflow", "smoke", [
    "REGISTER a1 Design work 120 45",
    "REGISTER a2 Review study 40 10",
    "START a1 0",
    "STOP a1 20",
    "START a2 20",
    "STOP a2 35",
    "REPORT ALL",
    "LEADERBOARD ALL 5",
    "ROLLBACK 1",
    "REPORT a2",
    "QUIT",
], "Two-task workflow ending through QUIT after rollback.")

add("03_func_register_report", "functional", [
    "REGISTER x X work 50 10",
    "REGISTER y Y study 25 25",
    "REGISTER z Z work 80 0",
    "REPORT x",
    "REPORT y",
    "REPORT z",
    "REPORT ALL",
    "REGISTER x X2 work 50 10",
], "Entity creation, single reports, summary, and duplicate rejection.")

add("04_func_timer_sessions", "functional", [
    "REGISTER a Timer work 90 45",
    "START a 0",
    "STOP a 0",
    "REPORT a",
    "START a 10",
    "STOP a 25",
    "START a 50",
    "STOP a 65",
    "REPORT a",
    "REPORT ALL",
], "Zero-length and multi-session timers accumulate exactly.")

add("05_func_thresholds", "functional", [
    "REGISTER t1 T1 work 10 5",
    "REGISTER t2 T2 work 4 0",
    "REGISTER t3 T3 work 10 10",
    "START t1 0",
    "STOP t1 4",
    "REPORT t1",
    "START t1 10",
    "STOP t1 11",
    "REPORT t1",
    "REPORT t2",
    "START t3 0",
    "STOP t3 9",
    "REPORT t3",
    "START t3 20",
    "STOP t3 21",
    "REPORT t3",
    "REPORT ALL",
], "Alert comparisons below, at, and above exact thresholds.")

add("06_func_rollback_chain", "functional", [
    "REGISTER a A work 50 20",
    "START a 0",
    "STOP a 10",
    "ROLLBACK 2",
    "REPORT a",
    "ROLLBACK 0",
    "STOP a 45",
    "REPORT ALL",
    "ROLLBACK 10",
    "REPORT ALL",
    "LEADERBOARD ALL 5",
], "Nested snapshots, partial rollback, clamp-to-history, and empty state.")

add("07_func_leaderboard_ties", "functional", [
    "REGISTER a A work 100 10",
    "REGISTER b B work 100 10",
    "REGISTER c C work 100 10",
    "REGISTER d D work 100 10",
    "REGISTER e E home 100 10",
    "START c 0",
    "STOP c 0",
    "START c 10",
    "STOP c 30",
    "START b 0",
    "STOP b 20",
    "START a 0",
    "STOP a 20",
    "START d 0",
    "STOP d 10",
    "START e 0",
    "STOP e 15",
    "LEADERBOARD ALL 10",
    "LEADERBOARD work 3",
    "LEADERBOARD home 5",
    "LEADERBOARD missing 5",
], "Actual, session, and id tie-break ordering plus category filters.")

add("08_func_category_filter", "functional", [
    "REGISTER w1 W1 work 40 5",
    "REGISTER s1 S1 study 50 5",
    "REGISTER h1 H1 home 60 5",
    "REGISTER w2 W2 work 70 5",
    "START w1 0",
    "STOP w1 8",
    "START s1 0",
    "STOP s1 20",
    "START h1 0",
    "STOP h1 5",
    "START w2 0",
    "STOP w2 4",
    "LEADERBOARD ALL 4",
    "LEADERBOARD work 9",
    "LEADERBOARD study 1",
    "LEADERBOARD home 0",
], "Category predicates and top-K slicing on a mixed registry.")

add("09_func_remove_restore", "functional", [
    "REGISTER a A work 80 20",
    "START a 0",
    "STOP a 12",
    "REMOVE a",
    "REPORT a",
    "START a 1",
    "ROLLBACK 1",
    "REPORT a",
    "REMOVE a",
    "ROLLBACK 1",
    "LEADERBOARD ALL 5",
], "Removal errors followed by restoration of the prior task.")

add("10_func_cross_state", "functional", [
    "REGISTER a Active work 30 6",
    "REGISTER b Idle home 30 6",
    "START a 5",
    "REPORT ALL",
    "REMOVE a",
    "REPORT a",
    "ROLLBACK 1",
    "REPORT a",
    "STOP a 17",
    "REPORT ALL",
    "LEADERBOARD ALL 2",
], "Running state survives snapshot restoration across commands.")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "REPORT ALL",
    "",
    "LEADERBOARD ALL 3",
    "LEADERBOARD work 0",
], "Blank lines, empty summaries, and empty leaderboards at EOF.")

add("12_edge_thresholds", "boundary", [
    "REGISTER a A work 3 1",
    "START a 0",
    "STOP a 0",
    "REPORT a",
    "START a 1",
    "STOP a 2",
    "REPORT a",
    "START a 10",
    "STOP a 11",
    "START a 20",
    "STOP a 21",
    "REPORT a",
    "REGISTER z Z work 1 1",
    "START z 0",
    "STOP z 1",
    "REPORT z",
    "REGISTER bad B work 2 3",
], "Exact below/equal/over sweeps and floor utilization of 10000.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER zero Zero work 1 0",
    "START zero 0",
    "STOP zero 0",
    "REPORT zero",
    "START zero 0",
    "STOP zero 0",
    "REPORT zero",
    "START zero -1",
    "ROLLBACK -1",
    "LEADERBOARD ALL -1",
    "REGISTER neg N work -5 0",
    "START zero 1000000",
    "STOP zero 1000000",
    "REPORT ALL",
], "Zero budget boundary, zero threshold, clock zero, and negatives.")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER solo Solo work 7 3",
    "START solo 100",
    "STOP solo 103",
    "REPORT solo",
    "LEADERBOARD ALL 1",
    "START solo 103",
    "STOP solo 104",
    "REPORT solo",
    "REGISTER aa A work 9 4",
    "REGISTER ab B work 9 4",
    "START aa 0",
    "STOP aa 4",
    "START ab 0",
    "STOP ab 4",
    "LEADERBOARD ALL 2",
], "Single-task limits and equal actual/session id ordering.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER a A work 20 5",
    "REPORT a",
    "exit",
    "REPORT a",
    "EXIT ignored",
    "REPORT ALL",
], "Lowercase exit is an error, then explicit EXIT short-circuits input.")

add("16_cf_loop_continue_break", "control_flow", [
    "   REGISTER alpha Alpha work 30 10",
    "",
    "REPORT alpha   ",
    "",
    "START alpha 0",
    "STOP alpha 0",
    "LEADERBOARD ALL 0",
    "LEADERBOARD ALL 1",
    "REPORT ALL",
    "",
    "LEADERBOARD ALPHA 2",
], "Blank-line continue, zero-K break, case sensitivity, and EOF.")

add("17_err_syntax_args", "error_handling", [
    "REGISTER good Good work 30 10",
    "BOGUS",
    "REGISTER only",
    "REGISTER bad!id Name work 10 1",
    "REGISTER x Name! work 10 1",
    "REGISTER y Y work 10 1 extra",
    "START good +5",
    "STOP good 9999999999999",
    "ROLLBACK -2",
    "ROLLBACK 10001",
    "LEADERBOARD ALL 1001",
    "LEADERBOARD bad! 2",
    "REPORT",
    "REPORT good extra",
    "REPORT ALL",
    "EXIT",
], "Unknown commands, arity, identifier, sign, length, and bound errors.")

add("18_err_domain_recovery", "error_handling", [
    "START missing 0",
    "STOP missing 1",
    "REGISTER good Good work 20 5",
    "REGISTER good Again work 20 5",
    "START good 0",
    "START good 5",
    "STOP good 2",
    "REPORT nope",
    "REMOVE nope",
    "REPORT good",
    "STOP good 9",
    "REPORT good",
    "REGISTER other Other work 4 4",
    "START other 0",
    "STOP other 3",
    "REPORT other",
    "REPORT ALL",
    "LEADERBOARD ALL 2",
], "Domain/state errors each followed by successful recovery.")


def build_scale():
    """Build a 600-line timer workload with 40 registered tasks."""
    lines = []
    for index in range(40):
        category = ("work", "study", "home")[index % 3]
        budget = RNG.randrange(30, 121)
        alert_at = RNG.randrange(0, budget + 1)
        lines.append(
            f"REGISTER t{index:02d} T{index} {category} {budget} {alert_at}"
        )
    active = {}
    clock = 0
    for step in range(560):
        task_id = f"t{RNG.randrange(40):02d}"
        action = RNG.randrange(10)
        if action < 4:
            if task_id in active:
                start = active.pop(task_id)
                stop = start + RNG.randrange(0, 21)
                lines.append(f"STOP {task_id} {stop}")
                clock = max(clock, stop)
            else:
                start = clock + RNG.randrange(0, 8)
                active[task_id] = start
                lines.append(f"START {task_id} {start}")
        elif action < 7:
            lines.append(f"STOP {task_id} {clock + RNG.randrange(0, 5)}")
        elif action < 9:
            if RNG.randrange(3) == 0:
                lines.append("REPORT ALL")
            else:
                lines.append(f"REPORT {task_id}")
        else:
            selector = ("ALL", "work", "study", "home")[RNG.randrange(4)]
            lines.append(f"LEADERBOARD {selector} {RNG.randrange(1, 8)}")
    lines.append("REPORT ALL")
    return lines


def build_churn():
    """Build a 500-line interleaved CRUD, rollback, and query workload."""
    lines = []
    for index in range(12):
        category = ("work", "study", "home")[index % 3]
        budget = RNG.randrange(20, 90)
        alert_at = RNG.randrange(0, budget + 1)
        lines.append(
            f"REGISTER c{index:02d} C{index} {category} {budget} {alert_at}"
        )
    clock = 0
    for step in range(488):
        task_id = f"c{RNG.randrange(12):02d}"
        action = RNG.randrange(10)
        if action < 3:
            budget = RNG.randrange(20, 90)
            alert_at = RNG.randrange(0, budget + 1)
            category = ("work", "study", "home")[RNG.randrange(3)]
            lines.append(
                f"REGISTER {task_id} C{step} {category} {budget} {alert_at}"
            )
        elif action < 5:
            lines.append(f"START {task_id} {clock + RNG.randrange(0, 9)}")
        elif action < 7:
            lines.append(f"STOP {task_id} {clock + RNG.randrange(0, 15)}")
        elif action < 8:
            lines.append(f"REMOVE {task_id}")
        elif action < 9:
            lines.append(f"ROLLBACK {RNG.randrange(0, 6)}")
        else:
            selector = ("ALL", "work", "study", "home")[RNG.randrange(4)]
            lines.append(f"LEADERBOARD {selector} {RNG.randrange(0, 6)}")
        clock += 1
    lines.append("REPORT ALL")
    return lines


add("19_stress_scale", "stress", build_scale(),
    "Six hundred lines of timers, reports, and leaderboards over 40 tasks.")
add("20_stress_adversarial_churn", "stress", build_churn(),
    "Five hundred lines of interleaved register/start/stop/remove/rollback/query.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p138_time_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print(f"generated {len(CASES)} cases")
