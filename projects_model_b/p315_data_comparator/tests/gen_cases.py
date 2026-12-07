#!/usr/bin/env python3
"""Deterministic 22-case suite for the Model-B comparator cohort."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
ROWS = []


def add(cid, tag, lines, description, timeout=2000):
    text = "\n".join(lines) + "\n"
    (CASES / f"{cid}.in").write_text(text, encoding="utf-8")
    ROWS.append({
        "id": cid,
        "tag": tag,
        "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def upsert(ds, row, values):
    return f"UPSERT {ds} {row} {','.join(str(value) for value in values)}"


add("01_smoke_basic", "smoke", [
    "REGISTER alpha 3",
    upsert("alpha", "r1", [1, 2, 3]),
    upsert("alpha", "r2", [4, 5, 6]),
    "REPORT alpha",
    upsert("alpha", "r1", [1, 9, 3]),
    "COMPARE alpha alpha",
    "EXIT",
], "register, insert, update, report and self-compare")

add("02_smoke_workflow", "smoke", [
    "REGISTER left 2", "REGISTER right 2",
    upsert("left", "a", [10, 20]), upsert("right", "a", [10, 25]),
    upsert("left", "b", [-3, 4]), upsert("right", "c", [-3, 4]),
    "COMPARE left right", "FILTER left 1 GE 0",
    "REMOVE left b", "ROLLBACK left 1", "REPORT left", "QUIT",
], "comparison, filter, removal and rollback in one workflow")

add("03_func_register_upsert", "functional", [
    "REGISTER sales 4", "REGISTER audit 1",
    upsert("sales", "north", [7, -2, 0, 14]),
    upsert("sales", "south", [9, 3, -5, 8]),
    upsert("audit", "only", [-100]),
    "REPORT sales", "REPORT audit", "FILTER sales 2 LT 0", "EXIT",
], "all seven commands are introduced through valid state setup")

add("04_func_update_journal", "functional", [
    "REGISTER stock 2", upsert("stock", "row1", [5, 5]),
    upsert("stock", "row1", [5, 5]), upsert("stock", "row1", [5, 8]),
    upsert("stock", "row2", [1, 1]), "ROLLBACK stock 1",
    "REPORT stock", "ROLLBACK stock 2", "REPORT stock", "EXIT",
], "SAME suppresses journal writes; UPDATE and NEW are reversible")

add("05_func_remove_rollback", "functional", [
    "REGISTER q 2", upsert("q", "a", [1, 2]), upsert("q", "b", [3, 4]),
    "REMOVE q a", "REPORT q", "ROLLBACK q 1", "REPORT q",
    "REMOVE q b", "REMOVE q nope", "ROLLBACK q 1", "REPORT q", "EXIT",
], "remove is journaled and a missing row recovers without a crash")

add("06_func_compare_basic", "functional", [
    "REGISTER c1 3", "REGISTER c2 3",
    upsert("c1", "a", [10, 20, 30]), upsert("c2", "a", [10, 18, 30]),
    upsert("c1", "b", [1, 2, 3]), upsert("c2", "b", [4, 2, 3]),
    upsert("c1", "c", [0, 0, 0]), upsert("c2", "c", [-1, 1, 0]),
    "COMPARE c1 c2", "COMPARE c2 c1", "EXIT",
], "multi-column difference counts and asymmetric comparison")

add("07_func_compare_alignment", "functional", [
    "REGISTER west 2", "REGISTER east 2",
    upsert("west", "k1", [8, 8]), upsert("west", "k2", [1, 1]),
    upsert("west", "k3", [2, 2]), upsert("east", "k2", [1, 9]),
    upsert("east", "k4", [2, 2]), upsert("east", "k5", [3, 3]),
    "COMPARE west east", "EXIT",
], "common-row alignment and only-left/only-right accounting")

filter_ops = ["LT", "LE", "EQ", "NE", "GE", "GT"]
add("08_func_filter_ops", "functional", [
    "REGISTER probes 2", upsert("probes", "neg", [-4, 0]),
    upsert("probes", "zero", [0, 1]), upsert("probes", "pos", [7, 2]),
    *[f"FILTER probes 1 {op} 0" for op in filter_ops],
    "FILTER probes 2 EQ 1", "EXIT",
], "every predicate operator and 1-based column selection")

add("09_func_filter_sort", "functional", [
    "REGISTER z 2", upsert("z", "zz", [5, 1]), upsert("z", "a", [5, 2]),
    upsert("z", "m", [5, 3]), upsert("z", "A", [5, 4]),
    upsert("z", "0", [5, 5]), upsert("z", "_", [5, 6]),
    "FILTER z 1 EQ 5", "REPORT z", "EXIT",
], "filter output follows ASCII row-id order rather than insertion order")

add("10_func_report_stats", "functional", [
    "REGISTER stats 3", upsert("stats", "r1", [-8, 0, 10]),
    upsert("stats", "r2", [0, 4, -10]), upsert("stats", "r3", [8, -4, 30]),
    upsert("stats", "r4", [2, 8, 40]), "REPORT stats", "EXIT",
], "min/max, scaled mean and median, MAD and outlier rollups")

add("11_func_rollback_chain", "functional", [
    "REGISTER chain 2", upsert("chain", "a", [1, 1]),
    upsert("chain", "a", [2, 2]), upsert("chain", "b", [3, 3]),
    "REMOVE chain a", "UPSERT chain b 4,4", "ROLLBACK chain 1",
    upsert("chain", "c", [5, 5]), "ROLLBACK chain 3", "REPORT chain",
    "ROLLBACK chain 99", "REPORT chain", "EXIT",
], "multi-step inverse replay and over-large rollback clamping")

add("12_edge_empty", "boundary", [
    "REGISTER empty 2", "REPORT empty", "FILTER empty 1 EQ 0",
    "REGISTER other 2", "COMPARE empty other", "ROLLBACK empty 0",
    "ROLLBACK empty 1", "EXIT",
], "empty reports, empty filters, empty comparisons and empty journals")

add("13_edge_thresholds", "boundary", [
    "REGISTER edge 1", upsert("edge", "m1", [-1]), upsert("edge", "z", [0]),
    upsert("edge", "p1", [1]),
    *[f"FILTER edge 1 {op} 0" for op in filter_ops],
    "FILTER edge 1 LE -1", "FILTER edge 1 GE 1", "REPORT edge", "EXIT",
], "strict and inclusive comparisons around an exact zero threshold")

add("14_edge_zero_neg_extremes", "boundary", [
    "REGISTER extremes 2", upsert("extremes", "min", [-1000000000, 1000000000]),
    upsert("extremes", "minuszero", [-0, 0]), upsert("extremes", "minuszero", [0, -0]),
    upsert("extremes", "max", [1000000000, -1000000000]),
    "REPORT extremes", "FILTER extremes 1 LT 0", "FILTER extremes 2 EQ 0",
    "COMPARE extremes extremes", "EXIT",
], "signed extremes, negative zero normalization and exact deltas")

add("15_edge_single_and_ties", "boundary", [
    "REGISTER one 1", "REGISTER two 1", upsert("one", "tie", [4]),
    upsert("two", "tie", [4]), "COMPARE one two", "FILTER one 1 EQ 4",
    "REPORT one", "UPSERT one tie 5", "ROLLBACK one 1", "REPORT one",
    "EXIT",
], "single-row ties, equal medians and a one-entry rollback")

rng = RNG
lines = ["REGISTER cf 2"]
for idx in range(10):
    lines.extend(["", "  ", upsert("cf", f"k{9 - idx}", [idx, idx * idx])])
lines.extend(["NOPE", "FILTER cf 9 EQ 0", "REPORT cf", "FILTER cf 1 NE 3"])
add("16_cf_early_exits", "control_flow", lines + ["EXIT", "UPSERT cf late 1,2"],
    "blank-line skipping, unknown-command recovery and EXIT short-circuit")

lines = ["REGISTER loop 2"]
for idx in range(24):
    if idx % 3 == 0:
        lines.append(upsert("loop", f"r{idx:02d}", [idx, -idx]))
    elif idx % 3 == 1:
        lines.append(f"FILTER loop 1 {filter_ops[idx % 6]} {idx}")
    else:
        lines.append("REMOVE loop absent")
lines.extend(["REPORT loop", "QUIT"])
add("17_cf_loop_continue_break", "control_flow", lines,
    "alternating insert/filter/miss branches keep the loop alive until QUIT")

add("18_cf_guard_clauses", "control_flow", [
    "REGISTER guard 3", "FILTER guard 0 EQ 1", "FILTER guard 4 EQ 1",
    "UPSERT guard row2 1,2", "UPSERT guard row3 1,2,3,4",
    upsert("guard", "good", [1, 2, 3]), "FILTER guard 3 EQ 3",
    "ROLLBACK guard 0", "REPORT guard", "EXIT",
], "early-return guards for bounds and shape errors with recovery")

add("19_err_syntax_args", "error_handling", [
    "REGISTER", "REGISTER bad-id! 2", "REGISTER dup 0", "REGISTER dup 9",
    "UPSERT", "UPSERT ghost r 1,2", "UPSERT dup r 1", "UPSERT dup r 1,x",
    "REMOVE dup", "ROLLBACK dup nope", "FILTER dup 1 XX 0", "REPORT",
    "UNKNOWN 1 2", "REGISTER recovered 1", "REPORT recovered", "EXIT",
], "arity, identifier, numeric, shape and command errors then recovery")

add("20_err_domain_recovery", "error_handling", [
    "REGISTER left 2", "REGISTER right 3", "UPSERT left a 1,2",
    "COMPARE left right", "COMPARE left missing", "ROLLBACK left 1",
    "REMOVE left a", "ROLLBACK left 1", "REPORT left",
    "UPSERT left b 3,4", "ROLLBACK left 2", "REPORT left", "EXIT",
], "domain errors followed by valid operations, undo and re-report")

lines = ["REGISTER s0 3", "REGISTER s1 3", "REGISTER s2 3"]
for idx in range(520):
    ds = f"s{idx % 3}"
    row = f"r{idx % 140:03d}"
    vals = [rng.randint(-1000, 1000) for _ in range(3)]
    lines.append(upsert(ds, row, vals))
    if idx % 45 == 44:
        lines.extend([f"REPORT {ds}", f"FILTER {ds} 2 GT 0", f"COMPARE s0 s1"])
lines.extend(["REPORT s2", "EXIT"])
add("21_stress_scale", "stress", lines,
    "scale run with 520 randomized upserts and periodic aggregate queries")

lines = ["REGISTER churn0 2", "REGISTER churn1 2", "REGISTER churn2 2"]
for idx in range(150):
    row = f"x{idx % 25:02d}"
    if idx % 4 == 0:
        lines.append(f"REMOVE churn{idx % 3} {row}")
        lines.append(f"ROLLBACK churn{idx % 3} 1")
    elif idx % 4 == 1:
        lines.append(upsert(f"churn{idx % 3}", row, [idx, -idx]))
        lines.append(f"FILTER churn{idx % 3} 1 LE 0")
    elif idx % 4 == 2:
        lines.append(upsert(f"churn{idx % 3}", row, [idx + 1, idx - 1]))
        lines.append(f"ROLLBACK churn{idx % 3} 2")
    else:
        lines.append(f"COMPARE churn{idx % 3} churn{(idx + 1) % 3}")
lines.extend(["REPORT churn0", "REPORT churn1", "EXIT"])
add("22_stress_adversarial_churn", "stress", lines,
    "interleaved create, update, remove, rollback and query churn cycles")

(CASES.mkdir(parents=True, exist_ok=True))
manifest = {
    "schema_version": "2.0",
    "task_id": "p315_data_comparator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ROWS,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(ROWS)} cases")
