#!/usr/bin/env python3
"""Generate deterministic FitBuddy protocol cases and the oracle manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def add_case(identifier, tag, lines, description):
    """Store one input corpus and return its manifest descriptor."""
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (identifier + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": identifier,
        "tag": tag,
        "in_file": "cases/" + identifier + ".in",
        "out_file": "cases/" + identifier + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def users_and_logs():
    """Build a compact functional corpus spanning all command families."""
    lines = [
        "REGISTER U1 WL 1 0",
        "REGISTER U2 MG 5 31",
        "REGISTER U3 EN 3 4",
        "LOG U1 E01 20 3",
        "LOG U1 E11 30 4",
        "LOG U2 E05 40 9",
        "LOG U2 E07 25 8",
        "LOG U3 E03 60 6",
        "LOG U3 E06 15 7",
        "PLAN U1",
        "PLAN U2",
        "PLAN U3",
        "FILTER WL 3 0",
        "FILTER MG 5 31",
        "FILTER EN 4 4",
        "REPORT U1",
        "REPORT U2",
        "REPORT U3",
        "LEADERBOARD 3",
        "EXIT",
    ]
    return lines


def threshold_case():
    """Exercise exact comparison and inclusive range boundaries."""
    lines = [
        "REGISTER LOW WL 1 0",
        "REGISTER HIGH MG 5 31",
        "REGISTER MID EN 3 16",
        "LOG LOW E01 49 10",
        "LOG LOW E01 50 10",
        "LOG HIGH E05 180 10",
        "LOG MID E10 1 1",
        "PLAN LOW",
        "PLAN MID",
        "PLAN HIGH",
        "FILTER WL 1 0",
        "FILTER WL 2 0",
        "FILTER EN 5 31",
        "LEADERBOARD 1",
        "LEADERBOARD 20",
        "ROLLBACK 50",
        "EXIT",
    ]
    return lines


def extreme_case():
    """Sweep zero, negative, maximum, and malformed numeric extremes."""
    lines = [
        "REGISTER ZERO WL 1 0",
        "REGISTER MAX EN 5 31",
        "LOG ZERO E11 1 1",
        "LOG MAX E05 180 10",
        "LOG MAX E03 0 5",
        "LOG MAX E03 20 0",
        "LOG MAX E99 20 5",
        "REGISTER NEG WL 0 0",
        "REGISTER NEG2 WL -1 0",
        "REGISTER NEG3 WL 2 -1",
        "REGISTER OVER WL 6 0",
        "REGISTER OVER2 WL 2 32",
        "FILTER WL 0 0",
        "FILTER WL 6 -1",
        "LEADERBOARD 0",
        "LEADERBOARD -2",
        "ROLLBACK 0",
        "PLAN ZERO",
        "REPORT ZERO",
        "ROLLBACK 1",
        "REPORT MAX",
        "EXIT",
    ]
    return lines


def control_case():
    """Interleave blanks, bad commands, recovery, and an explicit quit."""
    lines = []
    for index in range(1, 31):
        lines.append("")
        lines.append("NOPE bad%d" % index)
        lines.append("REGISTER C%02d EN 3 31" % index)
        lines.append("LOG C%02d E03 %d %d" % (index, 1 + index % 40, 1 + index % 10))
        if index % 4 == 0:
            lines.append("REPORT C%02d" % index)
        if index % 6 == 0:
            lines.append("LEADERBOARD 5")
        if index % 7 == 0:
            lines.append("ROLLBACK 1")
    lines.append("QUIT")
    return lines


def stress_scale():
    """Generate hundreds of mixed valid mutations and analytical queries."""
    lines = []
    for index in range(1, 13):
        goal = ("WL", "MG", "EN")[RNG.randrange(3)]
        level = 1 + RNG.randrange(5)
        equip = RNG.randrange(32)
        lines.append("REGISTER S%02d %s %d %d" % (index, goal, level, equip))
    exercises = ["E%02d" % i for i in range(1, 14)]
    for step in range(540):
        uid = "S%02d" % (1 + RNG.randrange(12))
        ex_id = exercises[RNG.randrange(len(exercises))]
        minutes = 1 + RNG.randrange(90)
        rpe = 1 + RNG.randrange(10)
        lines.append("LOG %s %s %d %d" % (uid, ex_id, minutes, rpe))
        if step % 9 == 0:
            lines.append("REPORT " + uid)
        if step % 11 == 0:
            lines.append("PLAN " + uid)
        if step % 13 == 0:
            goal, level, equip = ("WL", "MG", "EN")[RNG.randrange(3)], 1 + RNG.randrange(5), RNG.randrange(32)
            lines.append("FILTER %s %d %d" % (goal, level, equip))
        if step % 17 == 0:
            lines.append("LEADERBOARD %d" % (1 + RNG.randrange(8)))
        if step % 53 == 0:
            lines.append("ROLLBACK %d" % (1 + RNG.randrange(3)))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Create, mutate, rollback, and query in tight interleaved cycles."""
    lines = []
    for index in range(1, 9):
        lines.append("REGISTER B%02d MG 4 31" % index)
        lines.append("LOG B%02d E05 %d %d" % (index, 20 + index, 5 + index % 4))
    for cycle in range(1, 41):
        temp = "T%02d" % cycle
        lines.append("REGISTER %s WL 2 5" % temp)
        lines.append("LOG %s E01 %d %d" % (temp, 10 + cycle % 30, 1 + cycle % 8))
        lines.append("LOG %s E11 %d %d" % (temp, 5 + cycle % 20, 3 + cycle % 5))
        lines.append("REPORT " + temp)
        lines.append("PLAN " + temp)
        lines.append("ROLLBACK %d" % (1 + cycle % 3))
        stable = "B%02d" % (1 + cycle % 8)
        lines.append("LOG %s E06 %d %d" % (stable, 5 + cycle % 40, 1 + cycle % 9))
        lines.append("FILTER %s %d 31" % (("WL", "MG", "EN")[cycle % 3], 1 + cycle % 5))
        lines.append("LEADERBOARD %d" % (1 + cycle % 6))
    lines.append("EXIT")
    return lines


