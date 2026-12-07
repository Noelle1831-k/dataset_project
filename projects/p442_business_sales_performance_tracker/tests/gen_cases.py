"""Deterministic semantic-preservation corpus for the sales tracker."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
RNG = random.Random(2026)

CASES = []


def emit(cid, tag, description, lines):
    """Register one case and write its input file."""
    text = "\n".join(lines)
    if len(lines) > 0:
        text += "\n"
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def sales(prefix, specs):
    """Build ADD lines from (rep, region, amount, units, month) tuples."""
    lines = []
    for idx, spec in enumerate(specs):
        rep, region, amount, units, month = spec
        lines.append("ADD %s%d %s %s %d %d %d" % (
            prefix, idx + 1, rep, region, amount, units, month))
    return lines


def basic_cases():
    emit("01_smoke_basic", "smoke", "Minimal add/query/rank/stats happy path", [
        "ADD S1 R1 North 120000 4 1",
        "ADD S2 R2 South 80000 2 1",
        "ADD S3 R1 North 45000 3 2",
        "QUERY ALL 0 ALL",
        "RANK 0 3",
        "STATS 0",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "Goal, update, rank, history, undo cycle", [
        "ADD S10 A1 East 300000 6 3",
        "GOAL A1 500000",
        "ADD S11 A2 East 250000 5 3",
        "UPDATE S10 360000 7",
        "RANK 3 2",
        "STATS 3",
        "HISTORY 2",
        "UNDO",
        "RANK 3 2",
        "QUIT",
    ])
    emit("03_func_crud_lifecycle", "functional", "Create, update, delete, re-add lifecycle", [
        "ADD S1 R1 West 100000 2 1",
        "ADD S2 R2 West 200000 3 1",
        "ADD S3 R3 East 300000 4 2",
        "UPDATE S2 250000 5",
        "QUERY ALL 0 ALL",
        "DEL S2",
        "QUERY ALL 0 ALL",
        "ADD S2 R2 West 90000 1 2",
        "QUERY R2 0 ALL",
        "UPDATE S3 0 0",
        "DEL S3",
        "QUERY ALL 1 ALL",
        "ADD S4 R4 North 70000 7 1",
        "QUERY ALL 0 ALL",
        "QUIT",
    ])
    emit("04_func_goal_rank", "functional", "Goal ratios, truncation, and unit tie-breaks", [
        "GOAL R1 300000",
        "GOAL R2 700000",
        "GOAL R3 0",
        "ADD S1 R1 N 300000 4 1",
        "ADD S2 R2 S 300000 5 1",
        "ADD S3 R3 E 150000 5 1",
        "ADD S4 R4 W 300000 5 1",
        "ADD S5 R5 W 100000 9 1",
        "RANK 1 5",
        "RANK 0 5",
        "UPDATE S3 330000 8",
        "RANK 1 3",
        "QUIT",
    ])
    emit("05_func_query_filters", "functional", "Rep, month, and region filter combinations", [
        "ADD A1 R1 North 111 1 1",
        "ADD A2 R1 South 222 2 2",
        "ADD A3 R2 North 333 3 1",
        "ADD A4 R2 South 444 4 2",
        "ADD A5 R3 North 555 5 3",
        "QUERY ALL 0 ALL",
        "QUERY R1 0 ALL",
        "QUERY ALL 1 ALL",
        "QUERY ALL 0 North",
        "QUERY R1 2 South",
        "QUERY R2 1 North",
        "QUERY R3 3 East",
        "QUERY R9 0 ALL",
        "QUIT",
    ])
    emit("06_func_undo_chain", "functional", "Undo each mutation kind and exhaust the stack", [
        "ADD U1 R1 N 1000 1 1",
        "ADD U2 R1 N 2000 2 1",
        "UPDATE U1 1500 3",
        "GOAL R1 5000",
        "DEL U2",
        "STATS 0",
        "UNDO",
        "QUERY ALL 0 ALL",
        "UNDO",
        "RANK 0 1",
        "UNDO",
        "QUERY ALL 0 ALL",
        "UNDO",
        "QUERY ALL 0 ALL",
        "UNDO",
        "QUERY ALL 0 ALL",
        "UNDO",
        "UNDO",
        "STATS 0",
        "QUIT",
    ])
    emit("07_func_stats_regions", "functional", "Median, regional leader, and outlier math", [
        "ADD P1 R1 North 100 2 1",
        "ADD P2 R2 North 300 4 1",
        "ADD P3 R3 South 500 6 1",
        "ADD P4 R4 South 700 8 1",
        "ADD P5 R5 East 900 10 1",
        "ADD P6 R6 East 1100 12 1",
        "STATS 0",
        "STATS 1",
        "GOAL R5 1000",
        "GOAL R6 3000",
        "RANK 1 3",
        "ADD P7 R7 North 5000 1 2",
        "STATS 2",
        "STATS 9",
        "QUIT",
    ])
    emit("08_func_history_limits", "functional", "History window sizes and bounds", [
        "ADD H1 R1 N 10 1 1",
        "GOAL R1 20",
        "UPDATE H1 11 2",
        "HISTORY 1",
        "HISTORY 2",
        "HISTORY 50",
        "HISTORY 0",
        "HISTORY 51",
        "HISTORY x",
        "DEL H1",
        "HISTORY 4",
        "UNDO",
        "UNDO",
        "UNDO",
        "HISTORY 50",
        "QUIT",
    ])
    emit("09_func_tie_breaks", "functional", "Stable ordering at equal amounts, units, reps", [
        "ADD T1 B R 500 1 4",
        "ADD T2 A R 500 2 4",
        "ADD T3 C R 500 2 4",
        "ADD T4 A Q 400 2 4",
        "QUERY ALL 4 R",
        "QUERY ALL 0 ALL",
        "GOAL A 1000",
        "GOAL B 1000",
        "ADD T5 D Q 500 2 4",
        "RANK 4 4",
        "RANK 0 4",
        "DEL T1",
        "QUERY ALL 4 R",
        "QUIT",
    ])
    emit("10_func_month_rollup", "functional", "Monthly aggregation separation", [
        "ADD M1 R1 N 1000 1 1",
        "ADD M2 R1 N 2000 2 2",
        "ADD M3 R1 N 3000 3 3",
        "ADD M4 R2 N 4000 4 1",
        "ADD M5 R2 N 5000 5 2",
        "STATS 1",
        "STATS 2",
        "STATS 3",
        "STATS 0",
        "RANK 1 3",
        "RANK 2 3",
        "RANK 3 3",
        "RANK 0 3",
        "QUIT",
    ])


def boundary_cases():
    emit("11_edge_empty", "boundary", "Whitespace-only input followed by QUIT", [
        "",
        "   ",
        "\t",
        "QUIT",
        "",
    ])
    emit("12_edge_thresholds", "boundary", "Exact maxima, minima, and equality boundaries", [
        "ADD X1 R1 N 100000000 100000 1",
        "ADD X2 R1 N 0 0 12",
        "ADD X3 R2 N 100000000 1 1",
        "ADD X4 R2 N 100000000 99999 12",
        "GOAL R1 100000000",
        "GOAL R2 1",
        "RANK 1 1",
        "STATS 1",
        "QUERY ALL 12 ALL",
        "UPDATE X2 0 100000",
        "STATS 12",
        "HISTORY 50",
        "QUIT",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero values, signs, and rejected extremes", [
        "ADD Z1 R N 0 0 1",
        "ADD Z2 R N +5 3 1",
        "ADD Z3 R N -1 0 1",
        "ADD Z4 R N 100000001 0 1",
        "ADD Z5 R N 5 0 0",
        "ADD Z6 R N 5 100001 1",
        "ADD Z7 R N 5 0 13",
        "UPDATE Z1 -5 3",
        "UPDATE Z1 0 +2",
        "STATS 1",
        "STATS 0",
        "GOAL R -1",
        "QUERY ALL -1 ALL",
        "QUERY ALL 13 ALL",
        "RANK 0 0",
        "RANK 0 101",
        "HISTORY 0",
        "QUIT",
    ])
    emit("14_edge_single_and_ties", "boundary", "One-row statistics and duplicate amount ties", [
        "ADD E1 R N 777 3 5",
        "STATS 5",
        "STATS 0",
        "RANK 0 1",
        "ADD E2 R N 777 3 5",
        "ADD E3 Q N 777 1 5",
        "QUERY ALL 5 N",
        "RANK 5 2",
        "STATS 5",
        "DEL E1",
        "STATS 5",
        "QUIT",
    ])


def control_cases():
    emit("15_cf_early_exits", "control_flow", "Guard clauses, unknown commands, QUIT truncation", [
        "ADD",
        "ADD S1 R1",
        "UPDATE S1",
        "QUERY",
        "STATS 1 2",
        "RANK 0",
        "HISTORY",
        "NOPE",
        "ADD S1 R1 N 100 1 1",
        "UPDATE S1 200 2",
        "QUERY ALL 0 ALL",
        "QUIT",
        "ADD S9 R9 N 999 9 9",
        "STATS 0",
        "QUIT",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Filter loops, ranking clamps, undo drain", [
        "ADD L1 R1 N 10 1 1",
        "ADD L2 R2 S 20 2 1",
        "ADD L3 R1 N 30 3 2",
        "ADD L4 R2 S 40 4 2",
        "ADD L5 R3 E 50 5 3",
        "QUERY ALL 1 ALL",
        "QUERY ALL 0 S",
        "RANK 0 1",
        "RANK 0 99",
        "STATS 2",
        "HISTORY 20",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "HISTORY 1",
        "QUERY ALL 0 ALL",
        "QUIT",
    ])


def error_cases():
    emit("17_err_syntax_args", "error_handling", "Arity failures for every command", [
        "ADD S1 R1 N 100 1",
        "ADD S1 R1 N 100 1 1 9",
        "UPDATE S1 100",
        "UPDATE S1 100 2 3",
        "DEL",
        "DEL S1 S2",
        "GOAL R1",
        "GOAL R1 10 20",
        "QUERY ALL 0",
        "QUERY ALL 0 N X",
        "RANK 0",
        "RANK 0 2 3",
        "STATS",
        "STATS 0 1",
        "HISTORY",
        "HISTORY 2 3",
        "UNDO 1",
        "QUIT",
    ])
    emit("18_err_domain_recovery", "error_handling", "Bad scalars then valid recovery commands", [
        "ADD S1 R1 N 100 1 1",
        "ADD S1 R1 N 100 1 1",
        "ADD bad! R1 N 100 1 1",
        "ADD S2 R@ N 100 1 1",
        "ADD S3 R1 N abc 1 1",
        "ADD S4 R1 N 100 xyz 1",
        "ADD S5 R1 N 100 1 z",
        "UPDATE missing 10 1",
        "UPDATE S1 ten 1",
        "UPDATE S1 10 -1",
        "DEL missing",
        "GOAL R1 nan",
        "GOAL R1 -4",
        "QUERY R1 0 ALL",
        "ADD S2 R1 N 300 2 1",
        "UPDATE S1 250 4",
        "QUERY ALL 0 ALL",
        "RANK 0 2",
        "STATS 0",
        "QUIT",
    ])
    emit("21_err_mixed_recovery", "error_handling", "Unknown/lowercase commands, empty undo, duplicates", [
        "add S1 R1 N 1 1 1",
        "Add S2 R1 N 1 1 1",
        "BOGUS",
        "ADD S3 R1 N 5 1 1",
        "ADD S3 R1 N 6 1 1",
        "UNDO",
        "UNDO",
        "QUERY ALL 0 ALL",
        "GOAL R1 10",
        "GOAL R1 20",
        "HISTORY 5",
        "UNDO",
        "RANK 0 2",
        "DEL S3",
        "DEL S3",
        "ADD S3 R1 N 9 9 9",
        "QUERY ALL 0 ALL",
        "STATS 0",
        "QUIT",
    ])


def stress_cases():
    lines = []
    for i in range(1, 161):
        rep = "R%d" % (i % 12)
        region = "REG%d" % (i % 6)
        amount = (i * 37) % 9000000 + 50
        units = i % 40
        month = i % 12 + 1
        lines.append("ADD S%d %s %s %d %d %d" % (
            i, rep, region, amount, units, month))
    for r in range(12):
        lines.append("GOAL R%d %d" % (r, 500000 + r * 25000))
    for i in range(1, 121):
        amount = (i * 53) % 7000000 + 10
        lines.append("UPDATE S%d %d %d" % (i, amount, i % 50))
    for i in range(0, 60):
        month = i % 12 + 1
        region = "REG%d" % (i % 6)
        rep = "R%d" % (i % 12)
        if i % 3 == 0:
            lines.append("QUERY ALL %d ALL" % month)
        elif i % 3 == 1:
            lines.append("QUERY %s 0 %s" % (rep, region))
        else:
            lines.append("QUERY ALL 0 %s" % region)
    for i in range(0, 50):
        month = i % 12
        lines.append("RANK %d %d" % (month, i % 8 + 1))
    for i in range(0, 30):
        lines.append("STATS %d" % (i % 12))
    for i in range(150, 190):
        lines.append("DEL S%d" % i)
    for i in range(0, 30):
        lines.append("UNDO")
    for i in range(0, 30):
        lines.append("HISTORY %d" % (i % 6 + 1))
    for i in range(0, 20):
        lines.append("UPDATE S%d %d %d" % (80 + i, 1000 + i, i))
    for i in range(0, 12):
        lines.append("RANK %d 12" % (i % 12))
    lines.append("STATS 0")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", "160 sales plus 500 interleaved aggregate commands", lines)

    churn = []
    for i in range(1, 121):
        churn.append("ADD C%d R%d Z%d %d %d %d" % (
            i, i % 9, i % 4, i * 11, i % 7, i % 12 + 1))
    churn.append("GOAL R0 100000")
    churn.append("GOAL R1 300000")
    for i in range(0, 90):
        sid = "C%d" % (i % 40 + 1)
        if i % 5 == 0:
            churn.append("DEL %s" % sid)
        elif i % 5 == 1:
            churn.append("UNDO")
        elif i % 5 == 2:
            churn.append("UPDATE %s %d %d" % (sid, (i * 97) % 500000, i % 20))
        elif i % 5 == 3:
            churn.append("QUERY R%d 0 ALL" % (i % 9))
        else:
            churn.append("RANK %d 4" % (i % 12))
        if i % 10 == 0:
            churn.append("STATS %d" % (i % 12))
            churn.append("HISTORY 3")
    churn.append("UNDO")
    churn.append("UNDO")
    churn.append("STATS 0")
    churn.append("QUERY ALL 0 ALL")
    churn.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", "Interleaved create/update/delete/undo churn", churn)


def pipeline_case():
    emit("22_func_mixed_pipeline", "functional", "Cross-command goal/update/undo pipeline", [
        "ADD Q1 R1 N 400 4 1",
        "ADD Q2 R2 S 600 6 1",
        "GOAL R1 800",
        "GOAL R2 800",
        "RANK 1 2",
        "UPDATE Q1 1000 9",
        "RANK 1 2",
        "STATS 1",
        "HISTORY 3",
        "UNDO",
        "RANK 1 2",
        "DEL Q2",
        "STATS 1",
        "UNDO",
        "STATS 1",
        "QUERY ALL 1 ALL",
        "QUIT",
    ])


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    basic_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    pipeline_case()
    payload = {
        "schema_version": "2.0",
        "task_id": "p442_business_sales_performance_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(payload, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
