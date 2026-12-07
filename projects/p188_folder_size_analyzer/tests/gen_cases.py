"""Deterministic generator for the Folder Size Analyzer case suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
TASK = "p188_folder_size_analyzer"

rng = random.Random(2026)
CASES_LIST = []


def emit(cid, tag, lines, desc):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES_LIST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 5000 if tag == "stress" else 2000,
        "description": desc,
    })


def build_tree(lines, count, roots=8, base_size=0):
    built = []
    for i in range(1, count + 1):
        if i <= roots or i <= 2:
            lines.append("ADD %d - d%d %d %d" % (i, i, rng.randint(0, 40000) + base_size, rng.randint(0, 40)))
        else:
            if i % 3 == 0:
                pid = built[rng.randrange(len(built))]
            else:
                pid = built[rng.randrange(min(roots, len(built)))]
            lines.append("ADD %d %d f%d %d %d" % (i, pid, i, rng.randint(0, 40000) + base_size, rng.randint(0, 40)))
        built.append(i)
    return built


def case_smoke():
    lines = [
        "ADD 1 - root 1200 5",
        "ADD 2 1 docs 300 4",
        "ADD 3 1 media 8000 2",
        "",
        "STAT 1",
        "AGG",
    ]
    emit("01_smoke_basic", "smoke", lines, "Small tree plus stat and aggregate rollup")

    lines = [
        "ADD 10 - vault 4000 8",
        "ADD 11 10 photos 2500 40",
        "ADD 12 10 notes 120 3",
        "UPD 11 3000 44",
        "TOP 2",
        "DEL 11",
        "UNDO",
        "STAT 10",
        "AGG",
        "QUIT",
    ]
    emit("02_smoke_workflow", "smoke", lines, "Add, update, rank, delete, undo workflow")


def case_functional():
    lines = ["ADD 1 - disk 5000 12"]
    chain = 1
    for depth in range(2, 8):
        lines.append("ADD %d %d lvl%d %d %d" % (depth, chain, depth, depth * 100, depth))
        chain = depth
    lines.append("ADD 20 1 side 40 2")
    lines.append("ADD 21 2 deepside 7 1")
    for fid in (1, 2, 7, 20, 21):
        lines.append("STAT %d" % fid)
    lines.append("TOP 4")
    emit("03_func_add_tree", "functional", lines, "Deep chain creation with rollup verification")

    lines = [
        "ADD 1 - root 1000 10",
        "ADD 2 1 a 200 2",
        "ADD 3 2 b 300 3",
        "STAT 1",
        "UPD 3 1000 9",
        "STAT 1",
        "STAT 2",
        "UPD 2 5 1",
        "STAT 1",
        "UPD 1 1 1",
        "STAT 1",
    ]
    emit("04_func_update_rollup", "functional", lines, "Repeated updates propagate to every ancestor")

    lines = [
        "ADD 1 - root 900 3",
        "ADD 2 1 keep 100 1",
        "ADD 3 1 drop 400 4",
        "ADD 4 3 inner 50 1",
        "ADD 5 4 leaf 25 1",
        "DEL 3",
        "STAT 1",
        "TOP 5",
        "AGG",
        "STAT 3",
        "ADD 6 1 after 60 2",
        "TOP 2",
    ]
    emit("05_func_delete_subtree", "functional", lines, "Subtree deletion removes descendants and reports")

    lines = ["ADD 1 - root 10 1", "ADD 2 1 x 20 2", "ADD 3 1 y 30 3"]
    for _ in range(4):
        lines.append("UNDO")
        lines.append("AGG")
    lines.append("UNDO")
    emit("06_func_undo_add", "functional", lines, "Undo chain of adds down to empty history")

    lines = [
        "ADD 1 - root 700 7",
        "ADD 2 1 sub 300 3",
        "UPD 2 950 4",
        "STAT 1",
        "DEL 2",
        "STAT 1",
        "UNDO",
        "STAT 1",
        "UNDO",
        "STAT 1",
        "UNDO",
        "STAT 1",
        "UNDO",
    ]
    emit("07_func_undo_update_delete", "functional", lines, "Interleaved update/delete undo replay")


def case_ranking():
    lines = [
        "ADD 1 - root 100 1",
        "ADD 2 1 beta 200 2",
        "ADD 3 1 alpha 200 2",
        "ADD 4 1 gamma 200 2",
        "ADD 5 1 zulu 200 2",
        "TOP 2",
        "TOP 4",
        "TOP 10",
        "UPD 1 0 0",
        "TOP 3",
    ]
    emit("08_func_top_rank_ties", "functional", lines, "Equal totals resolved by ascending path")

    lines = [
        "ADD 1 - root 500 5",
        "ADD 2 1 a 0 0",
        "ADD 3 1 b 100 1",
        "ADD 4 1 c 250 2",
        "ADD 5 1 d 500 3",
        "ADD 6 1 e 501 4",
        "RANGE 0 0",
        "RANGE 100 250",
        "RANGE 500 500",
        "RANGE 0 1000",
        "RANGE 400 200",
    ]
    emit("09_func_range_scan", "functional", lines, "Inclusive own-size band scans with ordering")

    lines = ["ADD %d - f%d %d %d" % (i, i, i * 10, i) for i in range(1, 11)]
    lines.append("AGG")
    lines.append("ADD 11 - big 5000 1")
    lines.append("AGG")
    lines.append("RANGE 50 50")
    lines.append("TOP 3")
    emit("10_func_agg_stats", "functional", lines, "Mean, median and outlier thresholds tracked")


def case_boundary():
    lines = ["", "   ", "\t", "AGG", "TOP 5", "RANGE 0 0", "  STAT 1  "]
    emit("11_edge_empty", "boundary", lines, "Whitespace-only input with empty-state queries")

    lines = [
        "ADD 1 - root 0 0",
        "ADD 2 1 a 10 1",
        "ADD 3 1 b 20 2",
        "ADD 4 1 c 30 3",
        "AGG",
        "RANGE 10 10",
        "RANGE 10 11",
        "RANGE 9 10",
        "RANGE 0 9",
        "TOP 1",
        "UPD 2 0 0",
        "AGG",
        "RANGE 0 0",
    ]
    emit("12_edge_thresholds", "boundary", lines, "Exact band equality and outlier threshold sweep")

    lines = [
        "ADD 1 - zero 0 0",
        "ADD 2 1 tiny 1 1",
        "ADD 3 1 huge 2000000000 2000000000",
        "ADD -4 - neg -5 -5",
        "ADD 5 1 negsize -1 0",
        "STAT 3",
        "AGG",
        "UPD 3 0 0",
        "AGG",
        "TOP 3",
        "RANGE 0 2000000000",
    ]
    emit("13_edge_zero_neg_extremes", "boundary", lines, "Zero values, negatives rejected, extreme magnitudes")

    lines = [
        "ADD 1 - only 42 1",
        "STAT 1",
        "TOP 1",
        "AGG",
        "UNDO",
        "AGG",
        "ADD 5 - alpha 7 1",
        "ADD 6 - beta 7 1",
        "ADD 7 - gamma 3 1",
        "TOP 3",
        "RANGE 7 7",
    ]
    emit("14_edge_single_and_ties", "boundary", lines, "Single record then full tie on size and total")


def case_control():
    lines = [
        "QUIT",
        "ADD 1 - never 1 1",
        "AGG",
    ]
    emit("15_cf_early_exits", "control_flow", lines, "QUIT short-circuits before later commands")

    lines = ["ADD 1 - root 10 1"]
    for i in range(2, 8):
        lines.append("   ADD %d 1 c%d %d %d   " % (i, i, i * 5, i))
    lines.append("")
    lines.append("\t")
    lines.append("agg")
    lines.append("top 3")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.extend(["UNDO"] * 8)
    lines.append("stat 1")
    emit("16_cf_loop_continue_break", "control_flow", lines, "Blank lines, casing, padding and undo drain")


def case_errors():
    lines = [
        "ADD 1 - root 10 1",
        "ADD 2 1 onlyfour 5",
        "ADD",
        "UPD 2 5",
        "DEL",
        "STAT",
        "STAT 1 2",
        "TOP",
        "TOP -1",
        "TOP two",
        "RANGE 1",
        "RANGE 5 -5",
        "ADD x - name 1 1",
        "ADD 3 1 bad/name 1 1",
        "ADD 4 1 trailing 1 1 extra",
        "AGG extra",
        "UNDO last",
        "STAT 1",
    ]
    emit("17_err_syntax_args", "error_handling", lines, "Malformed arity, types and signs followed by recovery")

    lines = [
        "ADD 1 - root 100 2",
        "ADD 2 1 sub 50 1",
        "ADD 1 1 twin 10 1",
        "ADD 3 1 sub 10 1",
        "ADD 4 9 orphan 10 1",
        "ADD 0 - zeroid 10 1",
        "ADD 3 - other 10 1",
        "STAT 2",
        "ADD 4 2 recovered 75 3",
        "STAT 4",
        "TOP 3",
        "DEL 2",
        "DEL 2",
        "ADD 5 1 after 20 1",
        "UNDO",
        "UNDO",
        "AGG",
    ]
    emit("18_err_domain_recovery", "error_handling", lines, "Duplicate id/path, missing parent then recovery")


def case_stress():
    lines = []
    built = build_tree(lines, 220, roots=10)
    for _ in range(150):
        lines.append("STAT %d" % built[rng.randrange(len(built))])
    for _ in range(100):
        lines.append("TOP %d" % rng.randint(1, 12))
    for _ in range(80):
        low = rng.randint(0, 30000)
        lines.append("RANGE %d %d" % (low, low + rng.randint(0, 20000)))
    for _ in range(40):
        lines.append("UPD %d %d %d" % (built[rng.randrange(len(built))], rng.randint(0, 90000), rng.randint(0, 60)))
    for _ in range(20):
        lines.append("AGG")
    for _ in range(20):
        lines.append("UNDO")
    for _ in range(10):
        lines.append("REDRAW 1")
    emit("19_stress_scale", "stress", lines, "220 folder tree with 420 mixed reporting queries")

    lines = []
    seed = build_tree(lines, 60, roots=6)
    parent_of = {i: 0 for i in range(1, 7)}
    for i in range(7, 61):
        found = False
        for line in lines:
            if line.startswith("ADD %d " % i):
                parent_of[i] = int(line.split()[2])
                found = True
        if not found:
            parent_of[i] = 1
    undo_log = []
    live = list(seed)
    for step in range(220):
        pick = rng.random()
        if pick < 0.36:
            fid = 1000 + step
            if len(live) < 300:
                pid = live[rng.randrange(len(live))]
                lines.append("ADD %d %d churn%d %d %d" % (fid, pid, step, rng.randint(0, 9000), rng.randint(0, 9)))
                parent_of[fid] = pid
                live.append(fid)
                undo_log.append(("A", [fid]))
        elif pick < 0.58:
            fid = live[rng.randrange(len(live))]
            lines.append("UPD %d %d %d" % (fid, rng.randint(0, 9000), rng.randint(0, 9)))
            undo_log.append(("U", [fid]))
        elif pick < 0.78:
            leaves = [x for x in live if not any(parent_of.get(y) == x for y in live)]
            if len(leaves) > 0:
                fid = leaves[rng.randrange(len(leaves))]
                rows = [x for x in live if x == fid]
                for x in live:
                    p = parent_of.get(x, 0)
                    steps = 0
                    while p != 0 and steps < 40:
                        if p == fid:
                            rows.append(x)
                            break
                        p = parent_of.get(p, 0)
                        steps += 1
                lines.append("DEL %d" % fid)
                for x in rows:
                    if x in live:
                        live.remove(x)
                undo_log.append(("D", [(x, parent_of.get(x, 0)) for x in rows]))
        elif pick < 0.90:
            lines.append("UNDO")
            if len(undo_log) > 0:
                kind, rows = undo_log.pop()
                if kind == "A":
                    for x in rows:
                        if x in live:
                            live.remove(x)
                elif kind == "D":
                    for x, p in rows:
                        parent_of[x] = p
                        if x not in live:
                            live.append(x)
        else:
            lines.append("TOP %d" % rng.randint(1, 6))
            lines.append("RANGE %d %d" % (rng.randint(0, 4000), rng.randint(4000, 9000)))
    emit("20_stress_adversarial_churn", "stress", lines, "Interleaved add/update/delete/undo with queries")


def case_capacity():
    lines = ["ADD %d - c%d 1 1" % (i, i) for i in range(1, 514)]
    lines.append("AGG")
    lines.append("TOP 2")
    lines.append("STAT 513")
    emit("21_edge_capacity", "boundary", lines, "Capacity ceiling of 512 live folders enforced")


def main():
    os.makedirs(CASES, exist_ok=True)
    case_smoke()
    case_functional()
    case_ranking()
    case_boundary()
    case_control()
    case_errors()
    case_stress()
    case_capacity()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


main()
