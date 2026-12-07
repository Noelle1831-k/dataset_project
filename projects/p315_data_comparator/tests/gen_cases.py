"""Deterministic generator for the Data Comparator semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

CASES = []


def add_case(cid, tag, lines, desc):
    CASES.append({
        "id": cid,
        "tag": tag,
        "text": "\n".join(lines) + ("\n" if lines else ""),
        "desc": desc,
    })


def create(name, cols):
    return "CREATE %s %d" % (name, cols)


def add(name, row, vals):
    return "ADD %s %d %s" % (name, row, " ".join(str(v) for v in vals))


def make_vals(rnd, cols, lo=-500, hi=500):
    return [rnd.randint(lo, hi) for _ in range(cols)]


# 01 smoke -------------------------------------------------------------
add_case("01_smoke_basic", "smoke", [
    "CREATE alpha 3",
    "ADD alpha 1 10 20 30",
    "ADD alpha 2 7 8 9",
    "STATS alpha",
    "DUMP alpha",
], "Create one set, insert two rows, read statistics and dump.")

add_case("02_smoke_workflow", "smoke", [
    "CREATE base 2",
    "ADD base 1 100 200",
    "ADD base 2 300 400",
    "CREATE test 2",
    "ADD test 1 100 250",
    "ADD test 2 290 400",
    "COMPARE base test",
    "RANK base test 1 5",
], "Two sets compared and ranked end to end.")

# 03..10 functional ----------------------------------------------------
add_case("03_func_create_add", "functional", [
    "CREATE ds_a 4",
    "ADD ds_a 3 1 2 3 4",
    "ADD ds_a 1 -1 -2 -3 -4",
    "ADD ds_a 2 0 0 0 0",
    "DUMP ds_a",
    "CREATE ds_b 1",
    "ADD ds_b 9 42",
    "DUMP ds_b",
], "Creation, out-of-order row insertion and ascending dump.")

add_case("04_func_update_delete", "functional", [
    "CREATE edit 3",
    "ADD edit 2 5 5 5",
    "ADD edit 4 6 6 6",
    "SET edit 2 1 500",
    "SET edit 4 3 -500",
    "DEL edit 2",
    "DUMP edit",
    "STATS edit",
], "Cell updates and row deletion mutate the live data set.")

add_case("05_func_undo_rollback", "functional", [
    "CREATE hist 2",
    "ADD hist 1 10 20",
    "ADD hist 2 30 40",
    "SET hist 1 1 999",
    "DEL hist 2",
    "UNDO 2",
    "DUMP hist",
    "UNDO 3",
    "DUMP hist",
    "STATS hist",
], "Multi-step undo replays snapshots and restores earlier state.")

add_case("06_func_compare_multi_column", "functional", [
    "CREATE left 4",
    "ADD left 1 10 20 30 40",
    "ADD left 2 11 21 31 41",
    "ADD left 3 12 22 32 42",
    "CREATE right 4",
    "ADD right 1 10 25 30 44",
    "ADD right 2 9 21 31 41",
    "ADD right 3 12 22 32 42",
    "COMPARE left right",
    "COMPARE left left",
], "Column by column comparison, including an identical pair.")

add_case("07_func_diffs_filter", "functional", [
    "CREATE p 3",
    "ADD p 6 1 2 3",
    "ADD p 2 4 5 6",
    "ADD p 9 7 8 9",
    "ADD p 4 0 0 0",
    "CREATE q 3",
    "ADD q 6 1 2 3",
    "ADD q 2 4 9 6",
    "ADD q 9 7 1 9",
    "ADD q 4 2 0 0",
    "DIFFS p q 1",
    "DIFFS p q 2",
    "DIFFS p q 3",
], "Per-column discrepancy listing skips equal cells.")

add_case("08_func_rank_ties", "functional", [
    "CREATE ra 2",
    "ADD ra 1 0 0",
    "ADD ra 2 0 0",
    "ADD ra 3 0 0",
    "ADD ra 4 0 0",
    "CREATE rb 2",
    "ADD rb 1 7 0",
    "ADD rb 2 -7 0",
    "ADD rb 3 3 0",
    "ADD rb 4 7 0",
    "RANK ra rb 1 3",
    "RANK ra rb 1 10",
    "DIFFS ra rb 1",
], "Ranking by absolute delta with ascending row id tie-break.")

add_case("09_func_stats_aggregate", "functional", [
    "CREATE agg 3",
    "ADD agg 1 5 10 15",
    "ADD agg 2 -5 0 20",
    "ADD agg 3 7 7 7",
    "STATS agg",
    "SET agg 2 1 -20",
    "STATS agg",
    "DEL agg 3",
    "STATS agg",
], "Aggregate totals, truncated mean, extremes and distinct counts.")

add_case("10_func_cross_state", "functional", [
    "CREATE one 2",
    "ADD one 1 1 1",
    "ADD one 2 2 2",
    "CREATE two 2",
    "ADD two 1 1 5",
    "ADD two 2 2 2",
    "COMPARE one two",
    "SET one 2 2 9",
    "COMPARE one two",
    "UNDO",
    "COMPARE one two",
    "ADD two 3 -3 -3",
    "COMPARE one two",
    "STATS two",
], "Comparison results track later mutations and rollbacks.")

# 11..14 boundary ------------------------------------------------------
add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "\t\t",
    "",
], "Whitespace-only input produces no output and exit code zero.")

add_case("12_edge_thresholds", "boundary", [
    "CREATE wide 12",
    "ADD wide 1 1000000 -1000000 0 1 -1 2 -2 3 -3 4 -4 5",
    "ADD wide 2 1000000 -1000000 0 1 -1 2 -2 3 -3 4 -4 -5",
    "ADD wide 1000000 0 0 0 0 0 0 0 0 0 0 0 0",
    "RANK wide wide 12 50",
    "STATS wide",
    "SET wide 1 12 -1000000",
    "ADD wide 1 1 2 3 4 5 6 7 8 9 10 11 12",
    "DIFFS wide wide 12",
    "CREATE narrow 13",
], "Column limit 12, value extrema, row id 1000000 and k=50 bounds.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "CREATE z 3",
    "ADD z 1 -1000000 0 1000000",
    "ADD z 2 -5 -5 -5",
    "STATS z",
    "COMPARE z z",
    "SET z 2 2 -1000000",
    "STATS z",
    "RANK z z 2 2",
], "Zeros and negative extrema with truncation toward zero.")

add_case("14_edge_single_and_ties", "boundary", [
    "CREATE s 2",
    "ADD s 2 0 0",
    "ADD s 5 0 0",
    "ADD s 7 0 0",
    "ADD s 9 0 0",
    "CREATE r 2",
    "ADD r 2 4 0",
    "ADD r 5 -4 0",
    "ADD r 7 0 3",
    "ADD r 9 1 0",
    "DIFFS s r 1",
    "RANK s r 1 4",
    "COMPARE s r",
], "Single-column ties resolve by ascending row id.")

# 15..16 control flow --------------------------------------------------
add_case("15_cf_early_exits", "control_flow", [
    "CREATE guard 2",
    "ADD guard 1 1 1",
    "BOGUS payload",
    "SET guard 1 9 5",
    "ADD guard 1 2 2",
    "QUIT",
    "ADD guard 2 3 3",
    "STATS guard",
], "Guard clauses and QUIT stop later commands from running.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "CREATE scan 3",
    "ADD scan 1 0 0 0",
    "ADD scan 2 5 0 0",
    "ADD scan 3 0 0 0",
    "ADD scan 4 -5 0 9",
    "ADD scan 5 0 0 9",
    "CREATE mirror 3",
    "ADD mirror 1 0 0 0",
    "ADD mirror 2 0 0 0",
    "ADD mirror 3 0 0 0",
    "ADD mirror 4 5 0 0",
    "ADD mirror 5 0 0 0",
    "DIFFS scan mirror 1",
    "DIFFS scan mirror 2",
    "DIFFS scan mirror 3",
    "RANK scan mirror 3 2",
], "Equality short-circuits and zero deltas are skipped in scans.")

# 17..18 error handling ------------------------------------------------
add_case("17_err_syntax_args", "error_handling", [
    "CREATE",
    "CREATE bad-name! 2",
    "CREATE ok 2",
    "ADD ok",
    "ADD ok x 1 2",
    "ADD ok 0 1 2",
    "ADD ok 1 a 2",
    "ADD ok 1 2",
    "NOPE",
    "SET ok 1",
    "DEL",
    "UNDO zz",
    "STATS",
    "CREATE ok 2",
    "STATS ok",
], "Syntax, arity, identifier and unknown-command rejection.")

add_case("18_err_domain_recovery", "error_handling", [
    "ADD ghost 1 2 3",
    "COMPARE ghost ok",
    "CREATE ok 2",
    "ADD ok 1 1 2",
    "ADD ok 1 3 4",
    "SET ok 1 3 5",
    "DEL ok 2",
    "DEL ok 1",
    "UNDO 2",
    "DIFFS ok ok 2",
    "RANK ok ok 1 2",
    "COMPARE ok ok",
    "STATS ok",
    "UNDO 99",
    "STATS ok",
], "Domain errors are followed by valid recovery commands.")

# 19..20 stress --------------------------------------------------------
SCALE = ["CREATE s1 6", "CREATE s2 6", "CREATE s3 6", "CREATE s4 6"]
_rnd = random.Random(2026)
for _set in ("s1", "s2", "s3", "s4"):
    for _row in range(1, 21):
        SCALE.append(add(_set, _row, make_vals(_rnd, 6)))
for _step in range(560):
    _pick = _rnd.randrange(100)
    _set = "s%d" % _rnd.randint(1, 4)
    _row = _rnd.randint(1, 40)
    if _pick < 28:
        SCALE.append(add(_set, _row, make_vals(_rnd, 6)))
    elif _pick < 52:
        SCALE.append("SET %s %d %d %d" % (_set, _row, _rnd.randint(1, 6),
                                          _rnd.randint(-900, 900)))
    elif _pick < 66:
        SCALE.append("DEL %s %d" % (_set, _row))
    elif _pick < 74:
        SCALE.append("UNDO %d" % _rnd.randint(1, 3))
    elif _pick < 84:
        _a = "s%d" % _rnd.randint(1, 4)
        _b = "s%d" % _rnd.randint(1, 4)
        SCALE.append("COMPARE %s %s" % (_a, _b))
    elif _pick < 91:
        _a = "s%d" % _rnd.randint(1, 4)
        _b = "s%d" % _rnd.randint(1, 4)
        SCALE.append("RANK %s %s %d %d" % (_a, _b, _rnd.randint(1, 6),
                                           _rnd.randint(1, 8)))
    elif _pick < 96:
        SCALE.append("STATS " + _set)
    else:
        _a = "s%d" % _rnd.randint(1, 4)
        _b = "s%d" % _rnd.randint(1, 4)
        SCALE.append("DIFFS %s %s %d" % (_a, _b, _rnd.randint(1, 6)))
SCALE.append("DUMP s1")
SCALE.append("DUMP s2")
SCALE.append("STATS s3")
SCALE.append("STATS s4")
SCALE.append("QUIT")
add_case("19_stress_scale", "stress", SCALE,
         "644 deterministic commands over four wide data sets.")

CHURN = ["CREATE c1 4", "CREATE c2 4"]
for _row in range(1, 16):
    CHURN.append(add("c1", _row, make_vals(_rnd, 4, -1000, 1000)))
    CHURN.append(add("c2", _row, make_vals(_rnd, 4, -1000, 1000)))
for _step in range(400):
    _pick = _rnd.randrange(100)
    _a = "c1" if _rnd.randrange(2) == 0 else "c2"
    _b = "c1" if _rnd.randrange(2) == 0 else "c2"
    _row = _rnd.randint(1, 25)
    if _pick < 24:
        CHURN.append(add(_a, _row, make_vals(_rnd, 4, -1000, 1000)))
    elif _pick < 42:
        CHURN.append("SET %s %d %d %d" % (_a, _row, _rnd.randint(1, 4),
                                          _rnd.randint(-2000, 2000)))
    elif _pick < 56:
        CHURN.append("DEL %s %d" % (_a, _row))
    elif _pick < 70:
        CHURN.append("UNDO")
    elif _pick < 78:
        CHURN.append("COMPARE %s %s" % (_a, _b))
    elif _pick < 86:
        CHURN.append("RANK %s %s %d %d" % (_a, _b, _rnd.randint(1, 4),
                                           _rnd.randint(1, 4)))
    elif _pick < 93:
        CHURN.append("STATS " + _a)
    else:
        CHURN.append("DIFFS %s %s %d" % (_a, _b, _rnd.randint(1, 4)))
CHURN.append("COMPARE c1 c2")
CHURN.append("DUMP c1")
CHURN.append("UNDO 4")
CHURN.append("STATS c2")
add_case("20_stress_adversarial_churn", "stress", CHURN,
         "408 interleaved add/update/delete/undo/query churn commands.")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    for item in CASES:
        fname = item["id"] + ".in"
        path = os.path.join(CASES_DIR, fname)
        with open(path, "w", encoding="utf-8") as fh:
            fh.write(item["text"])
        cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + fname,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["desc"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p315_data_comparator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
