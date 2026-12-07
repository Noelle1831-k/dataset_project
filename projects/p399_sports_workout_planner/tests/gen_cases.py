"""Generate deterministic protocol cases and the test manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def emit(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    if not lines or lines[-1] != "QUIT":
        if tag != "boundary" or case_id != "11_edge_empty":
            lines = lines + ["QUIT"]
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_cases():
    cases = []
    cases.append(emit(
        "01_smoke_basic", "smoke", "Initialize and inspect a short plan",
        ["INIT RUN CUT 180", "ADD A1 STRENGTH 3 10 40 30",
         "ADD B1 CARDIO 2 20 0 25", "LOG A1 25 6",
         "QUERY LIST", "QUERY STATS", "QUIT"]))
    cases.append(emit(
        "02_smoke_workflow", "smoke", "Exercise every primary command",
        ["INIT CYCLE ENDURANCE 240", "ADD C1 CARDIO 4 20 0 40",
         "ADD M1 MOBILITY 2 10 0 15", "UPDATE C1 5 25 5 45",
         "LOG C1 90 7", "QUERY TOP 2", "UNDO", "QUERY LIST CARDIO",
         "QUERY TIPS", "QUERY STATS", "QUIT"]))
    cases.append(emit(
        "03_func_add_update", "functional", "Creation and numeric updates",
        ["INIT SWIM BULK 200", "ADD A1 STRENGTH 4 8 60 35",
         "ADD B1 CARDIO 3 30 0 20", "ADD C1 MOBILITY 2 12 0 18",
         "UPDATE A1 5 6 70 40", "UPDATE B1 4 35 2 22",
         "UPDATE C1 3 15 1 20", "QUERY LIST", "QUERY TOP 3", "QUIT"]))
    cases.append(emit(
        "04_func_log_progress", "functional", "Repeated session logging and accumulating score",
        ["INIT RUN BULK 300", "ADD S1 STRENGTH 4 10 30 40",
         "ADD C1 CARDIO 2 25 0 30", "LOG S1 32 6", "LOG S1 40 8",
         "LOG C1 50 5", "LOG C1 60 7", "QUERY LIST",
         "QUERY STATS", "QUERY TOP 2", "UNDO", "QUERY STATS", "QUIT"]))
    cases.append(emit(
        "05_func_remove_undo", "functional", "Removal followed by exact rollback",
        ["INIT HIIT CUT 160", "ADD A1 STRENGTH 3 12 20 25",
         "ADD B1 CARDIO 3 18 0 20", "ADD C1 MOBILITY 2 8 0 12",
         "REMOVE B1", "QUERY LIST", "UNDO", "QUERY LIST",
         "UNDO", "QUERY LIST", "QUIT"]))
    cases.append(emit(
        "06_func_rank_ties", "functional", "Multi-key ranking with score and duration ties",
        ["INIT SWIM RECOVERY 300", "ADD T1 CARDIO 5 0 0 30",
         "ADD T2 CARDIO 5 0 0 10", "ADD T3 CARDIO 2 0 0 10",
         "ADD S1 STRENGTH 5 0 10 30", "ADD S2 STRENGTH 1 0 20 30",
         "LOG T3 0 1", "QUERY TOP 10", "QUERY TOP 2",
         "QUERY TOP 0", "QUERY TOP 1001", "QUIT"]))
    cases.append(emit(
        "07_func_filter_types", "functional", "Type filters against the shared store",
        ["INIT RUN CUT 150", "ADD A1 STRENGTH 3 10 20 25",
         "ADD A2 CARDIO 2 20 0 30", "ADD A3 MOBILITY 2 10 0 12",
         "ADD A4 STRENGTH 4 8 35 20", "ADD A5 CARDIO 3 15 0 18",
         "QUERY LIST STRENGTH", "QUERY LIST CARDIO",
         "QUERY LIST MOBILITY", "QUERY LIST", "QUIT"]))
    cases.append(emit(
        "08_func_stats_aggregate", "functional", "Aggregate totals, average, progress and top",
        ["INIT STRENGTH BULK 250", "ADD A1 STRENGTH 5 5 80 50",
         "ADD A2 CARDIO 4 20 0 40", "ADD A3 MOBILITY 3 12 0 20",
         "LOG A1 25 8", "LOG A2 60 6", "LOG A3 30 4",
         "UPDATE A2 5 25 0 45", "QUERY STATS", "QUERY TIPS", "QUIT"]))
    cases.append(emit(
        "09_func_tips_goal", "functional", "Goal-dependent load caps and recovery guidance",
        ["INIT HIIT RECOVERY 300", "QUERY TIPS", "ADD A1 CARDIO 3 15 0 20",
         "LOG A1 45 9", "QUERY STATS", "UNDO", "QUERY STATS", "QUIT"]))
    cases.append(emit(
        "10_func_cross_state", "functional", "Interleaved updates, logs and rollback across records",
        ["INIT CYCLE ENDURANCE 220", "ADD A1 CARDIO 2 20 0 30",
         "ADD B1 STRENGTH 3 8 40 25", "LOG A1 45 6",
         "UPDATE B1 4 10 45 30", "LOG B1 38 7", "REMOVE A1",
         "QUERY LIST", "UNDO", "QUERY STATS", "UPDATE A1 3 25 0 35",
         "UNDO", "UNDO", "QUERY LIST", "QUIT"]))
    cases.append(emit(
        "11_edge_empty", "boundary", "Empty and whitespace-only stdin", []))
    cases.append(emit(
        "12_edge_thresholds", "boundary", "Exact minimum and maximum accepted values",
        ["INIT RUN BULK 10000", "ADD MIN STRENGTH 1 0 0 1",
         "ADD MAX MOBILITY 20 500 500 600", "LOG MIN 0 1",
         "LOG MIN 5000 10", "UPDATE MIN 20 500 500 600",
         "QUERY LIST", "QUERY TOP 1", "QUERY STATS",
         "QUERY TOP 1000", "QUIT"]))
    cases.append(emit(
        "13_edge_zero_neg_extremes", "boundary", "Zero values and negative rejection paths",
        ["INIT CYCLE CUT 1", "ADD Z0 CARDIO 1 0 0 -5",
         "ADD Z1 CARDIO -2 0 0 1", "ADD Z2 MOBILITY 1 -2 0 1",
         "ADD Z3 CARDIO 1 0 0 1", "LOG Z3 0 1",
         "LOG Z3 -1 5", "LOG Z3 0 11", "QUERY STATS", "QUERY TOP 1", "QUIT"]))
    cases.append(emit(
        "14_edge_single_and_ties", "boundary", "Single records, equal scores and oversized K",
        ["INIT SWIM RECOVERY 299", "ADD T1 CARDIO 5 0 0 30",
         "ADD T2 CARDIO 5 0 0 10", "ADD T3 CARDIO 2 0 0 10",
         "ADD S1 STRENGTH 5 0 10 30", "ADD S2 STRENGTH 1 0 20 30",
         "LOG T3 0 1", "QUERY TOP 10", "QUERY TIPS", "QUIT"]))
    cases.append(emit(
        "15_cf_early_exits", "control_flow", "Guards, invalid quit form and recovery",
        ["QUERY STATS", "QUERY TOP 1", "QUIT NOW",
         "INIT RUN CUT 100", "ADD A1 STRENGTH 2 5 10 15",
         "QUERY TOP 0", "QUERY TOP 1", "QUIT"]))
    cases.append(emit(
        "16_cf_loop_continue_break", "control_flow", "Blank lines, continue-style recovery and repeated undo",
        ["", "   ", "NOPE", "INIT RUN BULK 180", "ADD A1 STRENGTH 3 8 20 20",
         "ADD B1 CARDIO 2 15 0 15", "", "UPDATE A1 4 8 25 22",
         "LOG B1 30 5", "LOG A1 20 4", "UNDO", "UNDO", "QUERY LIST",
         "BADCMD", "LOG B1 25 6", "QUERY STATS", "UNDO", "QUERY STATS",
         "QUERY TOP 2", "QUIT"]))
    cases.append(emit(
        "17_err_syntax_args", "error_handling", "Malformed arity, ids, numbers and queries",
        ["BOGUS", "INIT", "INIT RUN", "INIT run cut 100",
         "INIT RUN CUT 12x", "INIT RUN CUT 0", "INIT RUN CUT 1 2",
         "ADD X1 STRENGTH 3 10 40 30", "INIT RUN CUT 100",
         "ADD A1 STRENGTH 3 10 40 30 extra", "ADD A1 STRENGTH 3 10 40 30",
         "ADD A1 STRENGTH 3 10 40 30", "ADD lower CARDIO 2 10 0 10",
         "ADD A2 BOGUS 2 10 0 10", "ADD A3 CARDIO 0 10 0 10",
         "LOG A1 10 0", "LOG A1 10 11", "QUERY TOP", "QUERY TOP x",
         "QUERY BOGUS", "QUERY LIST BOGUS", "QUIT x", "QUERY LIST", "QUIT"]))
    cases.append(emit(
        "18_err_domain_recovery", "error_handling", "Domain errors followed by valid commands",
        ["INIT BADSPORT CUT 100", "INIT RUN WRONG 100", "INIT RUN CUT -4",
         "INIT RUN CUT 10000", "ADD A1 STRENGTH 4 10 40 30",
         "LOG A1 30 0", "UPDATE A1 0 10 40 30", "UPDATE Z9 3 10 40 30",
         "LOG Z9 20 5", "ADD A2 CARDIO 2 20 0 25", "LOG A2 40 8",
         "REMOVE Z9", "UNDO", "UNDO", "UNDO", "QUERY LIST",
         "QUERY STATS", "ADD A1 CARDIO 1 5 0 5", "QUERY TOP 1", "QUIT"]))
    lines = ["INIT RUN BULK 400"]
    for i in range(80):
        kind = ("STRENGTH", "CARDIO", "MOBILITY")[i % 3]
        lines.append("ADD S%03d %s %d %d %d %d" % (
            i, kind, 1 + i % 8, i % 30, i % 40, 10 + i % 50))
    for i in range(500):
        ex = "S%03d" % ((i * 7) % 80)
        if i % 4 == 0:
            lines.append("LOG %s %d %d" % (ex, 10 + i % 60, 1 + i % 8))
        elif i % 4 == 1:
            lines.append("UPDATE %s %d %d %d %d" % (
                ex, 1 + i % 9, i % 35, i % 50, 8 + i % 55))
        elif i % 4 == 2:
            lines.append("QUERY TOP %d" % (1 + i % 10))
        else:
            lines.append("UNDO")
    lines.append("QUERY STATS")
    cases.append(emit(
        "19_stress_scale", "stress", "Large deterministic scale workload",
        lines + ["QUIT"]))
    churn = ["INIT HIIT CUT 500"]
    for i in range(70):
        churn.append("ADD N%03d CARDIO %d %d 0 %d" % (
            i, 1 + i % 6, i % 30, 5 + i % 40))
    active = ["N%03d" % i for i in range(70)]
    for i in range(480):
        ex = active[(i * 11) % len(active)]
        op = i % 6
        if op == 0:
            churn.append("LOG %s %d %d" % (ex, i % 80, 1 + i % 10))
        elif op == 1:
            churn.append("UPDATE %s %d %d %d %d" % (
                ex, 1 + i % 10, i % 40, i % 20, 5 + i % 60))
        elif op == 2:
            churn.append("REMOVE %s" % ex)
            if ex in active:
                active.remove(ex)
        elif op == 3:
            churn.append("UNDO")
        elif op == 4:
            churn.append("QUERY LIST")
        else:
            churn.append("QUERY TOP 3")
        if i % 17 == 0 and len(active) > 2:
            active.append("N%03d" % (100 + i))
            churn.append("ADD N%03d MOBILITY 2 8 0 12" % (100 + i))
    cases.append(emit(
        "20_stress_adversarial_churn", "stress", "Interleaved creates, deletes, updates, logs, undo and queries",
        churn + ["QUERY STATS", "QUIT"]))
    return cases


def main():
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p399_sports_workout_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
