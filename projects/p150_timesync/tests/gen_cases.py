#!/usr/bin/env python3
"""Deterministic generator for the TimeSync semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p150_timesync"
ENTRIES = []


def emit(cid, tag, desc, lines):
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines) + "\n"
    os.makedirs(CASES, exist_ok=True)
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def basic():
    emit("01_smoke_basic", "smoke", "Add three drafts, list the day, print stats and rank two.", [
        "ADD 1 5 540 60 Morning Standup",
        "ADD 2 2 600 45 Inbox Triage",
        "ADD 3 4 660 90 Deep Work Block",
        "LIST 0 1440",
        "TOP 2",
        "STATS",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "Create, reschedule, search, undo and delete a task.", [
        "ADD 10 3 480 120 Sprint Planning",
        "UPD 10 4 500 60",
        "FIND plan",
        "UNDO",
        "LIST 0 1440",
        "DEL 10",
        "UNDO",
        "STATS",
        "QUIT",
    ])


def functional():
    emit("03_func_add_list", "functional", "Tie-breaking on start, priority and identifier in LIST.", [
        "ADD 5 2 120 30 Alpha",
        "ADD 3 4 120 30 Beta",
        "ADD 4 2 120 30 Gamma",
        "ADD 1 1 0 15 Early",
        "ADD 2 5 1435 5 Tail",
        "LIST 0 1439",
        "LIST 120 120",
        "LIST 121 1439",
        "LIST 500 400",
        "TOP 3",
        "STATS",
    ])
    emit("04_func_update_slot", "functional", "Repeated slot rewrites, one undo chain and error recovery.", [
        "ADD 1 2 0 30 Base Draft",
        "UPD 1 4 100 45",
        "UPD 1 5 100 45",
        "UPD 2 4 0 60",
        "UPD 1 4 1430 60",
        "FIND base",
        "LIST 0 1440",
        "UNDO",
        "LIST 0 1440",
        "UNDO",
        "LIST 0 1440",
        "STATS",
    ])
    emit("05_func_delete_recovery", "functional", "Delete, duplicate delete, re-add and restore through undo.", [
        "ADD 1 3 0 20 Keep",
        "ADD 2 3 40 20 Drop Me",
        "DEL 2",
        "DEL 2",
        "ADD 2 5 40 20 Drop Me Again",
        "UNDO",
        "UNDO",
        "FIND drop",
        "DEL 1",
        "UNDO",
        "STATS",
    ])
    emit("06_func_undo_chain", "functional", "Four-step undo chain then exhaustion of the stack.", [
        "ADD 1 1 0 10 Alpha",
        "ADD 2 2 20 10 Beta",
        "UPD 1 5 30 20",
        "DEL 2",
        "LIST 0 1440",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST 0 1440",
        "STATS",
        "ADD 3 2 60 10 Recovered",
        "LIST 0 1440",
    ])
    emit("07_func_top_ties", "functional", "TOP ranking with shared priorities and saturating k.", [
        "ADD 6 5 30 15 Late Key",
        "ADD 2 5 10 15 Mid Key",
        "ADD 9 4 0 15 Lower Priority",
        "ADD 3 5 10 20 Same Start Longer",
        "TOP 2",
        "TOP 10",
        "TOP 0",
        "LIST 0 1440",
        "STATS",
    ])
    emit("08_func_plan_window", "functional", "Weighted interval planning, window containment and ties.", [
        "ADD 1 5 0 60 Alpha Block",
        "ADD 2 3 30 30 Mid Overlap",
        "ADD 3 4 120 60 Beta Block",
        "ADD 4 2 240 30 Outside",
        "ADD 5 4 120 30 Beta Short",
        "PLAN 0 180",
        "PLAN 100 200",
        "PLAN 180 240",
        "PLAN 0 1440",
        "STATS",
    ])
    emit("09_func_stats_report", "functional", "Integer mean, median, utilisation and histogram.", [
        "ADD 1 0 0 5 S1",
        "ADD 2 1 0 10 S2",
        "ADD 3 2 0 15 S3",
        "ADD 4 3 0 20 S4",
        "ADD 5 4 0 25 S5",
        "ADD 6 5 0 30 S6",
        "STATS",
        "PLAN 0 30",
        "TOP 6",
        "DEL 3",
        "STATS",
    ])
    emit("10_func_find_keyword", "functional", "Case-insensitive substring and multi-word search.", [
        "ADD 1 4 0 30 Weekly Review",
        "ADD 2 2 30 30 weekly sync",
        "ADD 3 4 60 45 REVIEW backlog",
        "ADD 4 5 120 30 Deep Work",
        "FIND review",
        "FIND REVIEW",
        "FIND weekly",
        "FIND deep work",
        "FIND zzz",
        "FIND",
        "LIST 0 200",
    ])
    emit("21_func_conflict_matrix", "functional", "Overlapping drafts, conflicted metric and replanning.", [
        "ADD 1 4 0 60 Alpha",
        "ADD 2 3 30 60 Beta",
        "ADD 3 4 90 30 Gamma",
        "ADD 4 0 110 10 Delta",
        "STATS",
        "LIST 0 1440",
        "PLAN 0 1440",
        "PLAN 90 120",
        "UPD 4 5 130 10",
        "PLAN 0 1440",
        "STATS",
    ])
    emit("22_func_plan_tiebreak", "functional", "Plan ties resolved by duration, count and identifier.", [
        "ADD 7 4 0 30 First Twin",
        "ADD 2 4 0 30 Second Twin",
        "ADD 8 2 30 30 Filler Low",
        "ADD 9 2 30 30 Filler Low Two",
        "PLAN 0 30",
        "PLAN 0 60",
        "PLAN 30 60",
        "TOP 4",
        "STATS",
    ])


def boundary():
    emit("11_edge_empty", "boundary", "Whitespace-only input produces no output.", "   \n\t\n\n  \n")
    emit("12_edge_thresholds", "boundary", "Exact slot boundaries, maximum duration and priority edges.", [
        "ADD 1 0 0 480 Zero Prio Long Block",
        "ADD 2 5 0 5 Top Prio Nibble",
        "ADD 3 5 1435 5 Tail Slot",
        "ADD 4 3 960 480 Evening Block",
        "ADD 5 5 0 481 Too Long",
        "ADD 6 5 1436 5 Past Tail",
        "ADD 7 5 0 10 Not Multiple",
        "ADD 8 5 0 500 Over Max",
        "ADD 9 5 5 5 Fine Nibble",
        "LIST 0 1440",
        "PLAN 0 1440",
        "STATS",
        "QUIT",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero, negative, leading-zero and oversized identifiers.", [
        "ADD 0 3 0 30 Zero Id",
        "ADD -4 3 0 30 Negative Id",
        "ADD 2000000000 3 0 30 Oversized Id",
        "ADD 7 6 0 30 Prio Six",
        "ADD 7 -1 0 30 Negative Prio",
        "ADD 7 3 -5 30 Negative Start",
        "ADD 7 3 0 0 Zero Duration",
        "ADD 7 3 0 -5 Negative Duration",
        "ADD 007 3 0 30 Leading Zero",
        "ADD 8 3 1431 10 Past Day",
        "ADD 8 3 1430 10 Day Tail",
        "STATS",
        "DEL 007",
        "UPD -1 3 0 30",
        "UPD 8 3 0 0",
        "LIST -10 10",
        "PLAN 0 5000",
        "UNDO",
        "QUIT",
    ])
    emit("14_edge_single_and_ties", "boundary", "Single-slot ranking and shortest-duration plan tie.", [
        "ADD 5 3 0 30 Alpha Draft",
        "ADD 9 3 0 15 Beta Draft",
        "ADD 2 3 0 60 Gamma Draft",
        "TOP 1",
        "PLAN 0 60",
        "PLAN 0 30",
        "TOP 5",
        "STATS",
        "QUIT",
    ])
    capacity = ["ADD %d %d %d 5 Task-%d" % (i, i % 6, (i - 1) * 5, i) for i in range(1, 121)]
    capacity.extend([
        "ADD 121 1 0 5 Overflow",
        "DEL 60",
        "ADD 121 1 0 5 Refill",
        "STATS",
        "UNDO",
        "UNDO",
        "LIST 0 20",
        "QUIT",
    ])
    emit("23_edge_capacity", "boundary", "Capacity limit of 120 drafts, free slot reuse and undo.", capacity)


def control_flow():
    emit("15_cf_early_exits", "control_flow", "QUIT terminates before trailing junk and blanks are skipped.", [
        "",
        "   ",
        "ADD 1 3 0 30 Alpha",
        "   ",
        "STATS",
        "QUIT",
        "ADD 99 1 0 5 Ignored",
        "LIST 0 1440",
        "BOGUS",
        "",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Guard clauses, repeated undo and recovery commands.", [
        "ADD 1 2 0 10 First",
        "ADD 2 2 10 10 Second",
        "ADD 1 2 20 10 Duplicate",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "ADD 3 1 40 10 Third",
        "LIST 0 100",
        "UNDO",
        "DEL 2",
        "DEL 2",
        "UNDO",
        "UNDO",
        "STATS",
    ])


def errors():
    emit("17_err_syntax_args", "error_handling", "Bad commands, arity and types followed by recovery.", [
        "add 1 2 0 5 low",
        "ADD",
        "ADD 1 2 0",
        "ADD 1 2 0 5",
        "ADD 1 two 0 5 Title",
        "TOP",
        "TOP 0",
        "TOP -2",
        "TOP x",
        "LIST 5",
        "LIST 5 1",
        "LIST a b",
        "PLAN 0 1441",
        "PLAN 0",
        "STATS 1",
        "FIND",
        "DEL",
        "DEL 1.5",
        "DEL 999",
        "UPD 1 2 0 5 extra",
        "UNDO 1",
        "ADD 1 2 0 5 Valid",
        "LIST 0 10",
        "STATS",
    ])
    long_title = "T" * 65
    emit("18_err_domain_recovery", "error_handling", "Domain violations do not corrupt later valid work.", [
        "ADD 1 2 0 5 ok",
        "ADD 1 2 10 5 duplicate",
        "ADD 2 2 1438 5 too far",
        "ADD 2 2 0 0 zero length",
        "ADD 2 2 0 -5 negative",
        "ADD 2 7 0 5 prio out of band",
        "ADD 2 2 0 5 " + long_title,
        "ADD 2 2 0 5 Valid Title",
        "UNKNOWN 1 2",
        "DEL 2",
        "LIST 0 1440",
        "UNDO",
        "STATS",
    ])


def stress():
    rng = random.Random(2026)
    lines = []
    for i in range(1, 97):
        lines.append("ADD %d %d %d 15 Task-%d" % (i, i % 6, (i - 1) * 15, i))
    for step in range(420):
        tid = rng.randint(1, 96)
        kind = rng.randint(0, 4)
        if kind == 0:
            lines.append("DEL %d" % tid)
        elif kind == 1:
            lines.append("UPD %d %d %d 15" % (tid, rng.randint(0, 5), (tid - 1) * 15))
        elif kind == 2:
            lines.append("ADD %d %d %d 15 Task-%d" % (tid, rng.randint(0, 5), (tid - 1) * 15, tid))
        elif kind == 3:
            lines.append("TOP %d" % rng.randint(1, 5))
        else:
            lines.append("FIND task-%d" % (tid % 10))
        if step % 40 == 0:
            lines.append("LIST 0 90")
        if step % 60 == 0:
            lines.append("STATS")
        if step % 90 == 0:
            lines.append("UNDO")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", "Hundreds of interleaved CRUD, ranking and reporting operations.", lines)

    lines = []
    for i in range(1, 9):
        lines.append("ADD %d %d %d 10 Draft-%d" % (i, i % 6, (i - 1) * 10, i))
    for step in range(260):
        tid = (step % 8) + 1
        slot = (tid - 1) * 10
        lines.append("UPD %d %d %d 10" % (tid, (step * 3) % 6, slot))
        if step % 3 == 0:
            lines.append("DEL %d" % tid)
        if step % 4 == 0:
            lines.append("ADD %d %d %d 10 Draft-%d Again" % (tid, step % 6, slot, tid))
        if step % 5 == 0:
            lines.append("UNDO")
        if step % 13 == 0:
            lines.append("LIST 0 80")
        if step % 20 == 0:
            lines.append("TOP 3")
        if step % 26 == 0:
            lines.append("STATS")
    lines.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", "Adversarial churn mixing failures, deletes and rollbacks.", lines)


def main():
    basic()
    functional()
    boundary()
    control_flow()
    errors()
    stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    assert 20 <= len(ENTRIES) <= 24, len(ENTRIES)
    print("cases=%d" % len(ENTRIES))
    for entry in ENTRIES:
        with open(os.path.join(HERE, entry["in_file"]), encoding="utf-8") as fh:
            count = len([ln for ln in fh.read().splitlines() if ln.strip()])
        if entry["tag"] == "stress":
            assert 500 <= count <= 800, (entry["id"], count)
            print("%s commands=%d" % (entry["id"], count))


if __name__ == "__main__":
    main()
