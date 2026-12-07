"""Deterministic case generator for FlexiSchedule (21 cases, 6 tags)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p254_flexischedule"

CASES_LIST = []


def emit(name, tag, lines, desc):
    CASES_LIST.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/%s.in" % name,
        "out_file": "cases/%s.out" % name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines))
        if len(lines) > 0:
            handle.write("\n")


def basic_cases():
    emit("01_smoke_basic", "smoke", [
        "SETDAY 480 15",
        "ADD 1 write 120 5 1",
        "ADD 2 review 90 7 0",
        "ADD 3 mail 30 3 1",
        "SCHEDULE",
        "STATS",
        "HIST",
        "QUIT",
    ], "basic setday/add/schedule/stats flow")
    emit("02_smoke_workflow", "smoke", [
        "ADD 10 plan 60 4",
        "ADD 11 build 180 8",
        "UPD 10 75 6",
        "SCHEDULE",
        "QUERY P 6",
        "DEL 11",
        "UNDO",
        "STATS LOAD",
        "QUIT",
    ], "add/update/query/delete/undo workflow")


def functional_cases():
    emit("03_func_crud_basics", "functional", [
        "ADD 1 alpha 45 2",
        "ADD 2 beta 60 4",
        "ADD 3 gamma 90 6",
        "QUERY NAME b",
        "QUERY MIN 50",
        "QUERY P 2",
        "DEL 2",
        "QUERY NAME b",
        "STATS",
        "QUIT",
    ], "crud plus all three query modes")
    emit("04_func_update_delete", "functional", [
        "ADD 5 t5 100 3",
        "ADD 6 t6 200 7",
        "UPD 5 150 9",
        "UPD 6 40 1",
        "QUERY P 9",
        "QUERY MIN 100",
        "DEL 5",
        "UNDO",
        "QUERY MIN 100",
        "STATS",
        "QUIT",
    ], "update then delete with undo restore")
    emit("05_func_schedule_packing", "functional", [
        "SETDAY 300 20",
        "ADD 1 fixed_a 60 2 1",
        "ADD 2 fixed_b 40 8 1",
        "ADD 3 flex_a 100 9 0",
        "ADD 4 flex_b 80 9 0",
        "ADD 5 flex_c 50 5 0",
        "SCHEDULE",
        "STATS LOAD",
        "QUIT",
    ], "fixed-first ordering and greedy packing")
    emit("06_func_ranking_ties", "functional", [
        "SETDAY 500 10",
        "ADD 9 same 70 5",
        "ADD 4 same 70 5",
        "ADD 7 same 70 5",
        "ADD 2 big 120 8",
        "ADD 3 tiny 20 8",
        "SCHEDULE",
        "TOPK 4",
        "QUIT",
    ], "priority/duration/id tie-breaking")
    emit("07_func_query_modes", "functional", [
        "ADD 12 apple 33 1 1",
        "ADD 13 apricot 44 2 0",
        "ADD 14 banana 55 3 1",
        "ADD 15 berry 66 4 0",
        "ADD 16 cherry 77 5 1",
        "QUERY NAME a",
        "QUERY NAME b",
        "QUERY MIN 55",
        "QUERY P 1",
        "QUERY NAME z",
        "QUIT",
    ], "name prefix, min duration, priority filters")
    emit("08_func_undo_rollback", "functional", [
        "SETDAY 400 25",
        "ADD 21 keep 60 4",
        "ADD 22 temp 90 5",
        "UPD 21 80 7",
        "DEL 22",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY MIN 0",
        "SCHEDULE",
        "HIST",
        "QUIT",
    ], "triple undo replays state backwards")
    emit("09_func_stats_aggregates", "functional", [
        "ADD 31 a 10 1 1",
        "ADD 32 b 20 2 0",
        "ADD 33 c 30 3 1",
        "ADD 34 d 40 4 0",
        "ADD 35 e 50 5 1",
        "STATS",
        "STATS LOAD",
        "HIST",
        "QUIT",
    ], "integer mean, max, fixed count, prio sum")
    emit("10_func_cross_command", "functional", [
        "SETDAY 260 20",
        "ADD 41 first 50 6 1",
        "ADD 42 second 70 8 0",
        "ADD 43 third 90 8 0",
        "SCHEDULE",
        "UPD 42 40 9",
        "SCHEDULE",
        "TOPK 2",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ], "schedule reacts to updates and undo")


def boundary_cases():
    emit("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
        "STATS",
        "QUERY MIN 0",
        "SCHEDULE",
        "HIST",
        "QUIT",
    ], "empty stdin noise with empty-state queries")
    emit("12_edge_thresholds", "boundary", [
        "SETDAY 100 0",
        "ADD 1 exact 100 9",
        "ADD 2 over 101 9",
        "ADD 3 zero 0 9",
        "ADD 4 prio_low 10 0",
        "ADD 5 prio_high 10 10",
        "SCHEDULE",
        "SETDAY 100 100",
        "SCHEDULE",
        "SETDAY 0 0",
        "ADD 6 none 1 1",
        "STATS",
        "QUIT",
    ], "exact boundary vs over-limit rejects")
    emit("13_edge_zero_neg_extremes", "boundary", [
        "SETDAY -5 2",
        "SETDAY 480 -1",
        "SETDAY 480 481",
        "ADD -3 neg 10 2",
        "ADD 7 negdur -10 2",
        "ADD 8 negprio 10 -1",
        "ADD 9 ok 10 1",
        "QUERY MIN -2",
        "QUERY P -1",
        "UNDO",
        "STATS",
        "QUIT",
    ], "negative and zero extremes exercise ranges")
    emit("14_edge_single_and_ties", "boundary", [
        "SETDAY 10 5",
        "ADD 1 only 10 5",
        "SCHEDULE",
        "SETDAY 14 5",
        "ADD 2 only2 10 5",
        "SCHEDULE",
        "SETDAY 30 5",
        "ADD 3 a 10 5",
        "ADD 4 b 10 5",
        "ADD 5 c 10 5",
        "SCHEDULE",
        "QUIT",
    ], "single task exact fit and equal-cost ties")


def control_cases():
    emit("15_cf_early_exits", "control_flow", [
        "QUIT",
        "ADD 1 never 10 1",
        "STATS",
    ], "quit exits before later commands")
    emit("16_cf_loop_continue_break", "control_flow", [
        "SETDAY 240 30",
        "ADD 1 skip_a 200 9",
        "ADD 2 skip_b 30 9",
        "ADD 3 late 40 2",
        "ADD 4 early 50 8 1",
        "ADD 5 mid 20 5",
        "SCHEDULE",
        "QUERY MIN 40",
        "TOPK 3",
        "QUIT",
    ], "continue on non-fitting task, break on quit")
    emit("17_cf_alternating_paths", "control_flow", [
        "SETDAY 200 10",
        "ADD 1 a 60 2",
        "UPD 1 60 8",
        "ADD 1 dup 10 1",
        "DEL 9",
        "ADD 2 b 50 2",
        "QUERY NAME q",
        "STATS",
        "UNDO",
        "ADD 3 c 70 4",
        "SCHEDULE",
        "QUIT",
    ], "alternating success and error paths")


def error_cases():
    emit("18_err_syntax_args", "error_handling", [
        "BOGUS 1 2",
        "ADD",
        "ADD 1 onlyname",
        "ADD x name 10 2",
        "UPD 1",
        "DEL",
        "QUERY",
        "QUERY X 5",
        "STATS EXTRA",
        "TOPK",
        "UNDO EXTRA",
        "STATS",
        "QUIT",
    ], "unknown command and malformed argument counts")
    emit("19_err_domain_recovery", "error_handling", [
        "ADD 1 a 10 1",
        "ADD 1 dup 20 2",
        "UPD 77 30 3",
        "DEL 88",
        "ADD 2 b 999 3",
        "QUERY P 0",
        "ADD 2 b 20 3",
        "UNDO",
        "UNDO",
        "QUERY NAME a",
        "STATS",
        "QUIT",
    ], "domain errors followed by valid recovery")


def stress_cases():
    rng = random.Random(2026)
    lines = ["SETDAY 480 15"]
    names = ["sync", "build", "test", "docs", "review", "deploy", "triage", "patch"]
    for tid in range(1, 41):
        name = names[tid % len(names)]
        dur = 5 + (tid * 7) % 90
        prio = 1 + (tid % 9)
        fixed = 1 if tid % 5 == 0 else 0
        lines.append("ADD %d %s%d %d %d %d" % (tid, name, tid, dur, prio, fixed))
    for step in range(520):
        op = rng.randint(0, 9)
        if op <= 3:
            lines.append("SCHEDULE")
        elif op <= 5:
            tid = rng.randint(1, 45)
            lines.append("QUERY MIN %d" % (tid * 3))
        elif op == 6:
            lines.append("STATS")
        elif op == 7:
            lines.append("HIST")
        else:
            tid = rng.randint(1, 40)
            dur = 5 + (step * 3) % 120
            lines.append("UPD %d %d %d" % (tid, dur, 1 + step % 9))
    lines.append("STATS LOAD")
    lines.append("QUIT")
    emit("20_stress_scale", "stress", lines, "600+ deterministic commands at scale")

    churn = ["SETDAY 360 12"]
    for tid in range(1, 31):
        churn.append("ADD %d item%d %d %d %d" % (tid, tid, 10 + tid, 1 + tid % 9, tid % 2))
    for step in range(400):
        op = rng.randint(0, 8)
        tid = rng.randint(1, 35)
        if op == 0:
            churn.append("ADD %d dyn%d %d %d 0" % (40 + step % 20, step, 8 + step % 40, 1 + step % 9))
        elif op == 1:
            churn.append("UPD %d %d %d" % (tid, 6 + step % 70, 1 + step % 9))
        elif op == 2:
            churn.append("DEL %d" % tid)
        elif op == 3:
            churn.append("UNDO")
        elif op == 4:
            churn.append("ADD %d dup%d 5 2 0" % (2, step))
        elif op == 5:
            churn.append("SCHEDULE")
        elif op == 6:
            churn.append("QUERY MIN %d" % (10 + step % 50))
        elif op == 7:
            churn.append("TOPK 5")
        else:
            churn.append("STATS")
    churn.append("HIST")
    churn.append("QUIT")
    emit("21_stress_adversarial_churn", "stress", churn, "interleaved add/update/delete/undo churn")


def main():
    os.makedirs(CASES, exist_ok=True)
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
