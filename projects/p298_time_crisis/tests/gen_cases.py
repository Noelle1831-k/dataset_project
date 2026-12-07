"""Deterministic generator for the Time Crisis semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
TASK_ID = "p298_time_crisis"

TYPES = ["GRUNT", "HEAVY", "SNIPER", "BOSS"]


def add(rows, cid, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    rows.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "text": text,
    })


def build_basic(rows):
    add(rows, "01_smoke_basic", "smoke", "Minimal init, spawn, engage and query flow", [
        "INIT 100 30 20 RIFLE",
        "SPAWN E1 GRUNT 40 8",
        "STATS",
        "QUERY E1",
        "QUIT",
    ])
    add(rows, "02_smoke_workflow", "smoke", "End to end mission with cover and step", [
        "INIT 80 20 10 PISTOL",
        "SPAWN A1 GRUNT 40 5",
        "SPAWN A2 SNIPER 30 12",
        "ENGAGE A1",
        "ENGAGE A1",
        "COVER ON",
        "STEP 3",
        "STATS",
        "LIST",
    ])


def build_functional(rows):
    add(rows, "03_func_weapons", "functional", "Weapon power, ammo cost and reward tables", [
        "INIT 100 10 0 PISTOL",
        "SPAWN P1 HEAVY 100 5",
        "ENGAGE P1",
        "ENGAGE P1",
        "STATS",
        "INIT 100 10 0 RIFLE",
        "SPAWN R1 HEAVY 100 5",
        "ENGAGE R1",
        "STATS",
        "INIT 100 10 0 SHOTGUN",
        "SPAWN S1 HEAVY 100 5",
        "ENGAGE S1",
        "STATS",
    ])
    add(rows, "04_func_cover_step", "functional", "Cover mitigation, ammo regain and stance toggles", [
        "INIT 300 6 0 PISTOL",
        "SPAWN C1 GRUNT 200 10",
        "SPAWN C2 HEAVY 200 20",
        "COVER ON",
        "STEP 4",
        "ENGAGE C1",
        "ENGAGE C1",
        "STEP 3",
        "STATS",
        "COVER OFF",
        "STEP 2",
        "STATS",
        "COVER TOGGLE",
        "STEP 1",
        "STATS",
    ])
    add(rows, "05_func_undo_chain", "functional", "Stacked undo walking state backwards", [
        "INIT 100 20 10 RIFLE",
        "SPAWN U1 GRUNT 50 4",
        "ENGAGE U1",
        "STEP 5",
        "LIST",
        "UNDO",
        "LIST",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ])
    add(rows, "06_func_list_filters", "functional", "Listing modes and range predicates", [
        "INIT 200 50 50 SHOTGUN",
        "SPAWN L1 GRUNT 10 1",
        "SPAWN L2 SNIPER 40 9",
        "SPAWN L3 HEAVY 90 4",
        "SPAWN L4 GRUNT 70 6",
        "ENGAGE L1",
        "LIST",
        "LIST ALIVE",
        "LIST DEAD",
        "LIST TYPE GRUNT",
        "LIST HP 20 80",
        "LIST HP 0 5",
        "LIST TYPE NOPE",
    ])
    add(rows, "07_func_rank_ties", "functional", "Ranking tie-breaks by hp then id", [
        "INIT 100 50 0 RIFLE",
        "SPAWN T3 GRUNT 50 10",
        "SPAWN T1 GRUNT 80 10",
        "SPAWN T2 GRUNT 30 10",
        "SPAWN H1 HEAVY 30 10",
        "SPAWN B1 BOSS 500 40",
        "RANK 10",
        "RANK 3",
        "RANK 0",
    ])
    add(rows, "08_func_stats_aggregate", "functional", "Integer mean, lower median and threat sums", [
        "INIT 400 100 0 PISTOL",
        "SPAWN S1 GRUNT 10 1",
        "SPAWN S2 GRUNT 20 2",
        "SPAWN S3 GRUNT 30 3",
        "SPAWN S4 GRUNT 41 4",
        "SPAWN S5 GRUNT 5 5",
        "ENGAGE S5",
        "STATS",
        "RANK 9",
        "LIST DEAD",
    ])
    add(rows, "09_func_kill_chain", "functional", "Kill rewards plus partial damage score", [
        "INIT 300 60 0 SHOTGUN",
        "SPAWN K1 GRUNT 50 2",
        "SPAWN K2 SNIPER 70 3",
        "SPAWN K3 BOSS 130 8",
        "ENGAGE K1",
        "ENGAGE K2",
        "ENGAGE K2",
        "ENGAGE K3",
        "ENGAGE K3",
        "ENGAGE K3",
        "STATS",
        "RANK 5",
        "QUERY K3",
    ])
    add(rows, "10_func_query_state", "functional", "Query before and after death plus spawn ticks", [
        "INIT 50 10 0 PISTOL",
        "SPAWN Q1 GRUNT 30 3",
        "ENGAGE Q1",
        "ENGAGE Q1",
        "QUERY Q1",
        "QUERY Q2",
        "STEP 2",
        "QUERY Q1",
        "LIST",
    ])
    add(rows, "11_func_armor_absorb", "functional", "Armor absorbs damage before hp, cover scaling", [
        "INIT 100 10 12 PISTOL",
        "SPAWN A1 HEAVY 90 5",
        "SPAWN A2 GRUNT 60 7",
        "STEP 1",
        "STATS",
        "STEP 2",
        "STATS",
        "COVER ON",
        "STEP 5",
        "STATS",
    ])


def build_boundary(rows):
    add(rows, "12_edge_empty", "boundary", "Empty and whitespace-only input", [
        "",
        "   ",
        "\t",
        "",
    ])
    add(rows, "13_edge_thresholds", "boundary", "Exact lower and upper bounds and clamped rank", [
        "INIT 1 1 0 PISTOL",
        "SPAWN E1 GRUNT 9999 0",
        "STEP 1",
        "RANK 64",
        "SPAWN E2 GRUNT 1 999",
        "STEP 50",
        "STATS",
    ])
    add(rows, "14_edge_zero_neg_extremes", "boundary", "Zero, negative, signed and overflow tokens", [
        "INIT +100 -5 0 RIFLE",
        "INIT 100 10 -1 RIFLE",
        "INIT 100 10 0 RIFLE",
        "SPAWN Z1 GRUNT 0 5",
        "SPAWN Z2 GRUNT 100 5",
        "SPAWN Z1 GRUNT 50 -3",
        "SPAWN Z3 GRUNT 50 +7",
        "SPAWN Z4 GRUNT 999999999999 5",
        "SPAWN Z5 GRUNT 50 1000",
        "STEP -1",
        "STEP +2",
        "RANK -3",
        "LIST HP -5 20",
        "STATS",
    ])
    add(rows, "15_edge_single_and_ties", "boundary", "Single enemy table, one-slot rank and undo", [
        "INIT 20 10 0 PISTOL",
        "SPAWN ONE GRUNT 20 1",
        "QUERY ONE",
        "RANK 1",
        "ENGAGE ONE",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ])


def build_control(rows):
    add(rows, "16_cf_early_exits", "control_flow", "Unknown command, quit early exit, post-quit silence", [
        "BOGUS",
        "STATS",
        "INIT 10 10 0 PISTOL",
        "SPAWN X1 GRUNT 20 2",
        "quit",
        "STATS",
    ])
    add(rows, "17_cf_loop_continue_break", "control_flow", "Step loop breaks on death and rank clamps", [
        "INIT 5 10 0 PISTOL",
        "SPAWN D1 HEAVY 500 100",
        "STEP 50",
        "STATS",
        "STEP 1",
        "UNDO",
        "STEP 1",
        "STATS",
        "COVER MAYBE",
        "COVER TOGGLE",
        "STEP 1",
        "STATS",
    ])


def build_errors(rows):
    add(rows, "18_err_syntax_args", "error_handling", "Malformed arity, types, ids and enum tokens", [
        "INIT 100 10 0 RIFLE",
        "INIT",
        "INIT 1 2",
        "INIT a b c d",
        "INIT 100 10 0 NOPE",
        "SPAWN",
        "SPAWN E1",
        "SPAWN E1 GRUNT x 5",
        "SPAWN E1 GRUNT 50",
        "SPAWN bad$id GRUNT 5 5",
        "SPAWN E1 GRUNT 5 5",
        "SPAWN E1 GRUNT 5 5",
        "ENGAGE",
        "ENGAGE E1 extra",
        "STEP",
        "STEP 1 2",
        "COVER MAYBE",
        "RANK",
        "RANK 1 2",
        "LIST BOGUS",
        "LIST HP 1",
        "QUERY",
        "QUERY NOPE",
        "UNDO 1",
        "STATS",
    ])
    add(rows, "19_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "INIT 30 3 0 PISTOL",
        "SPAWN D0 HEAVY 900 1",
        "ENGAGE D0",
        "ENGAGE D0",
        "ENGAGE D0",
        "ENGAGE D0",
        "SPAWN D1 GRUNT 20 4",
        "ENGAGE D1",
        "ENGAGE D1",
        "ENGAGE NOPE",
        "STEP 2",
        "STATS",
        "SPAWN D2 GRUNT 10 100",
        "STEP 5",
        "STATS",
        "ENGAGE D2",
        "UNDO",
        "STATS",
    ])


def build_stress(rows):
    lines = ["INIT 1000 900 300 SHOTGUN"]
    for i in range(48):
        etype = TYPES[i % 4]
        hp = 20 + (i * 7) % 50
        threat = (i * 3) % 25
        lines.append("SPAWN S%02d %s %d %d" % (i, etype, hp, threat))
    for i in range(40):
        lines.append("ENGAGE S%02d" % i)
        lines.append("ENGAGE S%02d" % i)
        if i % 4 == 0:
            lines.append("ENGAGE S%02d" % i)
    for i in range(260):
        lines.append("STEP 1")
        if i % 4 == 0:
            lines.append("COVER TOGGLE")
        if i % 9 == 0:
            lines.append("RANK 4")
        if i % 13 == 0:
            lines.append("STATS")
        if i % 17 == 0:
            lines.append("UNDO")
        if i % 19 == 0:
            lines.append("LIST ALIVE")
    lines.append("LIST")
    lines.append("STATS")
    lines.append("RANK 10")
    add(rows, "20_stress_scale", "stress", "Large deterministic command stream with churn", lines)

    rng = random.Random(2026)
    churn = ["INIT 500 400 100 RIFLE"]
    for i in range(96):
        eid = "C%02d" % (i % 12)
        etype = TYPES[(i + 1) % 4]
        hp = 20 + rng.randrange(0, 80)
        threat = rng.randrange(0, 40)
        churn.append("SPAWN %s %s %d %d" % (eid, etype, hp, threat))
        churn.append("ENGAGE %s" % eid)
        if i % 2 == 0:
            churn.append("STEP 1")
        if i % 3 == 0:
            churn.append("COVER TOGGLE")
        if i % 4 == 0:
            churn.append("UNDO")
        if i % 5 == 0:
            churn.append("DESPAWN %s" % eid)
        if i % 6 == 0:
            churn.append("QUERY %s" % eid)
        if i % 7 == 0:
            churn.append("RANK 3")
        if i % 8 == 0:
            churn.append("LIST DEAD")
        if i % 11 == 0:
            churn.append("STATS")
    add(rows, "21_stress_adversarial_churn", "stress", "Interleaved spawn, engage, despawn, undo, query", churn)


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    rows = []
    build_basic(rows)
    build_functional(rows)
    build_boundary(rows)
    build_control(rows)
    build_errors(rows)
    build_stress(rows)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for row in rows:
        in_name = "cases/%s.in" % row["id"]
        out_name = "cases/%s.out" % row["id"]
        path = os.path.join(BASE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(row["text"])
        manifest["cases"].append({
            "id": row["id"],
            "tag": row["tag"],
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": row["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(rows))


if __name__ == "__main__":
    main()
