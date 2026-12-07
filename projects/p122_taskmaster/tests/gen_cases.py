#!/usr/bin/env python3
"""Generate the deterministic TaskMaster semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)


def make_scale():
    commands = []
    for tid in range(1, 121):
        priority = 1 + (tid * 3) % 5
        duration = 10 + (tid * 7) % 45
        deadline = 300 + tid * 13
        commands.append("ADD %d job%d %d %d %d" % (tid, tid, priority, duration, deadline))
        if tid % 12 == 0:
            commands.append("LIST ALL 6")
    for batch in range(12):
        commands.append("SCHED %d" % (batch * 50))
        commands.append("LIST SCHEDULED 4")
    for tid in range(1, 121):
        choice = tid % 5
        if choice == 0:
            commands.append("DONE %d %d" % (tid, (tid * 11) % 80))
        elif choice == 1:
            commands.append("UPDATE %d %d %d %d" % (tid, 1 + tid % 5, 15 + tid % 30, 500 + tid))
        elif choice == 2:
            commands.append("DEL %d" % tid)
        elif choice == 3:
            commands.append("UNDO")
        else:
            commands.append("STATS")
    next_id = 1000
    for step in range(100):
        operation = step % 4
        if operation == 0:
            commands.append("ADD %d extra%d %d %d %d" % (
                next_id, step, 1 + step % 5, 10 + step % 35, 900 + step))
            next_id += 1
        elif operation == 1:
            commands.append("UPDATE %d %d %d %d" % (
                1 + step % 120, 1 + (step + 2) % 5, 20 + step % 20, 700 + step))
        elif operation == 2:
            commands.append("DONE %d %d" % (1 + step % 120, step % 90))
        else:
            commands.append("LIST URGENT 5")
    fillers = ["STATS", "LIST ALL 5", "SCHED 1200", "UNDO", "LIST PENDING 3"]
    index = 0
    while len(commands) < 700:
        commands.append(fillers[index % len(fillers)])
        index += 1
    commands = commands[:700]
    return commands


def make_churn():
    commands = []
    for tid in range(1, 81):
        commands.append("ADD %d churn%d %d %d %d" % (
            tid, tid, 1 + tid % 5, 8 + tid % 25, 220 + tid % 300))
    next_id = 500
    for step in range(570):
        operation = RNG.randrange(9)
        if operation == 0:
            commands.append("ADD %d c%d %d %d %d" % (
                next_id, next_id, 1 + step % 5, 5 + step % 40, 260 + step % 500))
            next_id += 1
        elif operation == 1:
            commands.append("UPDATE %d %d %d %d" % (
                1 + RNG.randrange(200), 1 + step % 5, 5 + step % 50, 240 + step % 400))
        elif operation == 2:
            commands.append("DONE %d %d" % (1 + RNG.randrange(200), RNG.randrange(80)))
        elif operation == 3:
            commands.append("DEL %d" % (1 + RNG.randrange(200)))
        elif operation == 4:
            commands.append("UNDO")
        elif operation == 5:
            commands.append("SCHED %d" % (step * 3))
        elif operation == 6:
            commands.append("LIST %s %d" % (["ALL", "PENDING", "SCHEDULED", "DONE", "URGENT"][step % 5], 1 + step % 8))
        elif operation == 7:
            commands.append("STATS")
        else:
            commands.append("ADD %d %s 2 15 400" % (next_id, "bad!"))
            next_id += 1
    commands = commands[:650]
    return commands


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", "\n".join([
        "ADD 1 plan 5 30 100",
        "ADD 2 write 3 20 80",
        "",
        "LIST ALL 5",
        "DONE 2 25",
        "STATS",
        "QUIT"])))
    cases.append(("02_smoke_workflow", "smoke", "\n".join([
        "ADD 10 design 4 40 150",
        "ADD 11 review 5 25 100",
        "SCHED 0",
        "DONE 11 30",
        "LIST DONE 5",
        "STATS",
        "UNDO",
        "LIST ALL 5"])))
    cases.append(("03_func_crud_lifecycle", "functional", "\n".join([
        "ADD 10 alpha 4 40 200",
        "ADD 11 beta 2 30 300",
        "UPDATE 10 5 25 150",
        "LIST ALL 5",
        "DONE 11 20",
        "DEL 10",
        "LIST ALL 5",
        "UNDO",
        "LIST ALL 5"])))
    cases.append(("04_func_delete_undo", "functional", "\n".join([
        "ADD 1 one 3 10 100",
        "ADD 2 two 4 20 120",
        "ADD 3 three 5 30 140",
        "DEL 2",
        "LIST ALL 5",
        "UNDO",
        "DEL 1",
        "DEL 3",
        "LIST ALL 5",
        "UNDO",
        "LIST ALL 5"])))
    cases.append(("05_func_schedule_fit", "functional", "\n".join([
        "ADD 4 early 5 5 20",
        "ADD 1 exact 5 20 30",
        "ADD 2 middle 5 15 24",
        "ADD 3 final 4 10 100",
        "SCHED 10",
        "LIST PENDING 10",
        "UNDO",
        "SCHED 25",
        "LIST SCHEDULED 10"])))
    cases.append(("06_func_list_modes", "functional", "\n".join([
        "ADD 1 urgent 5 10 105",
        "ADD 2 calm 2 20 500",
        "ADD 3 tiny 4 5 80",
        "ADD 4 later 2 15 400",
        "SCHED 0",
        "DONE 3 5",
        "LIST PENDING 10",
        "LIST SCHEDULED 10",
        "LIST DONE 10",
        "LIST URGENT 10",
        "LIST ALL 2"])))
    cases.append(("07_func_ranking_ties", "functional", "\n".join([
        "ADD 7 zeta 5 10 100",
        "ADD 3 yank 5 10 100",
        "ADD 5 xi 4 10 100",
        "ADD 2 wolf 5 10 50",
        "ADD 9 vine 5 9 100",
        "LIST ALL 5",
        "LIST ALL 1",
        "SCHED 0",
        "LIST SCHEDULED 5"])))
    cases.append(("08_func_stats", "functional", "\n".join([
        "ADD 1 a 5 20 40",
        "ADD 2 b 4 30 300",
        "ADD 3 c 3 50 500",
        "SCHED 0",
        "DONE 1 70",
        "DONE 2 10",
        "STATS",
        "UNDO",
        "STATS"])))
    cases.append(("09_func_undo_chain", "functional", "\n".join([
        "ADD 1 first 3 10 100",
        "ADD 2 second 4 20 200",
        "UPDATE 1 5 15 150",
        "DEL 2",
        "LIST ALL 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL 5",
        "UNDO",
        "LIST ALL 5"])))
    cases.append(("10_func_cross_state", "functional", "\n".join([
        "ADD 8 cross 4 25 120",
        "SCHED 20",
        "LIST SCHEDULED 5",
        "UPDATE 8 5 15 140",
        "LIST PENDING 5",
        "SCHED 40",
        "DONE 8 30",
        "STATS",
        "UNDO",
        "STATS"])))
    cases.append(("11_func_full_pipeline", "functional", "\n".join([
        "ADD 1 one 2 10 90",
        "ADD 2 two 5 20 80",
        "ADD 3 three 3 30 150",
        "ADD 4 four 1 15 300",
        "SCHED 0",
        "DONE 2 20",
        "LIST ALL 10",
        "STATS",
        "UNDO",
        "DEL 3",
        "LIST ALL 10",
        "UNDO",
        "LIST ALL 10"])))
    cases.append(("12_edge_empty", "boundary", "\n \n\t\n\n"))
    cases.append(("13_edge_thresholds", "boundary", "\n".join([
        "ADD 1 tight 5 10 110",
        "ADD 2 loose 5 10 111",
        "ADD 3 exact 5 20 30",
        "LIST URGENT 10",
        "SCHED 10",
        "UPDATE 3 3 21 30",
        "SCHED 10",
        "LIST PENDING 5"])))
    cases.append(("14_edge_zero_neg_extremes", "boundary", "\n".join([
        "ADD 0 zero 1 1 1",
        "ADD -1 neg 1 1 1",
        "ADD 1000001 huge 1 1 1",
        "ADD 1 low 1 1 1",
        "DONE 1 0",
        "LIST ALL 0",
        "SCHED -5",
        "STATS"])))
    cases.append(("15_edge_single_ties", "boundary", "\n".join([
        "ADD 42 only 3 5 50",
        "LIST ALL 10",
        "LIST URGENT 1",
        "DONE 42 5",
        "LIST DONE 10",
        "STATS"])))
    cases.append(("16_edge_limits", "boundary", "\n".join([
        "ADD 1000000 abcdefghijklmnopqrst 5 600 100000",
        "LIST ALL 1",
        "SCHED 100000",
        "UPDATE 1000000 1 600 100000",
        "ADD 1000001 abcdefghijklmnopqrstu 5 600 100000",
        "ADD 1000000 duplicate 1 1 1",
        "STATS"])))
    cases.append(("17_cf_early_exits", "control_flow", "\n".join([
        "BOGUS 1 2",
        "ADD 1 only 2",
        "ADD 1 gate 5 10 100",
        "UPDATE 1 0 10 100",
        "UPDATE 1 4 12 120",
        "DONE 1 8",
        "LIST DONE 5"])))
    cases.append(("18_cf_loop_continue_break", "control_flow", "\n".join([
        "ADD 1 fit 5 5 30",
        "ADD 2 miss 5 15 10",
        "ADD 3 fit2 4 10 100",
        "ADD 4 miss2 5 1 12",
        "ADD 5 fit3 3 20 200",
        "SCHED 10",
        "LIST PENDING 10",
        "UPDATE 2 2 5 200",
        "UPDATE 4 2 5 200",
        "SCHED 50",
        "DONE 2 5",
        "DONE 4 9",
        "STATS"])))
    cases.append(("19_cf_alternating_branches", "control_flow", "\n".join([
        "ADD 5 odd 3 15 150",
        "ADD 5 even 2 10 100",
        "ADD 8 branch 5 20 80",
        "DONE 8 10",
        "UPDATE 8 4 20 90",
        "DONE 8 5",
        "DONE 8 6",
        "DEL 5",
        "UNDO",
        "LIST ALL 10",
        "LIST SCHEDULED 3"])))
    cases.append(("20_err_syntax_args", "error_handling", "\n".join([
        "ADD 1",
        "ADD x alpha 1 1 1",
        "ADD 2 bad! 1 1 1",
        "ADD 3 alpha 6 1 1",
        "ADD 4 alpha 1 0 1",
        "ADD 5 alpha 1 1 0",
        "LIST ALL",
        "LIST WRONG 2",
        "DONE 1",
        "STATS extra",
        "ADD 6 good 2 10 100",
        "STATS"])))
    cases.append(("21_err_domain_recovery", "error_handling", "\n".join([
        "ADD 1 real 3 10 100",
        "ADD 1 copy 2 10 100",
        "UPDATE 99 2 10 100",
        "DONE 99 5",
        "DEL 99",
        "SCHED 0",
        "DONE 1 20",
        "DONE 1 1",
        "UPDATE 1 2 5 50",
        "ADD 2 after 4 10 200",
        "SCHED 100",
        "STATS"])))
    cases.append(("22_err_undo_empty", "error_handling", "\n".join([
        "UNDO",
        "UNDO",
        "ADD 1 saved 2 10 50",
        "UNDO",
        "UNDO",
        "ADD 2 again 3 15 70",
        "LIST ALL 5"])))
    cases.append(("23_stress_scale", "stress", "\n".join(make_scale())))
    cases.append(("24_stress_adversarial_churn", "stress", "\n".join(make_churn())))
    return cases


def write_suite():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for number, (case_id, tag, content) in enumerate(build_cases(), 1):
        in_name = "cases/%s.in" % case_id
        out_name = "cases/%s.out" % case_id
        path = os.path.join(HERE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(content)
            if not content.endswith("\n"):
                handle.write("\n")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": "Deterministic %s case %02d for TaskMaster protocol semantics." % (tag, number),
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p122_taskmaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    write_suite()
