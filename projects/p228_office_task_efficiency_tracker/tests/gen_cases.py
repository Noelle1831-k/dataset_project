#!/usr/bin/env python3
"""Deterministic case generator for the office task efficiency tracker."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")
CATEGORIES = ["Office", "Dev", "Finance", "Design", "Ops"]
MANIFEST_CASES = []


def write_case(cid, tag, lines, description, timeout_ms=2000):
    """Persist one input file and register its manifest entry."""
    name = cid + ".in"
    path = os.path.join(CASES_DIR, name)
    text = "\n".join(lines)
    if len(lines) > 0:
        text += "\n"
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)
    MANIFEST_CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


def seeds():
    return [
        "ADD t1 Draft_report Office 8 90",
        "ADD t2 Review_budget Finance 5 45",
        "ADD t3 Ship_release Dev 12 240",
        "ADD t4 Fix_layout Design 3 30",
        "ADD t5 Sync_vendors Ops 9 75",
    ]


def case_smoke():
    write_case("01_smoke_basic", "smoke", [
        "ADD t1 Draft_report Office 8 90",
        "ADD t2 Review_budget Finance 5 45",
        "LIST * *",
        "STATS",
        "RANK 2",
    ], "Two tasks plus listing, stats and a two-item ranking.")

    write_case("02_smoke_workflow", "smoke", [
        "ADD a Plan_launch Office 12 240",
        "LOG a 120",
        "DONE a 11",
        "RANK 1",
        "STATS",
        "PLAN 12 300",
    ], "Full create/log/finish/rank/report/schedule workflow.")


def case_functional():
    lines = seeds()
    lines += [
        "LOG t1 60",
        "LOG t4 20",
        "DONE t2 5",
        "DONE t3 15",
        "LIST * *",
        "LIST Office *",
        "LIST * DONE",
    ]
    write_case("03_func_add_log_done", "functional", lines,
               "Mutating transitions plus category and status filters.")

    lines = seeds() + [
        "LOG t1 30", "LOG t5 75", "DONE t2 4",
        "LIST * ACTIVE", "LIST Ops *", "LIST Missing *",
        "LIST * OPEN", "LIST * *",
    ]
    write_case("04_func_filter_list", "functional", lines,
               "Wildcard filters, empty result sets and listing order.")

    lines = [
        "ADD s1 Alpha Office 7 100",
        "ADD s2 Bravo Office 7 100",
        "ADD s3 Charlie Office 7 100",
        "LOG s1 50",
        "LOG s2 50",
        "LOG s3 200",
        "DONE s1 7",
        "DONE s2 9",
        "RANK 5",
        "RANK 2",
        "LIST * *",
    ]
    write_case("05_func_ranking_ties", "functional", lines,
               "Score ties broken by ascending id plus exact late penalty.")

    lines = [
        "ADD u1 Gather_data Office 4 80",
        "ADD u2 Build_chart Office 6 120",
        "LOG u1 40",
        "DONE u2 6",
        "DEL u1",
        "LIST * *",
        "UNDO",
        "LIST * *",
        "UNDO",
        "LIST * *",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST * *",
    ]
    write_case("06_func_undo_rollback", "functional", lines,
               "Three-step snapshot rollback back to a half-built store.")

    lines = [
        "ADD m1 Task_one Office 10 50",
        "ADD m2 Task_two Office 10 100",
        "ADD m3 Task_three Office 10 150",
        "LOG m1 25",
        "LOG m2 100",
        "LOG m3 300",
        "DONE m3 10",
        "STATS",
        "RANK 3",
    ]
    write_case("07_func_stats_aggregate", "functional", lines,
               "Odd-sized aggregate with integer mean and median scores.")

    lines = [
        "ADD p1 Early_one Office 2 30",
        "ADD p2 Early_two Dev 2 45",
        "ADD p3 Late_three Design 9 60",
        "ADD p4 Early_four Ops 2 30",
        "LOG p1 15",
        "DONE p4 2",
        "PLAN 2 80",
        "PLAN 2 200",
        "PLAN 9 110",
        "PLAN 9 0",
    ]
    write_case("08_func_plan_schedule", "functional", lines,
               "Greedy scheduling with budget skips and finished-task exclusion.")

    lines = [
        "ADD d1 First Ops 1 10",
        "ADD d2 Second Ops 2 20",
        "ADD d3 Third Ops 3 30",
        "LOG d1 5",
        "DEL d2",
        "LIST * *",
        "ADD d2 Second_again Ops 2 25",
        "LOG d2 10",
        "LOG d3 10",
        "LIST Ops *",
        "RANK 3",
    ]
    write_case("09_func_delete_reindex", "functional", lines,
               "Delete then reinsert the same id and verify index repair.")

    lines = [
        "ADD c1 Cross_state Office 5 60",
        "LOG c1 20",
        "LOG c1 25",
        "ADD c2 Other_state Dev 7 40",
        "DONE c1 6",
        "STATS",
        "UNDO",
        "STATS",
        "DEL c2",
        "RANK 4",
        "UNDO",
        "RANK 4",
        "PLAN 7 100",
        "UNDO",
        "PLAN 7 100",
    ]
    write_case("10_func_cross_command_state", "functional", lines,
               "Interleaved stats, delete, rank and plan across undo steps.")


def case_boundary():
    write_case("11_edge_empty", "boundary", ["", "   ", "\t", "", "  "],
               "Whitespace-only stdin produces no output and exit 0.")

    lines = [
        "ADD b1 Exact_day Office 5 100",
        "ADD b2 One_minute Office 0 1",
        "ADD b3 Clamp_high Dev 3 1000",
        "DONE b1 5",
        "LOG b2 1",
        "LOG b3 100",
        "LIST * *",
        "PLAN 5 100",
        "PLAN 5 99",
        "STATS",
    ]
    write_case("12_edge_thresholds", "boundary", lines,
               "done_day == deadline, spent == estimate and exact budget boundaries.")

    lines = [
        "ADD z1 Zero_deadline Office 0 10",
        "ADD z2 Neg_deadline Office -1 10",
        "ADD z3 Zero_estimate Office 3 0",
        "LOG z1 0",
        "LOG z1 -7",
        "RANK 0",
        "PLAN -1 40",
        "PLAN 0 0",
        "PLAN 0 9",
        "STATS",
        "LIST * *",
    ]
    write_case("13_edge_zero_neg_extremes", "boundary", lines,
               "Zero and negative arguments rejected while zero-budget plans run.")

    lines = [
        "ADD solo Only_task Office 4 40",
        "LIST * *",
        "RANK 9",
        "STATS",
        "ADD solo Duplicate Office 4 40",
        "PLAN 4 40",
        "PLAN 4 39",
        "ADD twin1 Twin Office 4 20",
        "ADD twin2 Twin Office 4 20",
        "PLAN 4 40",
        "RANK 3",
    ]
    write_case("14_edge_single_and_ties", "boundary", lines,
               "Single task, duplicate id, and tied plan/rank candidates.")


def case_control_flow():
    lines = [
        "",
        "ADD q1 Fast_path Office 2 20",
        "",
        "LOG q1 10",
        "QUIT",
        "ADD q2 Never_runs Office 2 20",
        "STATS",
    ]
    write_case("15_cf_early_exits", "control_flow", lines,
               "Blank lines skipped and QUIT short-circuits trailing commands.")

    lines = [
        "ADD w1 Skip_me Office 1 90",
        "ADD w2 Fit_first Office 1 30",
        "ADD w3 Skip_too Office 1 70",
        "ADD w4 Fit_last Office 1 40",
        "LOG w2 10",
        "DONE w3 2",
        "PLAN 1 70",
        "PLAN 1 100",
        "LIST * *",
        "RANK 4",
    ]
    write_case("16_cf_loop_continue_break", "control_flow", lines,
               "Greedy loop skips oversized candidates then continues filling.")


def case_errors():
    lines = [
        "ADD",
        "ADD e1 Only_three Office 3",
        "ADD e2 Bad_day Office 3x 30",
        "ADD e3 Bad_estimate Office 3 -5",
        "ADD e4 Huge_day Office 2000000000 30",
        "ADD e5 Ok_task Office 3 30",
        "LOG e5",
        "LOG e5 0",
        "LOG missing 20",
        "DONE e5",
        "DONE missing 2",
        "DEL",
        "DEL missing",
        "LIST *",
        "LIST * BROKEN",
        "LIST bad!token *",
        "RANK",
        "RANK abc",
        "RANK -2",
        "STATS extra",
        "PLAN 3",
        "PLAN 3 abc",
        "NOPE foo",
        "LIST * *",
        "STATS",
    ]
    write_case("17_err_syntax_args", "error_handling", lines,
               "Syntax and argument errors for every verb, followed by recovery.")

    lines = [
        "UNDO",
        "ADD r1 Recover Office 3 40",
        "ADD r1 Duplicate Office 3 40",
        "LOG r1 20",
        "DONE r1 2",
        "LOG r1 30",
        "DONE r1 4",
        "RANK 1",
        "DEL r1",
        "DEL r1",
        "UNDO",
        "RANK 1",
        "STATS",
        "PLAN 4 60",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "ADD r2 Fresh_start Dev 5 50",
        "DONE r2 5",
        "LIST * DONE",
    ]
    write_case("18_err_domain_recovery", "error_handling", lines,
               "Domain errors (dup, noent, state) interleaved with recovery.")


def case_stress():
    rng = random.Random(2026)
    lines = []
    ids = []
    for i in range(140):
        tid = "s{:03d}".format(i)
        ids.append(tid)
        lines.append("ADD {} Task_{} {} {} {}".format(
            tid, i, CATEGORIES[i % 5], i % 30, 10 + (i % 90)))
    for i in range(180):
        tid = ids[rng.randrange(len(ids))]
        lines.append("LOG {} {}".format(tid, 5 + (i % 40)))
    for i in range(80):
        tid = ids[rng.randrange(len(ids))]
        lines.append("DONE {} {}".format(tid, (i * 3) % 40))
    for i in range(50):
        cat = CATEGORIES[i % 5] if i % 3 else "*"
        status = ["*", "OPEN", "ACTIVE", "DONE"][i % 4]
        lines.append("LIST {} {}".format(cat, status))
    for i in range(40):
        lines.append("RANK {}".format(1 + (i % 12)))
    for i in range(40):
        lines.append("STATS")
    for i in range(40):
        lines.append("PLAN {} {}".format(i % 30, (i * 7) % 400))
    for i in range(20):
        lines.append("DEL " + ids[(i * 11) % len(ids)])
        lines.append("UNDO")
    lines.append("QUIT")
    write_case("19_stress_scale", "stress", lines,
               "650 deterministic commands over 140 tasks and every query.",
               timeout_ms=4000)

    churn_rng = random.Random(777)
    lines = []
    live = []
    for step in range(70):
        tid = "c{:03d}".format(step)
        action = step % 7
        if action == 0 or action == 1:
            if len(live) < 50:
                lines.append("ADD {} Churn_{} {} {} {}".format(
                    tid, step, CATEGORIES[step % 5],
                    step % 20, 15 + (step % 60)))
                live.append(tid)
        elif action == 2 or action == 3:
            if len(live) > 0:
                victim = live[churn_rng.randrange(len(live))]
                lines.append("LOG {} {}".format(victim, 3 + (step % 25)))
        elif action == 4:
            if len(live) > 0:
                victim = live[churn_rng.randrange(len(live))]
                lines.append("DONE {} {}".format(victim, (step * 2) % 25))
        elif action == 5:
            if len(live) > 1:
                victim = live.pop(churn_rng.randrange(len(live)))
                lines.append("DEL " + victim)
            lines.append("UNDO")
        else:
            lines.append("RANK {}".format(1 + step % 8))
            lines.append("LIST * *")
    lines.append("STATS")
    lines.append("QUIT")
    write_case("20_stress_adversarial_churn", "stress", lines,
               "Interleaved add/log/done/del/undo with query probes.",
               timeout_ms=4000)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    case_smoke()
    case_functional()
    case_boundary()
    case_control_flow()
    case_errors()
    case_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p228_office_task_efficiency_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST_CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(MANIFEST_CASES)))


if __name__ == "__main__":
    main()
