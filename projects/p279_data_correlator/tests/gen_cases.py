"""Deterministic generator for the Data Correlator conformance suite."""

import json
import os
import random
import shutil

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(2026)
CASES_META = []


def emit(cid, tag, lines, description):
    CASES_META.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines))
        if lines:
            handle.write("\n")


def points(ds_id, rows):
    out = []
    for x, y in rows:
        out.append("ADD %s %d %d" % (ds_id, x, y))
    return out


def build_smoke():
    lines = ["CREATE alpha series_a"]
    lines += points("alpha", [(1, 2), (2, 4), (3, 6), (4, 8)])
    lines += ["CORR alpha", "STATS alpha", "LIST", "QUIT"]
    emit("01_smoke_basic", "smoke", lines, "Create, append, correlate, stats, list")

    lines = ["CREATE a ph", "CREATE b ph"]
    lines += points("a", [(1, 3), (2, 6), (3, 9)])
    lines += points("b", [(1, 9), (2, 6), (3, 3)])
    lines += ["TOP 2", "RANGE a 2 9", "DEL b 2", "UNDO", "LIST", "QUIT"]
    emit("02_smoke_workflow", "smoke", lines, "Two datasets, ranking, window, undo")


def build_functional():
    lines = ["CREATE p pos", "CREATE q neg", "CREATE z flat"]
    lines += points("p", [(1, 2), (2, 5), (3, 9), (4, 14), (5, 20)])
    lines += points("q", [(1, 20), (2, 15), (3, 11), (4, 6), (5, 2)])
    lines += points("z", [(1, 7), (2, 7), (3, 7)])
    lines += ["CORR p", "CORR q", "CORR z", "QUIT"]
    emit("03_func_pearson", "functional", lines, "Pearson sign and degenerate variance")

    lines = ["CREATE t1 tie", "CREATE t2 mono", "CREATE t3 anti"]
    lines += points("t1", [(1, 5), (5, 4), (5, 3), (9, 2), (9, 1)])
    lines += points("t2", [(1, 1), (2, 8), (3, 27), (4, 64), (5, 125)])
    lines += points("t3", [(1, 125), (2, 64), (3, 27), (4, 8), (5, 1)])
    lines += ["CORR t1", "CORR t2", "CORR t3", "QUIT"]
    emit("04_func_spearman", "functional", lines, "Spearman ties and monotone transforms")

    lines = ["CREATE r1 tie_a", "CREATE r2 tie_b", "CREATE r3 tie_c"]
    lines += points("r1", [(-3, -6), (-1, -2), (1, 2), (3, 6)])
    lines += points("r2", [(3, 6), (1, 2), (-1, -2), (-3, -6)])
    lines += points("r3", [(1, 4), (2, 8), (3, 12), (4, 16)])
    lines += ["TOP 5", "TOP 1", "TOP 2", "LIST", "QUIT"]
    emit("05_func_ranking_tiebreak", "functional", lines, "Ranking by |pearson| then id")

    lines = ["CREATE u1 undo_a"]
    lines += points("u1", [(1, 1), (2, 2), (3, 3)])
    lines += ["CREATE u2 undo_b", "ADD u2 4 9", "DELETE u1 1", "QUIT"]
    emit("06_func_undo_chain", "functional", lines, "Undo stack with malformed trailing command")

    lines = ["CREATE m mid"]
    lines += points("m", [(10, 1), (20, 2), (30, 3), (40, 4)])
    lines += ["DEL m 2", "DEL m 2", "UNDO", "UNDO", "RANGE m 0 100", "QUIT"]
    emit("07_func_delete_restore", "functional", lines, "Delete middle twice then undo restores order")

    lines = ["CREATE w win"]
    lines += points("w", [(-100, 5), (-50, 4), (0, 3), (50, 2), (100, 1)])
    lines += ["RANGE w -50 0", "RANGE w -100 100", "RANGE w 60 90",
              "RANGE w 100 100", "QUIT"]
    emit("08_func_range_scan", "functional", lines, "Inclusive x-window scans and empty window")

    lines = ["CREATE s stat", "CREATE e empty"]
    lines += points("s", [(-7, 3), (-3, 5), (0, 1), (2, 9), (9, -4)])
    lines += ["STATS s", "STATS e", "CORR e", "QUIT"]
    emit("09_func_stats", "functional", lines, "Signed means and scaled variance plus empty dataset")

    lines = ["CREATE c1 churn", "CREATE c2 churn"]
    lines += points("c1", [(1, 1), (2, 4), (3, 9), (4, 16)])
    lines += points("c2", [(1, 16), (2, 9), (3, 4), (4, 1)])
    lines += ["DEL c1 1", "ADD c1 5 25", "UNDO", "UNDO", "TOP 4",
              "STATS c1", "LIST", "QUIT"]
    emit("10_func_cross_state", "functional", lines, "Interleaved mutations, undo and re-query")