case_specs = []
case_specs.append(add_case(
    "01_smoke_basic", "smoke",
    ["REGISTER ANA WL 2 16", "LOG ANA E10 30 5", "PLAN ANA", "REPORT ANA", "EXIT"],
    "Register and inspect one workout profile.",
))
case_specs.append(add_case(
    "02_smoke_workflow", "smoke",
    [
        "REGISTER BOB MG 3 9", "REGISTER CYA EN 4 20",
        "LOG BOB E05 30 8", "LOG CYA E03 45 6",
        "PLAN BOB", "FILTER MG 5 31", "LEADERBOARD 3",
        "ROLLBACK 1", "REPORT CYA", "EXIT",
    ],
    "Two-user registration, logging, planning, and rollback.",
))
case_specs.append(add_case("03_func_register_log", "functional", users_and_logs(), "Every command family with three users."))
case_specs.append(add_case(
    "04_func_plan", "functional",
    ["REGISTER P1 WL 1 0", "REGISTER P2 MG 3 2", "REGISTER P3 EN 5 16",
     "PLAN P1", "PLAN P2", "PLAN P3", "ROLLBACK 1", "PLAN P3", "EXIT"],
    "Goal and level-sensitive plan synthesis.",
))
case_specs.append(add_case(
    "05_func_filter", "functional",
    ["FILTER WL 1 0", "FILTER WL 5 31", "FILTER MG 2 0", "FILTER MG 5 8",
     "FILTER EN 1 16", "FILTER EN 3 4", "EXIT"],
    "Catalog filtering across goal, level, and equipment masks.",
))
case_specs.append(add_case(
    "06_func_leaderboard", "functional",
    ["REGISTER L1 WL 2 0", "REGISTER L2 MG 2 0", "REGISTER L3 EN 2 0",
     "REGISTER L4 EN 2 0", "LOG L4 E01 10 1", "LOG L1 E04 30 5", "LOG L1 E11 20 4",
     "LOG L2 E06 20 5", "LOG L3 E11 5 1", "LEADERBOARD 1",
     "LEADERBOARD 3", "ROLLBACK 2", "LEADERBOARD 4", "EXIT"],
    "Load ranking, truncation, and deterministic tie-breaking.",
))
case_specs.append(add_case(
    "07_func_report", "functional",
    ["REGISTER R1 WL 2 0", "REGISTER R2 MG 4 1", "REGISTER R3 EN 1 0",
     "LOG R1 E01 10 2", "LOG R1 E11 15 3", "LOG R1 E04 25 5",
     "LOG R2 E07 12 9", "LOG R2 E07 30 7", "LOG R3 E02 40 6",
     "REPORT R1", "REPORT R2", "REPORT R3", "EXIT"],
    "Even/odd medians, percentile selection, and muscle rollups.",
))
case_specs.append(add_case(
    "08_func_rollback", "functional",
    ["REGISTER J1 WL 2 0", "LOG J1 E01 10 2", "LOG J1 E11 15 3",
     "PLAN J1", "ROLLBACK 1", "REPORT J1", "LOG J1 E04 20 4",
     "ROLLBACK 2", "LEADERBOARD 2", "ROLLBACK 5", "REPORT J1", "EXIT"],
    "Multi-step journal replay and post-rollback queries.",
))
case_specs.append(add_case(
    "09_func_cross_state", "functional",
    ["REGISTER X1 EN 3 4", "LOG X1 E03 30 5", "PLAN X1", "FILTER EN 3 4",
     "REPORT X1", "ROLLBACK 1", "LOG X1 E03 60 5", "PLAN X1",
     "LEADERBOARD 2", "REGISTER X2 WL 4 16", "LOG X1 E06 10 9",
     "FILTER WL 4 16", "EXIT"],
    "Cross-command state visibility after mutation and replay.",
))
case_specs.append(add_case(
    "10_func_ties", "functional",
    ["REGISTER T2 WL 3 0", "REGISTER T1 WL 3 0", "REGISTER T3 WL 3 0",
     "LOG T2 E01 30 4", "LOG T1 E01 30 4", "LOG T3 E11 30 4",
     "LEADERBOARD 3", "REPORT T1", "REPORT T2", "REPORT T3", "EXIT"],
    "Equal-load ranking and stat tie-break stability.",
))
case_specs.append(add_case(
    "11_edge_empty", "boundary", ["", "   ", "EXIT", ""],
    "Blank input lines produce no output and exit cleanly.",
))
case_specs.append(add_case("12_edge_thresholds", "boundary", threshold_case(), "Inclusive bounds and exact alert threshold."))
case_specs.append(add_case("13_edge_zero_neg_extremes", "boundary", extreme_case(), "Zero, negative, and maximum scalar extremes."))
case_specs.append(add_case(
    "14_edge_single_and_ties", "boundary",
    ["REGISTER ONLY EN 5 31", "LOG ONLY E01 10 5", "LOG ONLY E01 10 5",
     "LOG ONLY E01 10 5", "REPORT ONLY", "LEADERBOARD 1",
     "ROLLBACK 2", "REPORT ONLY", "ROLLBACK 2", "LEADERBOARD 20", "EXIT"],
    "Single-user ties and rollback to duplicate states.",
))
case_specs.append(add_case(
    "15_cf_early_exits", "control_flow",
    ["", "REGISTER Q1 WL 2 16", "LOG Q1 E04 20 4", "EXIT", "REPORT Q1", "NOPE"],
    "EXIT short-circuits all remaining input.",
))
case_specs.append(add_case("16_cf_loop_continue_break", "control_flow", control_case(), "Blank/invalid lines continue scanning before QUIT."))
case_specs.append(add_case(
    "17_err_syntax_args", "error_handling",
    ["BOGUS", "REGISTER", "REGISTER U1", "LOG U1", "PLAN", "REPORT",
     "FILTER 1 2", "LEADERBOARD", "ROLLBACK", "REGISTER U1 WL two 0",
     "LOG U1 E01 x 3", "REGISTER bad! WL 2 0", "REGISTER U1 WL 2 0",
     "LOG U1 E01 20 4", "REPORT U1", "EXIT"],
    "Every arity and scalar syntax failure followed by recovery.",
))
case_specs.append(add_case(
    "18_err_domain_recovery", "error_handling",
    ["REGISTER D1 XX 2 0", "REGISTER D2 WL 0 0", "REGISTER D3 WL 2 32",
     "LOG GHOST E01 20 3", "LOG D1 E99 20 3", "LOG D1 E01 0 3",
     "LOG D1 E01 20 11", "REPORT GHOST", "PLAN D1", "LEADERBOARD 0",
     "ROLLBACK 0", "FILTER XX 2 0", "REGISTER D1 WL 2 16",
     "REGISTER D1 WL 3 16", "LOG D1 E04 30 5", "REPORT D1",
     "FILTER EN 5 31", "LEADERBOARD 2", "EXIT"],
    "Domain errors, duplicate/unknown ids, and valid recovery.",
))
case_specs.append(add_case("19_stress_scale", "stress", stress_scale(), "Hundreds of seeded mixed commands and scans."))
case_specs.append(add_case("20_stress_adversarial_churn", "stress", stress_churn(), "Repeated create/log/rollback/query churn."))

manifest = {
    "schema_version": "2.0",
    "task_id": "p469_fitbuddy",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": case_specs,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(case_specs))
