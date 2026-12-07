#!/usr/bin/env python3
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")


def add_case(cases, case_id, tag, lines, description):
    name = case_id + ".in"
    path = os.path.join(CASE_DIR, name)
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines))
        if lines:
            handle.write("\n")
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_scale():
    lines = []
    for index in range(24):
        lines.append("ADD b%02d Base%02d %d %d %d" % (
            index, index, 1 + (index % 5), 10 + index, 80 + index * 7))
    for step in range(560):
        task_id = "b%02d" % (step % 24)
        mode = step % 6
        if mode == 0:
            lines.append("UPDATE %s %d %d %d" % (
                task_id, 1 + (step % 5), 5 + (step % 40), 100 + (step % 300)))
        elif mode == 1:
            lines.append("PROGRESS %s %d" % (task_id, (step * 7) % 101))
        elif mode == 2:
            lines.append("RANK %d" % (1 + (step % 20)))
        elif mode == 3:
            lines.append("SCHEDULE %d" % (100 + (step % 400)))
        elif mode == 4:
            lines.append("LIST PENDING %d" % (1 + (step % 5)))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = []
    for index in range(8):
        lines.append("ADD seed%d Seed%02d %d %d %d" % (
            index, index, 1 + (index % 5), 15 + index * 3, 60 + index * 11))
    for block in range(45):
        task_id = "q%02d" % block
        lines.append("ADD %s Churn%02d %d %d %d" % (
            task_id, block, 1 + (block % 5), 5 + (block % 60), 50 + (block % 400)))
        lines.append("UPDATE %s %d %d %d" % (
            task_id, 1 + ((block + 2) % 5), 8 + (block % 70), 70 + (block % 500)))
        lines.append("PROGRESS %s %d" % (task_id, (block * 13) % 100))
        lines.append("DEL %s" % task_id)
        lines.append("UNDO")
        lines.append("LIST ALL")
        lines.append("RANK %d" % (1 + (block % 10)))
        lines.append("SCHEDULE %d" % (50 + (block % 300)))
        lines.append("UNDO")
        lines.append("UNDO")
        lines.append("UNDO")
    lines.append("QUIT")
    return lines


