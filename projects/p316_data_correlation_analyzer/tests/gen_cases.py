"""Deterministic generator for the 22-case semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p316_data_correlation_analyzer"
RNG = random.Random(2026)


def series(lines, name, group, points):
    lines.append("VAR %s %s" % (name, group))
    for index, value in points:
        lines.append("ADD %s %d %d" % (name, index, value))


def regression_points(offset, count, slope):
    return [(i, offset + slope * i) for i in range(count)]


def case_smoke_basic():
    lines = ["VAR alpha m1", "ADD alpha 0 5", "ADD alpha 1 9",
             "CORR alpha alpha", "LIST", "QUIT"]
    return lines


def case_smoke_workflow():
    lines = ["VAR alpha m1", "VAR beta m2", "VAR gamma m1"]
    series(lines, "alpha", "m1", [(0, 1), (1, 3), (2, 5), (3, 7)])
    series(lines, "beta", "m2", [(0, 8), (1, 6), (2, 4), (3, 2)])
    lines += ["CORR alpha beta", "RANK 3", "STATS", "MATRIX",
              "UNDO", "LIST m1", "QUIT"]
    return lines


def case_func_var_crud():
    lines = ["VAR s1 g", "VAR s2 g", "VAR s1 g", "VAR bad-name g",
             "VAR _ok g2", "LIST", "UNDO", "LIST", "QUIT"]
    return lines


def case_func_sample_crud():
    lines = ["VAR t g"]
    lines += ["ADD t 3 12", "ADD t 1 -4", "ADD t 9 0",
              "ADD t 3 40", "ADD t 0 7"]
    lines += ["RANGE t 0 20", "DEL t 3", "RANGE t 0 20",
              "DEL t 3", "ADD t 5 500", "RANGE t 0 20", "QUIT"]
    return lines


def case_func_list_filter():
    lines = ["VAR apple fruit", "VAR banana fruit", "VAR carrot veg",
             "VAR date fruit", "VAR endive veg"]
    series(lines, "apple", "fruit", [(0, 1), (1, 2)])
    series(lines, "banana", "fruit", [(0, -1), (1, -2), (2, -3)])
    series(lines, "carrot", "veg", [(0, 4)])
    series(lines, "date", "fruit", [(5, 10)])
    lines += ["LIST", "LIST fruit", "LIST veg", "LIST nut", "QUIT"]
    return lines


def case_func_range_scan():
    lines = ["VAR scan g"]
    for index in [40, 10, 25, 0, 99, 999, 7]:
        lines.append("ADD scan %d %d" % (index, index % 11 - 5))
    lines += ["RANGE scan 0 999", "RANGE scan 10 25", "RANGE scan 8 9",
              "RANGE scan 100 100", "RANGE scan 5 4", "QUIT"]
    return lines


def case_func_corr_positive():
    lines = []
    series(lines, "px", "market", regression_points(-20, 12, 7))
    series(lines, "py", "market", regression_points(15, 12, 5))
    lines += ["CORR px py", "CORR py px", "STATS", "MATRIX", "QUIT"]
    return lines


def case_func_corr_negative():
    lines = []
    series(lines, "down", "sig", [(i, 100 - 9 * i) for i in range(10)])
    series(lines, "up", "sig", [(i, -40 + 6 * i) for i in range(10)])
    series(lines, "flat", "sig", [(i, 3) for i in range(6)])
    lines += ["CORR down up", "CORR down flat", "CORR up flat",
              "STATS", "QUIT"]
    return lines


def case_func_rank_ties():
    lines = ["VAR aa g", "VAR ab g", "VAR ba g", "VAR bb g"]
    series(lines, "aa", "g", [(0, 1), (1, 2), (2, 3)])
    series(lines, "bb", "g", [(0, 3), (1, 2), (2, 1)])
    series(lines, "ab", "g", [(0, 5)])
    series(lines, "ba", "g", [(0, 2), (1, 2), (2, 2)])
    lines += ["RANK 2", "RANK 4", "RANK 9", "QUIT"]
    return lines


def case_func_undo_chain():
    lines = ["VAR u g", "ADD u 0 1", "ADD u 1 2", "ADD u 2 42",
             "VAR v g", "ADD v 0 -3", "DEL u 1"]
    lines += ["UNDO", "LIST", "UNDO", "UNDO", "LIST", "UNDO", "UNDO",
              "UNDO", "UNDO", "LIST", "QUIT"]
    return lines


def case_func_matrix_snapshot():
    lines = []
    series(lines, "m1", "a", [(0, 1), (1, 4), (2, 2), (3, 8)])
    series(lines, "m2", "a", [(0, 2), (1, 8), (2, 4), (3, 16)])
    series(lines, "m3", "b", [(0, 9), (1, 1), (2, 7), (3, 3)])
    lines += ["MATRIX", "STATS", "RANK 3", "CORR m1 m3", "QUIT"]
    return lines


def case_edge_empty():
    return ["", "   ", "\t", "   \t   ", ""]


def case_edge_thresholds():
    lines = []
    series(lines, "e3", "g", [(0, 0), (1, 1), (2, 2)])
    series(lines, "e2", "g", [(0, 0), (1, 1)])
    lines += ["CORR e3 e2", "ADD e3 3 3", "CORR e3 e2",
              "ADD e2 2 4", "CORR e3 e2", "VAR e4 g",
              "ADD e4 0 0", "ADD e4 1 1", "ADD e4 2 2", "CORR e4 e3",
              "RANK 1", "RANK 0", "QUIT"]
    return lines


def case_edge_zero_neg_extremes():
    lines = ["VAR neg g", "VAR pos g", "VAR zero g"]
    series(lines, "neg", "g", [(i, -500) for i in range(4)])
    series(lines, "pos", "g", [(i, 500) for i in range(4)])
    series(lines, "zero", "g", [(i, 0) for i in range(4)])
    lines += ["CORR neg pos", "CORR zero pos", "CORR neg zero",
              "ADD neg 1 -499", "ADD pos 1 499", "CORR neg pos",
              "RANK 5", "STATS", "QUIT"]
    return lines


def case_edge_single_and_ties():
    lines = ["VAR solo g", "ADD solo 0 5", "CORR solo solo", "RANK 3",
             "STATS", "VAR dual g", "ADD dual 0 -5", "STATS",
             "MATRIX", "QUIT"]
    return lines


def case_edge_bounds():
    lines = ["VAR b g"]
    lines += ["ADD b 0 500", "ADD b 1 -500", "ADD b 2 0",
              "ADD b 999 499", "ADD b 999 500"]
    lines += ["ADD b 1000 1", "ADD b -1 1", "ADD b 3 501", "ADD b 4 -501",
              "RANGE b 0 999", "RANGE b 1000 1001", "DEL b 999",
              "DEL b 998", "QUIT"]
    return lines


def case_cf_early_exits():
    lines = ["VAR cf g", "VAR cf g", "ADD cf 0 1", "ADD missing 0 1",
             "CORR cf cf", "CORR cf missing", "CORR missing cf",
             "UNDO", "UNDO", "UNDO", "LIST", "QUIT"]
    return lines


def case_cf_loop_break_continue():
    lines = []
    series(lines, "walk", "s", [(i, (i * 7) % 13) for i in range(16)])
    series(lines, "jump", "s", [(i, (i * 3 + 2) % 11) for i in range(16)])
    lines += ["RANGE walk 3 12", "RANGE walk 0 999", "RANK 1",
              "CORR walk jump", "MATRIX", "ADD walk 16 0",
              "DEL walk 16", "RANGE walk 13 16", "QUIT"]
    return lines


def case_err_syntax_args():
    lines = ["VAR", "VAR onlyname", "VAR a g extra", "ADD", "ADD a",
             "DEL a", "UNDO now", "QUIT now", "VAR a g"]
    lines += ["ADD a 1", "ADD a 1 2 3", "RANGE a 1", "RANK", "RANK 2 3",
              "LIST a b", "STATS extra", "MATRIX extra", "NOOP",
              "", "CORR a", "QUIT"]
    return lines


def case_err_domain_recovery():
    lines = ["VAR a g", "VAR a g", "ADD a x 1", "ADD a 1 y",
             "ADD a -1 2", "ADD a 1000 2", "ADD a 1 501",
             "ADD a 1 -501"]
    lines += ["VAR good g", "ADD good 0 1", "ADD good 1 4",
              "ADD good 2 9", "CORR good a", "DEL good 7",
              "CORR good good", "RANGE good 0 2", "LIST", "RANK 2",
              "UNDO", "STATS", "QUIT"]
    return lines


def case_stress_scale():
    lines = []
    names = []
    for i in range(24):
        name = "v%02d" % i
        names.append(name)
        lines.append("VAR %s grp%d" % (name, i % 3))
    for i, name in enumerate(names):
        count = 6 + (i % 9)
        for j in range(count):
            index = (j * 5 + i) % 997
            value = RNG.randint(-500, 500)
            lines.append("ADD %s %d %d" % (name, index, value))
    for step in range(220):
        pick = step % 8
        if pick == 0:
            lines.append("CORR %s %s" % (names[step % 24], names[(step * 7 + 3) % 24]))
        elif pick == 1:
            lines.append("RANK %d" % (1 + step % 20))
        elif pick == 2:
            lines.append("LIST grp%d" % (step % 4))
        elif pick == 3:
            lines.append("RANGE %s %d %d" % (names[step % 24], step % 100, step % 900 + 20))
        elif pick == 4:
            lines.append("STATS")
        elif pick == 5:
            lines.append("MATRIX")
        elif pick == 6:
            lines.append("UNDO")
        else:
            var = names[step % 24]
            lines.append("ADD %s %d %d" % (var, (step * 13 + 1) % 999, RNG.randint(-500, 500)))
    lines.append("QUIT")
    return lines


def case_stress_churn():
    lines = ["VAR keeper g", "VAR temp g"]
    for i in range(60):
        lines.append("ADD keeper %d %d" % (i % 40, RNG.randint(-250, 250)))
        if i % 5 == 0:
            lines.append("ADD temp %d %d" % (i, RNG.randint(-500, 500)))
        if i % 7 == 0:
            lines.append("DEL keeper %d" % ((i * 3) % 40))
        if i % 6 == 0:
            lines.append("UNDO")
        if i % 11 == 0:
            lines.append("CORR keeper temp")
        if i % 13 == 0:
            lines.append("RANGE keeper 0 %d" % (i * 2))
        if i % 17 == 0:
            lines.append("RANK 2")
        if i % 19 == 0:
            lines.append("ADD temp %d 900" % (i % 30))
        if i % 23 == 0:
            lines.append("STATS")
    lines += ["UNDO"] * 40 + ["UNDO", "UNDO", "LIST", "STATS", "QUIT"]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", case_smoke_basic,
     "Create one variable, add two samples and self-correlate."),
    ("02_smoke_workflow", "smoke", case_smoke_workflow,
     "Two correlated variables, ranking, stats, matrix and undo."),
    ("03_func_var_crud", "functional", case_func_var_crud,
     "Variable creation, duplicate rejection, name validation, undo."),
    ("04_func_sample_crud", "functional", case_func_sample_crud,
     "Sparse sample insertion, replacement, deletion and range scans."),
    ("05_func_list_filter", "functional", case_func_list_filter,
     "Listing all variables and filtering by group name."),
    ("06_func_range_scan", "functional", case_func_range_scan,
     "Range bounds, empty windows, inverted bounds and extremes."),
    ("07_func_corr_positive", "functional", case_func_corr_positive,
     "Positive correlation symmetry, stats and matrix output."),
    ("08_func_corr_negative", "functional", case_func_corr_negative,
     "Negative correlation and constant-series zero variance."),
    ("09_func_rank_ties", "functional", case_func_rank_ties,
     "Variance ranking with deterministic name tie-breaking and top-k."),
    ("10_func_undo_chain", "functional", case_func_undo_chain,
     "Nested undo/redo of var, add and delete transitions."),
    ("21_func_matrix_snapshot", "functional", case_func_matrix_snapshot,
     "Correlation matrix, stats and ranking over three variables."),
    ("11_edge_empty", "boundary", case_edge_empty,
     "Whitespace-only stdin yields no output and exit code zero."),
    ("12_edge_thresholds", "boundary", case_edge_thresholds,
     "Exact pair-count and rank-limit threshold sweeps."),
    ("13_edge_zero_neg_extremes", "boundary", case_edge_zero_neg_extremes,
     "Extreme +-500 values, zero variance and sign flips."),
    ("14_edge_single_and_ties", "boundary", case_edge_single_and_ties,
     "Single-sample variables, insufficient pairs and tie handling."),
    ("22_edge_bounds", "boundary", case_edge_bounds,
     "Index and value boundary acceptance/rejection at 0, 999 and 500."),
    ("15_cf_early_exits", "control_flow", case_cf_early_exits,
     "Early-return guards on duplicates, missing IDs and empty undo."),
    ("16_cf_loop_break_continue", "control_flow", case_cf_loop_break_continue,
     "Scan loops with filtered windows plus post-QUIT termination."),
    ("17_err_syntax_args", "error_handling", case_err_syntax_args,
     "Malformed arity and unknown commands followed by valid recovery."),
    ("18_err_domain_recovery", "error_handling", case_err_domain_recovery,
     "NaN-like tokens, out-of-range indices/values then full recovery."),
    ("19_stress_scale", "stress", case_stress_scale,
     "Twenty-four variables and 700+ deterministic commands."),
    ("20_stress_adversarial_churn", "stress", case_stress_churn,
     "Interleaved add/update/del/undo/query churn with mixed validity."),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, builder, description in CASES:
        text = "\n".join(builder()) + "\n"
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
