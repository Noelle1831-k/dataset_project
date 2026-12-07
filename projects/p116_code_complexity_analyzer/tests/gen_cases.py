"""Deterministic generator for the 22-case semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)

CASES = []


def add(ident, name, loc, branches, loops, depth, dupes):
    return "ADD %s %s %d %d %d %d %d" % (
        ident, name, loc, branches, loops, depth, dupes)


def emit(case_id, tag, lines, description):
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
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


def smoke_cases():
    emit("01_smoke_basic", "smoke", [
        add("s1", "simple_fn", 30, 1, 1, 0, 2),
        "COMPUTE s1",
        "STATS",
        "QUIT",
    ], "Minimal add/compute/stats round trip.")

    emit("02_smoke_workflow", "smoke", [
        "  ",
        add("w2", "worker_b", 240, 6, 2, 3, 12),
        add("w1", "worker_a", 120, 2, 1, 1, 4),
        "TOP 2",
        "QUERY 0 10",
        "UPDATE w1 branches 9",
        "TOP 2",
        "STATS",
    ], "Add two snippets, rank, filter and update.")


def functional_cases():
    emit("03_func_add_compute", "functional", [
        add("c1", "alpha", 120, 3, 2, 1, 5),
        "COMPUTE c1",
        add("c2", "beta", 980, 11, 6, 7, 40),
        "COMPUTE c2",
        add("c3", "gamma", 40, 0, 0, 0, 0),
        "COMPUTE c3",
        add("c4", "delta", 500, 12, 4, 4, 25),
        "COMPUTE c4",
        "TOP 3",
        "QUIT",
    ], "Every grade bucket plus the fixed hint order.")

    emit("04_func_update_fields", "functional", [
        add("u1", "updater", 250, 4, 2, 2, 10),
        "UPDATE u1 loc 399",
        "UPDATE u1 branches 12",
        "UPDATE u1 loops 4",
        "UPDATE u1 depth 4",
        "UPDATE u1 dupes 25",
        "COMPUTE u1",
        "UPDATE u1 branches 0",
        "UPDATE u1 loops 0",
        "UPDATE u1 depth 0",
        "UPDATE u1 dupes 0",
        "COMPUTE u1",
        "STATS",
    ], "Each mutable metric and its min/max boundaries.")

    emit("05_func_del_undo", "functional", [
        add("d1", "one", 100, 2, 1, 1, 5),
        add("d2", "two", 200, 5, 2, 2, 15),
        add("d3", "three", 300, 7, 3, 3, 20),
        "DEL d2",
        "COMPUTE d2",
        "UNDO",
        "COMPUTE d2",
        "DEL d1",
        "STATS",
        "UNDO",
        "DEL d1",
        "STATS",
        "TOP 5",
    ], "Delete, observe absence, undo the delete and re-delete.")

    emit("06_func_top_ranking", "functional", [
        add("r9", "dup_late", 100, 4, 1, 1, 10),
        add("r2", "dup_early", 100, 4, 1, 1, 10),
        add("r5", "mid", 800, 3, 1, 2, 5),
        add("r7", "heavy", 120, 20, 5, 6, 90),
        "TOP 10",
        "TOP 1",
        "TOP 3",
        "QUERY 100 200",
    ], "Ranking with score ties resolved by ascending id.")

    emit("07_func_query_filter", "functional", [
        add("q1", "flat", 50, 1, 0, 0, 3),
        add("q2", "light", 90, 2, 1, 1, 6),
        add("q3", "deep", 150, 4, 2, 5, 12),
        add("q4", "wide", 700, 15, 6, 2, 45),
        "QUERY 0 0",
        "QUERY 50 3",
        "QUERY 200 10",
        "QUERY 400 1",
        "QUERY 100000 1000",
        "QUERY 0 1000",
    ], "Score floors and depth ceilings including empty results.")

    emit("08_func_undo_chain", "functional", [
        add("h1", "chain_a", 80, 2, 1, 1, 4),
        add("h2", "chain_b", 400, 8, 3, 3, 18),
        "UPDATE h1 depth 6",
        "UPDATE h2 dupes 40",
        "DEL h1",
        "COMPUTE h1",
        "UNDO",
        "COMPUTE h1",
        "UNDO",
        "COMPUTE h2",
        "UNDO",
        "COMPUTE h1",
        "UNDO",
        "COMPUTE h1",
        "TOP 5",
    ], "LIFO rollback across add, update and delete actions.")

    emit("09_func_stats", "functional", [
        add("m1", "m1", 100, 0, 0, 0, 1),
        add("m2", "m2", 100, 0, 0, 0, 5),
        add("m3", "m3", 100, 0, 0, 0, 9),
        add("m4", "m4", 100, 1, 0, 1, 2),
        add("m5", "m5", 100, 2, 1, 2, 7),
        "STATS",
        "DEL m3",
        "STATS",
        "DEL m1",
        "STATS",
        "UNDO",
        "STATS",
    ], "Integer mean and median for odd and even populations.")

    emit("10_func_cross_state", "functional", [
        add("x1", "cross_a", 60, 1, 1, 0, 2),
        add("x2", "cross_b", 240, 5, 2, 2, 9),
        "TOP 2",
        "UPDATE x1 branches 10",
        "TOP 2",
        "DEL x2",
        "UNDO",
        "COMPUTE x2",
        "ADD x2 cross_c 500 9 4 4 30",
        "COMPUTE x2",
        "QUERY 0 4",
        "STATS",
    ], "Interleaved mutations, ranking and re-add after undo.")

    emit("21_func_rank_ties", "functional", [
        add("t4", "tie_four", 100, 2, 1, 1, 0),
        add("t1", "tie_one", 100, 2, 1, 1, 0),
        add("t3", "tie_three", 100, 2, 1, 1, 0),
        add("t2", "tie_two", 100, 2, 1, 1, 0),
        add("t0", "tie_zero", 100, 2, 1, 1, 0),
        "TOP 2",
        "TOP 5",
        "TOP 9",
        "TOp 2",
    ], "Five identical scores sorted purely by id, plus a bad command.")

    emit("22_func_stats_mixed", "functional", [
        add("g1", "grade_simple", 20, 0, 0, 0, 6),
        add("g2", "grade_low", 40, 0, 0, 0, 30),
        add("g3", "grade_medium", 60, 0, 0, 0, 60),
        add("g4", "grade_high", 90, 8, 0, 1, 5),
        add("g5", "grade_critical", 700, 10, 0, 4, 3),
        add("g6", "grade_critical_two", 700, 10, 0, 4, 3),
        "STATS",
        "TOP 2",
        "QUERY 90 200",
    ], "All five grade buckets, top-score tie and median of six.")


def boundary_cases():
    emit("11_edge_empty", "boundary", ["", "   ", "\t", "  \t  ", "QUIT"],
         "Empty and whitespace-only input terminates cleanly.")

    emit("12_edge_thresholds", "boundary", [
        add("b19", "score19", 10, 0, 0, 0, 9),
        "COMPUTE b19",
        add("b20", "score20", 10, 0, 0, 0, 10),
        "COMPUTE b20",
        add("b49", "score49", 10, 0, 0, 0, 39),
        "COMPUTE b49",
        add("b50", "score50", 10, 0, 0, 0, 40),
        "COMPUTE b50",
        add("b89", "score89", 10, 0, 0, 0, 79),
        "COMPUTE b89",
        add("b90", "score90", 10, 0, 0, 0, 80),
        "COMPUTE b90",
        add("b149", "score149", 10, 10, 0, 3, 3),
        "COMPUTE b149",
        add("b150", "score150", 10, 10, 0, 3, 4),
        "COMPUTE b150",
        add("h24", "dup24", 399, 0, 0, 0, 24),
        "COMPUTE h24",
        add("h25", "dup25", 400, 0, 0, 0, 25),
        "COMPUTE h25",
        add("l3", "loops3", 10, 0, 3, 3, 0),
        "COMPUTE l3",
        add("l4", "loops4", 10, 0, 4, 4, 0),
        "COMPUTE l4",
        "STATS",
    ], "Exact score-grade cutovers and hint thresholds.")

    emit("13_edge_zero_neg_extremes", "boundary", [
        add("z0", "zero_metrics", 1, 0, 0, 0, 0),
        "COMPUTE z0",
        "UPDATE z0 loc 100000",
        "UPDATE z0 branches 10000",
        "UPDATE z0 loops 10000",
        "UPDATE z0 depth 200",
        "COMPUTE z0",
        "ADD neg1 neg_depth 10 0 0 -1 0",
        "UPDATE z0 dupes -5",
        "UPDATE z0 loc 100001",
        "ADD big1 big 1000000000 0 0 0 0",
        "ADD big2 big 10 999999999999 0 0 0",
        "TOP 0",
        "QUERY -3 5",
        "COMPUTE z0",
    ], "Zero floor, maximum metrics and out-of-range negatives.")

    emit("14_edge_single_and_ties", "boundary", [
        add("one", "only", 5, 0, 0, 0, 0),
        "TOP 1",
        "QUERY 0 0",
        "STATS",
        "UNDO",
        "STATS",
        "TOP 1",
        "UNDO",
        "TOP 1",
        "QUERY 0 200",
        "STATS",
    ], "Single-element population, then undo to empty.")


def control_flow_cases():
    emit("15_cf_early_exits", "control_flow", [
        "ADD onlyone",
        "ADD bad$id name 1 0 0 0 0",
        "ADD ok1 name 10 0 0 0 0",
        "ADD ok1 name2 20 0 0 0 0",
        "",
        "COMPUTE missing",
        "UPDATE ok1",
        "UPDATE ok1 weird 4",
        "DEL ok1",
        "UNDO",
        "COMPUTE ok1",
        "FROBNICATE ok1",
        "STATS extra",
        "TOP",
        "QUERY 0",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
        "ADD never name 1 0 0 0 0",
    ], "Guard clauses, arity checks and QUIT short-circuit.")

    emit("16_cf_loop_continue_break", "control_flow", [
        add("k1", "loop_a", 100, 1, 1, 0, 1),
        add("k2", "loop_b", 100, 1, 1, 0, 1),
        "UPDATE k1 depth 4",
        "UPDATE k1 depth 0",
        "UPDATE k2 dupes 30",
        "UPDATE k2 dupes 0",
        "TOP 5",
        "QUERY 0 0",
        "QUERY 20 200",
        "DEL k1",
        "DEL k1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "TOP 5",
        "STATS",
    ], "Repeated mutations, exhausted undo stack and re-listing.")


def error_cases():
    emit("17_err_syntax_args", "error_handling", [
        "ADD a b",
        "ADD a b x 1 1 1 1",
        "ADD a b 10 1.5 1 1 1",
        "ADD a b 10 +1 -1 1 1",
        "ADD a b 10 1 1 1",
        "ADD a b 0 1 1 1 1",
        "ADD a b 10 1 1 201 1",
        "ADD a b 10 1 1 1 101",
        "ADD a b 99999999999 1 1 1 1",
        "UPDATE a depth",
        "UPDATE a depth 1x",
        "UPDATE a dupes 101",
        "TOP -1",
        "QUERY 5 -2",
        "ADD good g 10 1 1 1 1",
        "STATS",
    ], "Syntax, arity and range failures followed by recovery.")

    emit("18_err_domain_recovery", "error_handling", [
        add("e1", "existing", 100, 2, 1, 1, 5),
        add("e1", "duplicate", 200, 2, 1, 1, 5),
        "UPDATE ghost dupes 3",
        "DEL ghost",
        "COMPUTE ghost",
        "UNDO",
        "ADD e2 newtwo 150 3 2 2 8",
        "UPDATE e1 loc 0",
        "UPDATE e1 nope 4",
        "ADD e3 third 300 6 2 3 12",
        "TOP 2",
        "UNDO",
        "COMPUTE e3",
        "STATS",
    ], "Domain errors followed by successful recovery commands.")


def stress_cases():
    lines = []
    for idx in range(60):
        ident = "s%03d" % idx
        lines.append(add(ident, "mod%d" % (idx % 7), RNG.randint(20, 1200),
                         RNG.randint(0, 20), RNG.randint(0, 8),
                         RNG.randint(0, 9), RNG.randint(0, 100)))
    ids = ["s%03d" % idx for idx in range(60)]
    fields = ["loc", "branches", "loops", "depth", "dupes"]
    for step in range(440):
        pick = ids[RNG.randint(0, len(ids) - 1)]
        action = RNG.randint(0, 9)
        if action == 0:
            ident = "x%03d" % (step % 47)
            lines.append(add(ident, "extra", RNG.randint(10, 800),
                             RNG.randint(0, 15), RNG.randint(0, 6),
                             RNG.randint(0, 8), RNG.randint(0, 60)))
            ids.append(ident)
        elif action == 1:
            lines.append("DEL " + pick)
        elif action == 2:
            lines.append("UNDO")
        elif action == 3:
            lines.append("COMPUTE " + pick)
        elif action == 4:
            lines.append("TOP %d" % RNG.randint(1, 12))
        elif action == 5:
            lines.append("QUERY %d %d" % (RNG.randint(0, 250), RNG.randint(0, 8)))
        elif action == 6:
            lines.append("STATS")
        elif action == 7:
            lines.append("UPDATE %s %s %d" % (pick, fields[RNG.randint(0, 4)],
                                              RNG.randint(0, 40)))
        else:
            lines.append("ADD %s name%d 100 3 1 2 5" % (pick, step))
    lines.append("TOP 15")
    lines.append("STATS")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", lines,
         "600+ mixed commands over a growing snippet registry.")

    churn = []
    for idx in range(40):
        churn.append(add("c%03d" % idx, "churn%d" % idx, RNG.randint(30, 900),
                         RNG.randint(0, 18), RNG.randint(0, 7),
                         RNG.randint(0, 8), RNG.randint(0, 90)))
    fields = ["loc", "branches", "loops", "depth", "dupes"]
    for step in range(360):
        target = "c%03d" % RNG.randint(0, 39)
        mode = step % 6
        if mode == 0:
            churn.append("UPDATE %s %s %d" % (target, fields[step % 5],
                                              RNG.randint(0, 60)))
        elif mode == 1:
            churn.append("DEL " + target)
        elif mode == 2:
            churn.append("UNDO")
        elif mode == 3:
            churn.append("COMPUTE " + target)
        elif mode == 4:
            churn.append("QUERY %d %d" % (RNG.randint(0, 200),
                                          RNG.randint(0, 6)))
        else:
            churn.append("TOP %d" % RNG.randint(1, 6))
    churn.append("STATS")
    churn.append("TOP 12")
    churn.append("UNDO")
    churn.append("STATS")
    emit("20_stress_adversarial_churn", "stress", churn,
         "Interleaved add/update/del/undo/query churn with duplicate ids.")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p116_code_complexity_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