def make_cases():
    cases = []
    add_case(cases, "01_smoke_basic", "smoke", [
        "ADD a1 Write_report 3 60 120",
        "ADD a2 Team_sync 5 30 80",
        "LIST ALL",
        "RANK 2",
        "STATS",
        "QUIT",
    ], "Create two tasks, list them, rank both, and summarize.")
    add_case(cases, "02_smoke_workflow", "smoke", [
        "ADD t1 Design_api 4 45 100",
        "ADD t2 Build_core 5 90 240",
        "ADD t3 Review_notes 2 20 60",
        "UPDATE t1 5 50 110",
        "PROGRESS t1 30",
        "LIST ACTIVE",
        "RANK 3",
        "SCHEDULE 120",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ], "A complete add-update-progress-rank-schedule-undo workflow.")

    add_case(cases, "03_func_add_list_filters", "functional", [
        "ADD z9 Alpha 5 15 50",
        "ADD a1 Beta 2 90 500",
        "ADD m5 Gamma 4 45 200",
        "ADD b2 Delta 1 120 999",
        "LIST ALL",
        "LIST PENDING",
        "LIST ALL 3",
        "LIST DONE",
        "QUIT",
    ], "Scope filters, minimum-priority filters, and id ordering.")
    add_case(cases, "04_func_update_progress_status", "functional", [
        "ADD p1 Parse_input 1 30 100",
        "UPDATE p1 4 55 180",
        "LIST ALL",
        "PROGRESS p1 50",
        "LIST ACTIVE",
        "PROGRESS p1 100",
        "LIST DONE",
        "RANK 5",
        "STATS",
        "UNDO",
        "LIST ACTIVE",
        "QUIT",
    ], "Update numeric fields and derive PENDING/ACTIVE/DONE status.")
    add_case(cases, "05_func_delete_undo", "functional", [
        "ADD x1 Old_task 2 25 60",
        "ADD y1 Keep_task 5 40 120",
        "DEL x1",
        "LIST ALL",
        "UNDO",
        "LIST ALL",
        "DEL y1",
        "UNDO",
        "RANK 2",
        "STATS",
        "QUIT",
    ], "Delete tasks, restore them through undo, and verify state.")
    add_case(cases, "06_func_rank_ties", "functional", [
        "ADD t3 Tie_three 4 30 100",
        "ADD t1 Tie_one 4 30 100",
        "ADD t2 Tie_two 4 30 100",
        "ADD t5 Tie_five 4 30 80",
        "ADD t4 Tie_four 4 30 80",
        "ADD t0 Lead_task 5 120 500",
        "ADD t6 Small_task 3 10 10",
        "PROGRESS t1 20",
        "PROGRESS t6 100",
        "RANK 7",
        "RANK 3",
        "RANK 1",
        "QUIT",
    ], "All rank tie-break keys: priority, progress, deadline, duration, id.")
    add_case(cases, "07_func_schedule_fit", "functional", [
        "ADD s1 Wide 5 40 60",
        "ADD s2 Tight 4 30 30",
        "ADD s3 Mid 3 20 100",
        "ADD s4 Huge 3 70 400",
        "ADD s5 Quick 2 10 15",
        "RANK 5",
        "SCHEDULE 100",
        "SCHEDULE 45",
        "SCHEDULE 1000",
        "QUIT",
    ], "Greedy scheduling, skipped non-fitting tasks, and late-slot counting.")
    add_case(cases, "08_func_stats_mixed", "functional", [
        "ADD m1 One 5 10 500",
        "ADD m2 Two 4 20 400",
        "ADD m3 Three 3 30 300",
        "ADD m4 Four 2 40 200",
        "ADD m5 Five 1 50 100",
        "PROGRESS m2 50",
        "PROGRESS m3 100",
        "PROGRESS m4 100",
        "LIST ALL",
        "STATS",
        "QUIT",
    ], "Integer totals, averages, completion basis points, median, earliest.")
    add_case(cases, "09_func_cross_command", "functional", [
        "ADD c1 Core 2 45 120",
        "ADD c2 Side 4 30 60",
        "UPDATE c1 5 60 150",
        "PROGRESS c1 40",
        "DEL c2",
        "LIST ALL",
        "UNDO",
        "UPDATE c2 3 20 90",
        "PROGRESS c2 100",
        "RANK 5",
        "SCHEDULE 90",
        "STATS",
        "DEL c1",
        "UNDO",
        "LIST DONE",
        "QUIT",
    ], "Interleaved mutations, undo, ranking, scheduling, and statistics.")
    add_case(cases, "10_func_undo_chain", "functional", [
        "ADD u1 Chain 3 40 100",
        "UPDATE u1 4 50 120",
        "PROGRESS u1 75",
        "DEL u1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "LIST ALL",
        "ADD u1 Fresh 2 10 30",
        "PROGRESS u1 100",
        "UNDO",
        "STATS",
        "LIST PENDING",
        "QUIT",
    ], "A four-deep inverse replay followed by a fresh mutation and undo.")

    add_case(cases, "11_edge_empty", "boundary", ["", "   ", "\t", "QUIT"], "Blank and whitespace-only input is ignored.")
    add_case(cases, "12_edge_thresholds", "boundary", [
        "ADD minT MinTask 1 1 0",
        "ADD maxT MaxTask 5 480 1000000",
        "LIST ALL 1",
        "LIST ALL 5",
        "PROGRESS minT 0",
        "PROGRESS maxT 100",
        "RANK 2",
        "SCHEDULE 1",
        "SCHEDULE 100000",
        "STATS",
        "UPDATE minT 5 480 1000000",
        "UPDATE maxT 1 1 0",
        "LIST ALL",
        "QUIT",
    ], "Exact inclusive lower and upper bounds for every numeric field.")
    add_case(cases, "13_edge_zero_neg_extremes", "boundary", [
        "ADD z Zero 0 0 0",
        "ADD n Neg 3 -5 100",
        "ADD d NegD 3 10 -1",
        "RANK 0",
        "SCHEDULE 0",
        "LIST ALL 0",
        "ADD ok Okay 1 1 0",
        "PROGRESS ok -1",
        "PROGRESS ok 101",
        "UPDATE ok 0 1 0",
        "UPDATE ok 1 481 0",
        "UPDATE ok 1 1 -1",
        "PROGRESS ok 0",
        "STATS",
        "QUIT",
    ], "Zero and negative extremes rejected, with recovery to a valid task.")
    add_case(cases, "14_edge_single_and_ties", "boundary", [
        "ADD solo Only 4 25 50",
        "STATS",
        "RANK 1",
        "SCHEDULE 25",
        "SCHEDULE 24",
        "PROGRESS solo 100",
        "LIST DONE",
        "RANK 1",
        "PROGRESS solo 0",
        "UNDO",
        "UNDO",
        "LIST ALL",
        "UNDO",
        "STATS",
        "LIST ALL",
        "QUIT",
    ], "A singleton state exercises exact-fit, empty rank, and repeated undo.")

    add_case(cases, "15_cf_early_exits", "control_flow", [
        "ADD",
        "ADD a1 A 2 30 100",
        "UPDATE",
        "UPDATE a1 3 20 80",
        "DEL",
        "PROGRESS",
        "PROGRESS a1 25",
        "QUIT now",
        "LIST ACTIVE",
        "RANK 1",
        "QUIT",
    ], "Guard-clause early returns followed by a rejected QUIT and recovery.")
    add_case(cases, "16_cf_loop_continue_break", "control_flow", [
        "ADD k1 K1 5 120 200",
        "ADD k2 K2 4 40 50",
        "ADD k3 K3 4 30 70",
        "ADD k4 K4 3 90 150",
        "ADD k5 K5 2 10 20",
        "ADD k6 K6 1 60 300",
        "BOGUS",
        "PROGRESS k2 60",
        "RANK 10",
        "SCHEDULE 80",
        "SCHEDULE 200",
        "UPDATE k5 5 180 30",
        "SCHEDULE 80",
        "UNDO",
        "LIST ALL",
        "PROGRESS k4 100",
        "RANK 10",
        "STATS",
        "QUIT",
    ], "Scheduling skips oversized tasks while iteration continues; undo restores.")

    add_case(cases, "17_err_syntax_args", "error_handling", [
        "ADD onlytwo",
        "ADD q1 T 2 30",
        "UPDATE q1 3 40",
        "DEL",
        "PROGRESS q1",
        "LIST",
        "LIST BOGUS",
        "LIST ALL 9",
        "RANK",
        "RANK 2x",
        "SCHEDULE 10 extra",
        "STATS extra",
        "frobnicate x",
        "ADD q1 Duplicate 2 30 100",
        "ADD q1 Valid 4 25 90",
        "LIST ALL",
        "QUIT",
    ], "Malformed arity, tokens, scopes, and unknown commands, then recovery.")
    add_case(cases, "18_err_domain_recovery", "error_handling", [
        "ADD a A 1 10 100",
        "ADD a Dup 2 20 200",
        "UPDATE ghost 3 10 50",
        "PROGRESS ghost 50",
        "DEL ghost",
        "ADD b B 6 10 100",
        "ADD c C 3 0 100",
        "ADD d D 3 10 -5",
        "UPDATE a 3 20 80",
        "PROGRESS a 40",
        "PROGRESS a 101",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "ADD e E 5 30 60",
        "LIST ALL",
        "QUIT",
    ], "Duplicate, missing, and range errors do not mutate; undo then empties state.")

    add_case(cases, "19_stress_scale", "stress", stress_scale(),
             "585 deterministic commands over 24 tasks exercising every subsystem.")
    add_case(cases, "20_stress_adversarial_churn", "stress", stress_churn(),
             "504 interleaved add/update/progress/delete/undo/query operations.")
    return cases


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    random.Random(2026)
    cases = make_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p283_tasktracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
