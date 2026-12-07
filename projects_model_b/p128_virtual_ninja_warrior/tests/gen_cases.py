"""Deterministic case generator for the Virtual Ninja Warrior CLI."""
import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
RNG = random.Random(7777)
MANIFEST = []


def add(case_id, tag, lines, description):
    """Write one textual input and register its manifest entry."""
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    MANIFEST.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def commands(*items):
    """Join command fragments into protocol lines."""
    return list(items) + ["EXIT"]


add("01_smoke_basic", "smoke", commands(
    "REGISTER k1 Kage 90 50 30", "REGISTER k2 Yuki 45 70 88",
    "UPDATE k1 70 40 35", "MOVE k1 80", "FILTER 0 ANY", "RANK 2",
    "REPORT", "REMOVE k2", "REPORT"), "basic roster, movement, queries, report")
add("02_smoke_workflow", "smoke", commands(
    "REGISTER a1 Raiden 100 100 80", "REGISTER a2 Sakura 60 30 15",
    "MOVE a1 990", "MOVE a2 55", "ROLLBACK 1", "FILTER 50 ACTIVE",
    "RANK 5", "REPORT", "QUIT"), "workflow with rollback and explicit quit")

add("03_func_roster_crud", "functional", commands(
    "REGISTER r1 Genji 44 22 17", "REGISTER r2 Hana 88 66 33", "REGISTER r3 Taro 12 9 90",
    "UPDATE r1 100 80 40", "UPDATE r2 0 12 5", "REMOVE r3", "REMOVE r3",
    "FILTER 0 ANY", "FILTER 0 DOWN", "REPORT"), "create, update, remove and recovery")
add("04_func_promotions", "functional", commands(
    "REGISTER p1 Ken 100 100 0", "REGISTER p2 Rei 100 100 70",
    "MOVE p1 25", "MOVE p1 25", "MOVE p1 50", "MOVE p2 40",
    "FILTER 50 ANY", "RANK 4", "REPORT"), "score tier promotion boundaries")
add("05_func_stamina", "functional", commands(
    "REGISTER s1 Bolt 70 5 20", "MOVE s1 25", "MOVE s1 1", "REPORT",
    "UPDATE s1 60 100 20", "MOVE s1 250", "MOVE s1 999", "REPORT",
    "ROLLBACK 1", "REPORT"), "stamina cost, fatigue, no-stamina rejection, undo")
add("06_func_sorting", "functional", commands(
    "REGISTER z1 Zeta 80 70 10", "REGISTER a1 Alpha 80 70 10",
    "REGISTER m1 Mid 80 70 10", "MOVE z1 25", "MOVE a1 25", "MOVE m1 25",
    "MOVE z1 20", "MOVE a1 20", "MOVE m1 20", "RANK 2", "FILTER 0 ANY",
    "RANK 10"), "multi-key tie break and top-k truncation")
add("07_func_rollback_chain", "functional", commands(
    "REGISTER c1 A 50 50 0", "REGISTER c2 B 50 50 0", "UPDATE c1 80 40 5",
    "MOVE c1 30", "REMOVE c2", "ROLLBACK 1", "FILTER 0 ANY",
    "ROLLBACK 2", "REPORT", "ROLLBACK 1", "REPORT"), "multi-step reverse replay")
add("08_func_filter", "functional", commands(
    "REGISTER f1 Low 10 10 0", "REGISTER f2 Mid 20 20 0", "REGISTER f3 High 30 30 0",
    "MOVE f2 30", "MOVE f3 120", "UPDATE f1 0 5 0", "FILTER 0 ANY",
    "FILTER 50 ACTIVE", "FILTER 50 DOWN", "FILTER 999 ANY", "FILTER 0 DOWN"), "predicate range and status scans")
add("09_func_cross_state", "functional", commands(
    "REGISTER x1 Kaze 65 80 60", "MOVE x1 45", "UPDATE x1 25 100 60",
    "MOVE x1 75", "REGISTER x2 Mist 90 45 12", "MOVE x2 120",
    "ROLLBACK 1", "RANK 2", "UPDATE x2 0 45 12", "MOVE x2 10",
    "FILTER 0 ANY", "REPORT"), "cross-command state coherence")
add("10_func_report", "functional", commands(
    "REGISTER q1 A 100 100 0", "REGISTER q2 B 100 100 0", "REGISTER q3 C 100 100 0",
    "REGISTER q4 D 100 100 0", "REGISTER q5 E 100 100 0",
    "MOVE q2 5", "MOVE q3 10", "MOVE q4 50", "MOVE q5 150",
    "UPDATE q1 50 50 0", "REPORT", "REMOVE q5", "REPORT"), "median, p90, mean and outlier rollups")

add("11_edge_empty", "boundary", commands(
    "REPORT", "FILTER 0 ANY", "RANK 1", "ROLLBACK 1", "REMOVE ghost", "UPDATE ghost 1 1 1", "REPORT"), "empty protocol state")
add("12_edge_thresholds", "boundary", commands(
    "REGISTER t1 A 21 11 0", "REGISTER t2 B 22 12 0", "REGISTER t3 C 100 100 0",
    "MOVE t1 5", "MOVE t2 5", "MOVE t3 25", "MOVE t3 25", "MOVE t3 50",
    "MOVE t3 50", "FILTER 50 ANY", "FILTER 100 ANY", "FILTER 200 ANY",
    "UPDATE t1 20 10 0", "REPORT"), "exact less-than, equality and low-alert sweeps")