def build_boundary():
    emit("11_edge_empty", "boundary", [],
         "Empty stdin terminates quietly")

    lines = ["CREATE b limit", "CREATE b2 limit2"]
    lines += points("b", [(-100, -100), (-100, 100), (100, -100), (100, 100)])
    lines += ["ADD b 101 0", "ADD b -101 0", "RANGE b -100 100",
              "DEL b 4", "DEL b 5", "DEL b 0", "STATS b", "QUIT"]
    emit("12_edge_thresholds", "boundary", lines,
         "Exact coordinate bounds versus off-by-one rejects")

    lines = ["CREATE n neg", "CREATE one solo"]
    lines += points("n", [(-9, 9), (-5, 5), (0, 0), (4, -4), (8, -8)])
    lines += points("one", [(0, 0)])
    lines += ["CORR n", "CORR one", "STATS n", "STATS one", "TOP 3", "QUIT"]
    emit("13_edge_zero_neg_extremes", "boundary", lines,
         "Negatives, origin point and single-point guard errors")

    lines = ["CREATE two pair", "CREATE same flat", "CREATE rev pair"]
    lines += points("two", [(1, 1), (2, 2)])
    lines += points("same", [(5, 5), (5, 5), (5, 5)])
    lines += points("rev", [(-1, 1), (-1, 1)])
    lines += ["CORR two", "CORR same", "CORR rev", "TOP 1", "LIST", "QUIT"]
    emit("14_edge_single_and_ties", "boundary", lines, "n=2 pairs, duplicates and full ties")


def build_control():
    lines = ["ADD ghost 1 1", "DEL ghost 1", "CREATE ghost g", "CORR ghost",
             "CREATE g2 g2", "ADD g2 -3 -3", "ADD g2 0 0", "ADD g2 3 3",
             "CORR g2", "UNDO", "CORR g2", "QUIT", "CREATE late never"]
    emit("15_cf_early_exits", "control_flow", lines,
         "Guard clauses, repeated early returns and QUIT before tail")

    lines = ["CREATE f flow"]
    for i in range(-20, 21):
        lines.append("ADD f %d %d" % (i, i * i % 97))
    lines += ["RANGE f -3 3", "RANGE f -100 -90", "RANGE f 0 0",
              "DEL f 41", "DEL f 1", "RANGE f -100 100", "QUIT"]
    emit("16_cf_loop_continue_break", "control_flow", lines,
         "Window scans exercising continue/skip branches and deletions")


def build_errors():
    lines = ["CREATE", "CREATE only", "CREATE x y z", "CREATE 9bad ok",
             "CREATE ok ok", "CREATE ok again", "ADD", "ADD ok 1",
             "ADD ok 1 1 1", "ADD ok 1.5 2", "ADD ok +1 2",
             "ADD missing 1 1", "DEL ok x", "DEL missing 1",
             "RANGE ok 1", "RANGE ok a b", "TOP", "TOP 0", "TOP 999",
             "UNDO", "NOTACMD 1", "QUIT"]
    emit("17_err_syntax_args", "error_handling", lines,
         "Malformed arity, tokens, names and numeric forms")

    lines = ["CREATE d ok", "ADD d 1 1", "ADD d 2 4", "DEL d 3", "DEL d -1",
             "DEL d 1", "DEL d 1", "DEL d 1", "UNDO", "UNDO", "UNDO",
             "STATS d", "CORR d", "ADD d 3 9", "UNDO", "UNDO",
             "CREATE d dup", "UNDO", "LIST", "QUIT"]
    emit("18_err_domain_recovery", "error_handling", lines,
         "Domain errors followed by valid recovery and undo replay")


def build_stress():
    lines = []
    names = ["s%d" % i for i in range(1, 9)]
    for name in names:
        lines.append("CREATE %s stress_%s" % (name, name))
    for step in range(560):
        name = names[RNG.randrange(len(names))]
        pick = RNG.randrange(100)
        if pick < 62:
            x = RNG.randint(-100, 100)
            y = (3 * x + RNG.randint(-9, 9)) // 2
            lines.append("ADD %s %d %d" % (name, x, y))
        elif pick < 70:
            lines.append("DEL %s %d" % (name, RNG.randint(1, 12)))
        elif pick < 76:
            lines.append("UNDO")
        elif pick < 86:
            lo = RNG.randint(-100, 60)
            lines.append("RANGE %s %d %d" % (name, lo, lo + RNG.randint(0, 40)))
        elif pick < 94:
            lines.append("STATS %s" % name)
        else:
            lines.append("TOP %d" % RNG.randint(1, 9))
    lines += ["LIST", "TOP 8", "QUIT"]
    emit("19_stress_scale", "stress", lines, "560 mixed operations over eight datasets")

    lines = ["CREATE k1 churn", "CREATE k2 churn", "CREATE k3 churn"]
    for i in range(30):
        x = i - 15
        for name in ("k1", "k2", "k3"):
            lines.append("ADD %s %d %d" % (name, x, (x * (i % 5 + 1)) % 101))
    for step in range(420):
        name = "k%d" % (step % 3 + 1)
        pick = step % 7
        if pick == 0:
            lines.append("DEL %s %d" % (name, step % 9 + 1))
        elif pick == 1:
            lines.append("UNDO")
        elif pick == 2:
            lines.append("ADD %s %d %d" % (name, step % 101 - 50, (step * 3) % 101 - 50))
        elif pick == 3:
            lines.append("CORR %s" % name)
        elif pick == 4:
            lines.append("TOP 3")
        elif pick == 5:
            lines.append("RANGE %s -20 %d" % (name, step % 30))
        else:
            lines.append("LIST")
    lines += ["STATS k1", "STATS k2", "STATS k3", "QUIT"]
    emit("20_stress_adversarial_churn", "stress", lines,
         "Interleaved add/delete/undo/correlate churn")


def main():
    if os.path.isdir(CASES):
        shutil.rmtree(CASES)
    os.makedirs(CASES)
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p279_data_correlator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_META,
    }
    path = os.path.join(ROOT, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_META))


if __name__ == "__main__":
    main()
