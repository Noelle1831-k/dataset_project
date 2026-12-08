#!/usr/bin/env python3
"""Deterministic Pixel Warrior case generator (fixed seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description):
    """Write one .in file and queue its manifest entry."""
    with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_cases():
    add("01_smoke_basic", "smoke", [
        "INIT weapon=sword level=1",
        "ENGAGE id=1 power=12",
        "ENGAGE id=2 power=5",
        "REPORT",
        "EXIT",
    ], "init, two light strikes, report, exit")
    add("02_smoke_workflow", "smoke", [
        "INIT weapon=axe level=2",
        "ENGAGE id=1 power=40",
        "ENGAGE id=2 power=30",
        "FILTER status=alive sort=hp limit=4",
        "UPGRADE stat=atk",
        "REPORT",
        "EXIT",
    ], "init plus fight, filter, upgrade and report workflow")
    add("03_func_init_variants", "functional", [
        "INIT weapon=spear level=0",
        "REPORT",
        "INIT weapon=axe level=5",
        "FILTER limit=2",
        "INIT weapon=sword level=3",
        "REPORT",
        "EXIT",
    ], "three INIT variants reseeding the wave")
    add("04_func_engage_kill", "functional", [
        "INIT weapon=axe level=1",
        "ENGAGE id=1 power=47",
        "ENGAGE id=1 power=1",
        "ENGAGE id=2 power=48",
        "ENGAGE id=2 power=20",
        "REPORT",
        "EXIT",
    ], "exact-kill arithmetic and dead-enemy guard")
    add("05_func_upgrade_chain", "functional", [
        "INIT weapon=axe level=4",
        "ENGAGE id=1 power=999",
        "UPGRADE stat=atk",
        "UPGRADE stat=atk",
        "UPGRADE stat=atk",
        "UPGRADE stat=atk",
        "UPGRADE stat=atk",
        "ENGAGE id=3 power=60",
        "UPGRADE stat=def",
        "ENGAGE id=3 power=60",
        "UPGRADE stat=spd",
        "REPORT",
        "EXIT",
    ], "repeated stat purchases change later damage")
    add("06_func_rollback_single", "functional", [
        "INIT weapon=spear level=1",
        "ENGAGE id=3 power=20",
        "ROLLBACK steps=1",
        "FILTER status=all sort=id limit=3",
        "ENGAGE id=3 power=20",
        "REPORT",
        "EXIT",
    ], "one-step undo restores the struck enemy")
    add("07_func_rollback_chain", "functional", [
        "INIT weapon=sword level=2",
        "ENGAGE id=1 power=60",
        "UPGRADE stat=def",
        "ENGAGE id=2 power=60",
        "ROLLBACK steps=2",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "EXIT",
    ], "chained rollback across engage and upgrade")
    add("08_func_filter_sort", "functional", [
        "INIT weapon=axe level=2",
        "ENGAGE id=4 power=60",
        "ENGAGE id=7 power=30",
        "ENGAGE id=2 power=999",
        "FILTER status=alive sort=hp limit=5",
        "FILTER status=dead sort=dmg",
        "FILTER min_hp=70 sort=name",
        "FILTER sort=id limit=3",
    ], "filter predicates and every sort mode")
    add("09_func_report_leaderboard", "functional", [
        "INIT weapon=sword level=3",
        "ENGAGE id=1 power=30",
        "ENGAGE id=2 power=70",
        "ENGAGE id=3 power=110",
        "REPORT",
        "ENGAGE id=5 power=200",
        "REPORT",
        "EXIT",
    ], "leaderboard ranking after uneven damage")
    add("10_func_cross_state", "functional", [
        "INIT weapon=spear level=1",
        "ENGAGE id=1 power=80",
        "UPGRADE stat=atk",
        "ENGAGE id=2 power=30",
        "ROLLBACK steps=1",
        "FILTER status=alive sort=dmg limit=3",
        "INIT weapon=axe level=2",
        "ENGAGE id=1 power=55",
        "REPORT",
        "EXIT",
    ], "upgrade, undo then full re-init")
    add("11_edge_empty", "boundary", [
        "",
        "",
        "REPORT",
        "FILTER",
        "ROLLBACK steps=1",
        "UPGRADE stat=atk",
        "",
        "EXIT",
    ], "queries before INIT and blank-line skipping")
    add("12_edge_thresholds", "boundary", [
        "INIT weapon=sword level=1",
        "ENGAGE id=1 power=49",
        "FILTER status=alive min_hp=1 sort=id",
        "FILTER status=alive min_hp=2 sort=id",
        "ENGAGE id=1 power=1",
        "FILTER status=dead",
        "UPGRADE stat=atk",
        "ENGAGE id=2 power=1",
        "EXIT",
    ], "one-hp survivor, min_hp boundary, exact kill")
    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT weapon=sword level=0",
        "ENGAGE id=1 power=0",
        "ENGAGE id=1 power=-5",
        "ENGAGE id=1 power=1000",
        "ENGAGE id=1 power=+5",
        "ENGAGE id=0 power=5",
        "ENGAGE id=65 power=5",
        "ROLLBACK steps=0",
        "ROLLBACK steps=64",
        "FILTER limit=0",
        "FILTER min_hp=-1",
        "FILTER min_hp=10001",
        "INIT weapon=axe level=-1",
        "INIT weapon=axe level=6",
        "UPGRADE stat=x",
        "REPORT",
        "EXIT",
    ], "zero, negative, capped and extreme numeric arguments")
    add("14_edge_single_and_ties", "boundary", [
        "INIT weapon=spear level=3",
        "ENGAGE id=12 power=999",
        "FILTER status=dead sort=name",
        "FILTER status=alive sort=name limit=10",
        "FILTER sort=hp limit=1",
        "FILTER sort=dmg limit=2",
        "REPORT",
        "EXIT",
    ], "even-sample medians and name tie-breaks")
    add("15_cf_early_exits", "control_flow", [
        "INIT weapon=sword level=1",
        "ENGAGE id=1 power=30",
        "EXIT",
        "REPORT",
        "ENGAGE id=1 power=99",
    ], "EXIT short-circuits all remaining input")
    add("16_cf_loop_continue_break", "control_flow", [
        "",
        "FILTER",
        "REPORT",
        "INIT weapon=axe level=1",
        "ENGAGE id=1 power=20",
        "",
        "ENGAGE id=1 power=20",
        "ROLLBACK steps=1",
        "ENGAGE id=1 power=100",
        "FILTER status=alive limit=2",
        "HALT",
        "REPORT",
        "QUIT",
    ], "guard clauses, blank skips, unknown command, QUIT")
    add("17_err_syntax_args", "error_handling", [
        "INIT weapon=",
        "ENGAGE id=1 power=50 junk=1",
        "=5",
        "ENGAGE id=1 power",
        "INIT weapon=sword level=1",
        "ENGAGE id=1 power=50",
        "HACK",
        "ENGAGE id=1",
        "EXIT",
    ], "malformed tokens and bad argument sets then recovery")
    add("18_err_domain_recovery", "error_handling", [
        "ENGAGE id=1 power=50",
        "INIT weapon=wand level=1",
        "INIT weapon=axe level=9",
        "INIT weapon=axe level=1",
        "ENGAGE id=99 power=50",
        "ENGAGE id=1 power=0",
        "UPGRADE stat=atk",
        "ENGAGE id=1 power=999",
        "ENGAGE id=1 power=5",
        "ROLLBACK steps=9",
        "ENGAGE id=2 power=100",
        "UPGRADE stat=atk",
        "REPORT",
        "EXIT",
    ], "domain rejections followed by clean recovery")
    stress_scale()
    stress_churn()


def stress_scale():
    lines = ["INIT weapon=axe level=2"]
    for _ in range(560):
        roll = RNG.randint(0, 9)
        if roll < 5:
            lines.append("ENGAGE id=%d power=%d" % (RNG.randint(1, 12), RNG.randint(1, 999)))
        elif roll < 7:
            lines.append("UPGRADE stat=%s" % RNG.choice(("atk", "def", "spd")))
        elif roll < 8:
            lines.append("FILTER status=%s sort=%s limit=%d"
                         % (RNG.choice(("alive", "dead", "all")),
                            RNG.choice(("id", "hp", "name", "dmg")),
                            RNG.randint(1, 16)))
        elif roll < 9:
            lines.append("ROLLBACK steps=%d" % RNG.randint(1, 6))
        else:
            lines.append("REPORT")
    lines.append("REPORT")
    lines.append("EXIT")
    add("19_stress_scale", "stress", lines, "563-command mixed-scale run")


def stress_churn():
    lines = ["INIT weapon=sword level=3"]
    for cycle in range(80):
        lines.append("ENGAGE id=%d power=%d" % (1 + cycle % 12, 60 + cycle % 40))
        lines.append("FILTER status=alive sort=dmg limit=%d" % (3 + cycle % 5))
        lines.append("UPGRADE stat=%s" % ("atk" if cycle % 2 == 0 else "spd"))
        if cycle % 3 == 0:
            lines.append("REPORT")
        if cycle % 4 == 0:
            lines.append("ROLLBACK steps=%d" % (1 + cycle % 3))
        if cycle % 7 == 0:
            lines.append("INIT weapon=axe level=%d" % (cycle % 5))
    lines.append("REPORT")
    lines.append("EXIT")
    add("20_stress_adversarial_churn", "stress", lines, "interleaved mutate, undo, init churn")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p332_pixel_warrior",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