add("13_edge_extremes", "boundary", commands(
    "REGISTER e1 A 1 0 0", "REGISTER e2 B 100 100 100", "MOVE e1 1",
    "MOVE e2 500", "UPDATE e1 0 0 0", "MOVE e1 5", "UPDATE e1 1 1 1",
    "MOVE e1 1000", "ROLLBACK 1", "FILTER 0 ANY", "REPORT"), "zero, negative, and maximum range extremes")
add("14_edge_single_ties", "boundary", commands(
    "REGISTER t1 Solo 60 60 1", "REPORT", "RANK 20", "MOVE t1 10",
    "RANK 20", "FILTER 22 ANY", "FILTER 21 ANY", "UPDATE t1 0 0 0", "RANK 20"), "single entity and equality ties")

add("15_cf_early_exits", "control_flow", ["", "REPORT", "REGISTER z Z 10 10 0", "", "MOVE z 2", "EXIT", "REGISTER dead D 1 1 1", "REPORT"], "blank-line continue and early exit short circuit")
add("16_cf_guard_flow", "control_flow", [
    "REGISTER g1 G 50 20 0", "MOVE g1 10", "", "MOVE g1 999", "MOVE g1 1",
    "UPDATE g1 0 50 0", "MOVE g1 1", "UPDATE g1 50 0 0", "MOVE g1 5",
    "UPDATE g1 50 50 0", "FILTER 0 ANY", "FILTER 0 ACTIVE", "FILTER 0 DOWN", "REPORT", "EXIT"], "guards, alternating branches, and recovery continues")

add("17_err_syntax_args", "error_handling", commands(
    "WALK north", "REGISTER", "REGISTER a", "REGISTER a A one 10 10",
    "REGISTER a A 1.5 10 10", "REGISTER a A 1 10 10 extra",
    "REGISTER bad/id A 1 10 10", "REGISTER ok A 102 10 10",
    "REGISTER ok A 10 -1 10", "FILTER", "FILTER x ANY", "RANK zero",
    "REPORT extra", "MOVE a 0", "REGISTER good G 10 10 10", "REPORT"), "syntax, type, arity, and bounds failures followed by valid state")
add("18_err_domain_recovery", "error_handling", commands(
    "REGISTER d1 D 40 1 0", "REGISTER d1 Duplicate 20 20 20",
    "MOVE d1 6", "MOVE d1 5", "UPDATE ghost 20 20 20", "REMOVE ghost",
    "ROLLBACK 9", "UPDATE d1 0 0 0", "MOVE d1 1", "FILTER 0 UNKNOWN",
    "ROLLBACK 1", "MOVE d1 5", "FILTER 0 ANY", "REPORT"), "domain errors and deterministic recovery")

def stress_scale():
    lines = []
    for i in range(35):
        lines.append(f"REGISTER n{i:02d} N{i} {50 + i % 51} {40 + i % 61} {i % 101}")
    for step in range(560):
        i = step % 35
        action = step % 7
        if action == 0:
            lines.append(f"MOVE n{i:02d} {(step % 90) + 1}")
        elif action == 1:
            lines.append(f"FILTER {step % 120} ANY")
        elif action == 2:
            lines.append(f"UPDATE n{i:02d} {20 + step % 81} {10 + step % 91} {step % 101}")
        elif action == 3:
            lines.append(f"MOVE n{i:02d} {(step * 13) % 300 + 1}")
        elif action == 4:
            lines.append(f"RANK {(step % 40) + 1}")
        elif action == 5:
            lines.append("REPORT")
        else:
            lines.append("ROLLBACK 1")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    lines = []
    for i in range(25):
        lines.append(f"REGISTER c{i:02d} C{i} {20 + i} {30 + i} {i % 50}")
    for step in range(500):
        i = RNG.randrange(25)
        kind = RNG.randrange(7)
        if kind == 0:
            lines.append(f"REGISTER c{i:02d} C{i} {20 + step % 60} {step % 80} {step % 100}")
        elif kind == 1:
            lines.append(f"UPDATE c{i:02d} {step % 101} {step % 101} {step % 101}")
        elif kind == 2:
            lines.append(f"REMOVE c{i:02d}")
        elif kind == 3:
            lines.append(f"MOVE c{i:02d} {(step % 200) + 1}")
        elif kind == 4:
            lines.append(f"ROLLBACK {(step % 4) + 1}")
        elif kind == 5:
            lines.append(f"FILTER {step % 100} {('ANY', 'ACTIVE', 'DOWN')[step % 3]}")
        else:
            lines.append(f"RANK {(step % 20) + 1}")
    lines.extend(["REPORT", "FILTER 0 ANY", "EXIT"])
    return lines


add("19_stress_scale", "stress", stress_scale(), "600-plus deterministic mixed command scale run")
add("20_stress_adversarial_churn", "stress", stress_churn(), "interleaved create, update, remove, rollback and query churn")

with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump({"schema_version": "2.0", "task_id": "p128_virtual_ninja_warrior",
               "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST},
              handle, indent=2)
    handle.write("\n")
print(f"generated {len(MANIFEST)} cases")
