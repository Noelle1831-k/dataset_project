#!/usr/bin/env python3
"""Deterministic case generator for the battle-strategy CLI suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)

CLS = ("INF", "CAV", "ART")
SIDES = ("BLUE", "RED")


def case(cid, tag, desc, lines):
    """Assemble one case record."""
    return {"id": cid, "tag": tag, "desc": desc, "lines": list(lines)}


def deploy(side, cls, strength, morale, zone):
    """Canonical DEPLOY line."""
    return "DEPLOY side=%s cls=%s str=%d morale=%d zone=%d" % (
        side, cls, strength, morale, zone)


def smoke_basic():
    return case("01_smoke_basic", "smoke", "init board, deploy two sides, digest report", [
        "INIT zones=4",
        deploy("BLUE", "INF", 120, 70, 1),
        deploy("RED", "CAV", 90, 60, 2),
        "REPORT",
        "EXIT",
    ])


def smoke_workflow():
    return case("02_smoke_workflow", "smoke", "deploy, strike, advance, move then report", [
        "INIT zones=5",
        deploy("BLUE", "CAV", 150, 85, 1),
        deploy("BLUE", "ART", 100, 90, 1),
        deploy("RED", "INF", 130, 75, 2),
        "STRIKE atk=U1 def=U3",
        "ADVANCE",
        "MOVE id=U2 zone=2",
        "REPORT",
    ])


def func_class_matrix():
    lines = ["INIT zones=6"]
    for i in range(6):
        lines.append(deploy(SIDES[i % 2], CLS[i % 3], 60 + i * 20, 40 + i * 8, 1 + i % 6))
    for i in range(1, 7):
        lines.append("REPORT id=U%d" % i)
    lines.append("STRIKE atk=U1 def=U6")
    lines.append("STRIKE atk=U2 def=U5")
    lines.append("REPORT")
    return case("03_func_class_matrix", "functional", "all classes and both sides registered", lines)


def func_move_costs():
    return case("04_func_move_costs", "functional", "zone distance pricing and zero-cost move", [
        "INIT zones=6",
        deploy("BLUE", "INF", 100, 90, 1),
        deploy("RED", "CAV", 100, 90, 6),
        "MOVE id=U1 zone=1",
        "MOVE id=U1 zone=3",
        "MOVE id=U1 zone=4",
        "REPORT zone=1",
        "REPORT zone=3",
        "REPORT zone=4",
        "MOVE id=U2 zone=4",
        "REPORT",
    ])


def func_strike_matrix():
    return case("05_func_strike_matrix", "functional", "class triangle, mirror and countered pairings", [
        "INIT zones=3",
        deploy("BLUE", "INF", 100, 80, 1),
        deploy("RED", "ART", 100, 80, 1),
        deploy("BLUE", "ART", 100, 80, 2),
        deploy("RED", "CAV", 100, 80, 2),
        deploy("BLUE", "CAV", 100, 80, 3),
        deploy("RED", "INF", 100, 80, 3),
        "STRIKE atk=U3 def=U4",
        "STRIKE atk=U5 def=U6",
        "STRIKE atk=U1 def=U2",
        "REPORT",
    ])


def func_attrition():
    return case("06_func_attrition", "functional", "overkill retires a formation and drops it from reports", [
        "INIT zones=2",
        deploy("BLUE", "ART", 400, 100, 1),
        deploy("RED", "INF", 40, 30, 1),
        deploy("RED", "INF", 50, 30, 2),
        "STRIKE atk=U1 def=U2",
        "REPORT side=RED",
        "REPORT",
        "ADVANCE",
        "REPORT",
    ])


def func_advance_ticks():
    return case("07_func_advance_ticks", "functional", "morale regen, low-strength attrition and the cap at 100", [
        "INIT zones=2",
        deploy("BLUE", "INF", 100, 96, 1),
        deploy("RED", "CAV", 24, 10, 2),
        "ADVANCE",
        "ADVANCE",
        "ADVANCE",
        "REPORT",
        "ADVANCE",
        "ADVANCE",
        "REPORT side=BLUE",
    ])


def func_undo_chain():
    return case("08_func_undo_chain", "functional", "chained rollback then a fresh mutation branch", [
        "INIT zones=4",
        deploy("BLUE", "INF", 100, 80, 1),
        deploy("RED", "CAV", 100, 80, 1),
        "STRIKE atk=U1 def=U2",
        "ADVANCE",
        "UNDO",
        "UNDO",
        "REPORT",
        "DEPLOY side=RED cls=ART str=70 morale=50 zone=4",
        "UNDO",
        "UNDO",
        "REPORT",
    ])


def func_report_query():
    return case("09_func_report_query", "functional", "predicate filters, conjunction and empty result", [
        "INIT zones=4",
        deploy("BLUE", "INF", 80, 60, 1),
        deploy("BLUE", "ART", 120, 70, 2),
        deploy("RED", "CAV", 95, 55, 2),
        deploy("RED", "INF", 110, 65, 4),
        "REPORT side=BLUE",
        "REPORT zone=2",
        "REPORT side=RED zone=2",
        "REPORT top=2",
        "REPORT id=U3",
        "REPORT zone=3",
        "REPORT side=BLUE zone=4",
    ])


def func_sort_ties():
    return case("10_func_sort_tiebreak", "functional", "strength, morale and sequence ordering ties", [
        "INIT zones=3",
        deploy("RED", "INF", 100, 70, 1),
        deploy("BLUE", "CAV", 100, 70, 2),
        deploy("BLUE", "ART", 100, 90, 3),
        deploy("RED", "ART", 100, 70, 1),
        "REPORT side=BLUE",
        "REPORT",
        "REPORT top=3",
    ])


def edge_empty():
    return case("11_edge_empty", "boundary", "empty board digest and rollback without history", [
        "INIT zones=1",
        "REPORT",
        "REPORT top=5",
        "REPORT side=RED",
        "UNDO",
        "ADVANCE",
        "REPORT",
    ])


def edge_thresholds():
    return case("12_edge_thresholds", "boundary", "exact morale 20, strength 25 and damage 25 sweeps", [
        "INIT zones=3",
        deploy("BLUE", "INF", 20, 50, 1),
        deploy("RED", "INF", 60, 40, 1),
        "STRIKE atk=U1 def=U2",
        deploy("BLUE", "CAV", 20, 40, 2),
        deploy("RED", "CAV", 60, 40, 2),
        "STRIKE atk=U3 def=U4",
        deploy("BLUE", "ART", 30, 19, 3),
        "STRIKE atk=U5 def=U4",
        deploy("RED", "INF", 25, 30, 3),
        deploy("RED", "INF", 24, 30, 1),
        "ADVANCE",
        "REPORT",
    ])


def edge_extremes():
    return case("13_edge_zero_neg_extremes", "boundary", "zero morale, unit strength, zone 8 and rejected numbers", [
        "INIT zones=8",
        deploy("BLUE", "INF", 1, 0, 8),
        deploy("RED", "ART", 999, 100, 8),
        "STRIKE atk=U1 def=U2",
        "REPORT",
        "MOVE id=U2 zone=-1",
        "MOVE id=U2 zone=0",
        "MOVE id=U2 zone=9",
        deploy("RED", "CAV", -5, 40, 1),
        deploy("RED", "CAV", 0, 40, 1),
        deploy("RED", "CAV", 40, -1, 1),
        deploy("RED", "CAV", 40, 101, 1),
        "REPORT side=RED",
    ])


def edge_ties():
    return case("14_edge_single_and_ties", "boundary", "leader ties, single formations and duplicated scores", [
        "INIT zones=2",
        deploy("BLUE", "INF", 100, 50, 1),
        deploy("RED", "ART", 100, 50, 2),
        "REPORT",
        "STRIKE atk=U1 def=U2",
        "REPORT",
        "UNDO",
        "UNDO",
        "REPORT side=BLUE",
    ])


def cf_early_exits():
    return case("15_cf_early_exits", "control_flow", "blank lines, whitespace and EXIT short circuit", [
        "",
        "   ",
        "INIT zones=2",
        deploy("BLUE", "INF", 50, 50, 1),
        "",
        "EXIT",
        "INIT zones=1",
        deploy("RED", "CAV", 10, 10, 1),
        "REPORT",
    ])


def cf_loop_guards():
    lines = ["INIT zones=4"]
    lines.append(deploy("BLUE", "INF", 90, 60, 1))
    for k in range(24):
        if k % 4 == 0:
            lines.append("MOVE id=U1 zone=4")
        elif k % 4 == 1:
            lines.append("MOVE id=U1 zone=1")
        elif k % 4 == 2:
            lines.append("ADVANCE")
        else:
            lines.append("REPORT zone=1" if k % 8 == 3 else "REPORT zone=4")
    lines.append("UNDO")
    lines.append("REPORT")
    return case("16_cf_loop_continue_break", "control_flow", "alternating guards across a long command loop", lines)


def err_syntax():
    return case("17_err_syntax_args", "error_handling", "token, key and numeric syntax failures with recovery", [
        "INIT zones=4",
        "DEPLOY side=BLUE cls=INF str=abc morale=50 zone=1",
        "DEPLOY side=BLUE cls=INF str=+50 morale=50 zone=1",
        "DEPLOY side=BLUE cls=INF str=050 morale=50 zone=1",
        "DEPLOY side=BLUE cls=INF str=50 morale=50",
        "DEPLOY side=BLUE cls=INF str=50 morale=50 zone=1 zone=2",
        "DEPLOY side=BLUE cls=INF str=50 morale=50 zone=1 extra=7",
        "DEPLOY side=blue cls=INF str=50 morale=50 zone=1",
        "DEPLOY side=BLUE cls=HEAL str=50 morale=50 zone=1",
        "DEPLOY side=BLUE cls=INF str=50 morale=50 zone=9",
        "MOVE id=U1",
        "MOVE zone=2",
        "TELEPORT id=U1",
        "REPORT bogus=1",
        "EXIT trailing",
        "DEPLOY side=RED cls=CAV str=80 morale=60 zone=1",
        "REPORT",
    ])


def err_domain():
    lines = ["INIT zones=2"]
    lines.append("DEPLOY side=BLUE cls=INF str=60 morale=15 zone=1")
    lines.append("STRIKE atk=U1 def=U9")
    lines.append("STRIKE atk=U1 def=U1")
    lines.append("MOVE id=U1 zone=2")
    for k in range(20):
        lines.append("ADVANCE")
    lines.append(deploy("RED", "ART", 80, 50, 1))
    lines.append("STRIKE atk=U2 def=U3")
    lines.append("REPORT")
    lines.append("UNDO")
    lines.append("REPORT")
    return case("18_err_domain_recovery", "error_handling", "domain rejections followed by valid recovery", lines)


def stress_scale():
    lines = ["INIT zones=6"]
    for i in range(24):
        lines.append(deploy(SIDES[i % 2], CLS[i % 3], RNG.randint(30, 220),
                            RNG.randint(25, 95), RNG.randint(1, 6)))
    for k in range(560):
        branch = k % 7
        if branch == 0:
            lines.append("ADVANCE")
        elif branch == 1:
            lines.append("MOVE id=U%d zone=%d" % (RNG.randint(1, 24), RNG.randint(1, 6)))
        elif branch == 2:
            lines.append("STRIKE atk=U%d def=U%d" % (RNG.randint(1, 24), RNG.randint(1, 24)))
        elif branch == 3:
            lines.append("REPORT top=%d" % RNG.randint(1, 5))
        elif branch == 4:
            lines.append("REPORT side=%s" % SIDES[k % 2])
        elif branch == 5:
            lines.append("UNDO")
        else:
            lines.append("REPORT zone=%d" % RNG.randint(1, 6))
    lines.append("REPORT")
    lines.append("EXIT")
    return case("19_stress_scale", "stress", "500+ deterministic commands over a dense board", lines)


def stress_churn():
    lines = ["INIT zones=4"]
    for k in range(320):
        branch = k % 11
        if branch == 0:
            lines.append(deploy(SIDES[k % 2], CLS[k % 3], RNG.randint(20, 160),
                                RNG.randint(20, 90), RNG.randint(1, 4)))
        elif branch == 1:
            lines.append("STRIKE atk=U%d def=U%d" % (RNG.randint(1, 30), RNG.randint(1, 30)))
        elif branch == 2:
            lines.append("MOVE id=U%d zone=%d" % (RNG.randint(1, 30), RNG.randint(1, 4)))
        elif branch == 3:
            lines.append("UNDO")
        elif branch == 4:
            lines.append("ADVANCE")
        elif branch == 5:
            lines.append("REPORT id=U%d" % RNG.randint(1, 30))
        elif branch == 6:
            lines.append("REPORT top=%d" % RNG.randint(1, 4))
        elif branch == 7:
            lines.append("REPORT side=%s zone=%d" % (SIDES[k % 2], RNG.randint(1, 4)))
        elif branch == 8:
            lines.append("INIT zones=3")
        elif branch == 9:
            lines.append("REPORT")
        else:
            lines.append("UNDO")
    lines.append("REPORT")
    return case("20_stress_adversarial_churn", "stress", "interleaved create/update/rollback/query churn", lines)


def build_cases():
    """Return the complete ordered case list."""
    return [
        smoke_basic(), smoke_workflow(), func_class_matrix(), func_move_costs(),
        func_strike_matrix(), func_attrition(), func_advance_ticks(), func_undo_chain(),
        func_report_query(), func_sort_ties(), edge_empty(), edge_thresholds(),
        edge_extremes(), edge_ties(), cf_early_exits(), cf_loop_guards(),
        err_syntax(), err_domain(), stress_scale(), stress_churn(),
    ]


def write_all():
    """Materialise inputs and the manifest."""
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p110_battle_strategy",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for record in cases:
        name = record["id"] + ".in"
        path = os.path.join(CASES, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(record["lines"]) + "\n")
        manifest["cases"].append({
            "id": record["id"],
            "tag": record["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + record["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": record["desc"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(cases)


if __name__ == "__main__":
    total = write_all()
    print("generated %d cases" % total)
