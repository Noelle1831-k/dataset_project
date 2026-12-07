"""Deterministic generator for the 22 semantic-preservation cases."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
MANIFEST = os.path.join(ROOT, "manifest.json")
TASK_ID = "p451_budgetoptimizerlite"

CASES_LIST = []


def emit(cid, tag, lines, desc):
    CASES_LIST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as fh:
        if len(lines) == 0:
            fh.write("\n")
        else:
            fh.write("\n".join(lines) + "\n")


def smoke_cases():
    emit("01_smoke_basic", "smoke", [
        "ADD inc1 income 250000 salary",
        "ADD exp1 expense 60000 food 50000 40",
        "LIST ALL",
        "STATS",
        "QUIT",
    ], "single income and expense, list plus aggregate report")

    emit("02_smoke_workflow", "smoke", [
        "# smoke workflow",
        "ADD a1 income 400000 salary 0 60",
        "ADD b1 expense 90000 rent 120000 80",
        "SET b1 amount 100000",
        "DEL a1",
        "UNDO 2",
        "RANK ALL 3",
        "LIST expense",
        "QUIT",
    ], "create, update, delete, undo and rank in one session")


def functional_cases():
    emit("03_func_create_list", "functional", [
        "ADD z9 income 100000 gift",
        "ADD a2 expense 25000 food 30000 20",
        "ADD m5 expense 45000 travel 40000 99",
        "ADD b3 income 70000 refund 0 1",
        "LIST ALL",
        "LIST income",
        "LIST expense",
        "QUIT",
    ], "ascending id ordering across mixed kinds")

    emit("04_func_update_fields", "functional", [
        "ADD x1 expense 5000 misc 4000 10",
        "SET x1 kind income",
        "LIST x1",
        "SET x1 amount 7777",
        "SET x1 cat bonus",
        "SET x1 goal 9000",
        "SET x1 prio 42",
        "SET x1 kind EXPENSE",
        "LIST ALL",
        "STATS",
        "QUIT",
    ], "every SET field including kind transitions affect derived balance")

    emit("05_func_delete_undo", "functional", [
        "ADD d1 expense 12000 food 15000 33",
        "ADD d2 income 30000 salary",
        "ADD d3 expense 3000 fun 2000 77",
        "DEL d2",
        "LIST ALL",
        "UNDO 1",
        "DEL d1",
        "DEL d1",
        "UNDO 2",
        "LIST ALL",
        "STATS",
        "QUIT",
    ], "delete, failed duplicate delete, multi step undo restore")

    emit("06_func_rank_tiebreak", "functional", [
        "ADD a1 expense 10000 cat1 0 50",
        "ADD a2 expense 10000 cat1 0 50",
        "ADD a3 expense 9000 cat1 1000 50",
        "ADD a4 expense 10000 cat1 0 51",
        "ADD a5 income 10000 cat1 0 50",
        "RANK ALL 2",
        "RANK expense 5",
        "RANK income 1",
        "RANK ALL 9",
        "QUIT",
    ], "score ties resolved by id, kind filtered ranking, topN clamped by pool")

    emit("07_func_list_filters", "functional", [
        "ADD f1 expense 500 cat 500 5",
        "ADD f2 expense 500 cat 400 6",
        "ADD f3 expense 600 cat2 500 7",
        "ADD f4 income 700 cat2 0 8",
        "LIST cat",
        "LIST cat2",
        "LIST ALL",
        "LIST nope",
        "QUIT",
    ], "category selector path and empty category result")

    emit("08_func_stats_aggregates", "functional", [
        "ADD i1 income 120000 salary",
        "ADD i2 income 80000 gift",
        "ADD e1 expense 30000 food 25000 60",
        "ADD e2 expense 40000 rent 50000 70",
        "ADD e3 expense 20000 food 20000 55",
        "ADD e4 expense 10000 travel 0 90",
        "STATS",
        "SET e4 amount 60000",
        "STATS",
        "QUIT",
    ], "totals, goal coverage, averages, medians and share basis points")

    emit("09_func_undo_chain", "functional", [
        "ADD u1 expense 1 a",
        "SET u1 amount 2",
        "SET u1 cat b",
        "SET u1 goal 3",
        "DEL u1",
        "ADD u2 income 4 c",
        "UNDO 6",
        "LIST ALL",
        "ADD u3 expense 5 d",
        "UNDO 3",
        "LIST ALL",
        "STATS",
        "QUIT",
    ], "inverse replay order across adds, sets, deletes")

    emit("10_func_cross_state", "functional", [
        "ADD k1 income 200000 pay 0 30",
        "ADD k2 expense 50000 food 60000 40",
        "SET k2 amount 61000",
        "RANK ALL 4",
        "DEL k1",
        "STATS",
        "UNDO 1",
        "RANK expense 1",
        "LIST food",
        "ADD k3 income 45000 side 0 90",
        "STATS",
        "QUIT",
    ], "state shared across rank, delete, undo and stats")

    emit("21_func_prio_extremes", "functional", [
        "ADD p1 expense 0 zero 0 1",
        "ADD p2 expense 0 zero 0 100",
        "ADD p3 income 0 zero 0 1",
        "ADD p4 income 7 zed 0 100",
        "RANK ALL 4",
        "SET p1 prio 100",
        "SET p2 prio 1",
        "RANK ALL 4",
        "STATS",
        "QUIT",
    ], "priority boundaries and zero amounts in ranking and stats")

    emit("22_func_median_even", "functional", [
        "ADD q1 expense 10 a 0 50",
        "ADD q2 expense 20 b 0 50",
        "ADD q3 expense 30 c 0 50",
        "ADD q4 expense 40 d 0 50",
        "ADD q5 income 5 x",
        "ADD q6 income 6 y",
        "STATS",
        "DEL q1",
        "STATS",
        "UNDO 1",
        "DEL q3",
        "STATS",
        "QUIT",
    ], "lower median for even and odd expense counts")


def boundary_cases():
    emit("11_edge_empty", "boundary", [
        "   ",
        "",
        "# only comments and blanks",
        "\t",
        "QUIT",
    ], "whitespace, blank lines and comments only")

    emit("12_edge_thresholds", "boundary", [
        "ADD t1 expense 500 goal 500 1",
        "ADD t2 expense 501 goal 500 100",
        "ADD t3 expense 499 goal 500 50",
        "ADD t4 expense 0 goal 0 50",
        "RANK expense 2",
        "RANK expense 3",
        "RANK expense 4",
        "RANK ALL 0",
        "RANK ALL 65",
        "LIST ALL",
        "STATS",
        "UNDO 0",
        "UNDO 1",
        "UNDO 64",
        "STATS",
        "QUIT",
    ], "exact equality versus one cent deviations on goal thresholds")

    emit("13_edge_zero_neg", "boundary", [
        "ADD n1 expense 0 free 0 50",
        "ADD n2 expense 1 tiny 0 50",
        "ADD n3 income 100000 big",
        "LIST ALL",
        "STATS",
        "SET n2 goal 100000000",
        "STATS",
        "LIST ALL",
        "QUIT",
    ], "zero amounts, negative balances and maximum goal")

    emit("14_edge_single_ties", "boundary", [
        "ADD only expense 42 solo 42 7",
        "LIST ALL",
        "RANK ALL 1",
        "STATS",
        "ADD twin expense 42 solo 42 7",
        "RANK ALL 2",
        "SET only prio 7",
        "RANK ALL 2",
        "QUIT",
    ], "single entry then identical score tie broken by identifier")


def control_cases():
    emit("15_cf_early_exits", "control_flow", [
        "ADD c1 expense 1 a 0 50",
        "ADD",
        "LIST ALL extra",
        "STATS 1",
        "UNDO",
        "ADD c2 expense 2 b 0 50",
        "LIST ALL",
        "QUIT",
        "ADD c3 income 999 z",
        "DEL c1",
    ], "arity guards and QUIT stopping the remaining stream")

    emit("16_cf_loop_continue_break", "control_flow", [
        "ADD l1 expense 5 a 5 50",
        "ADD l1 expense 6 a 5 50",
        "ADD l2 expense 7 b 7 60",
        "SET l2 amount nine",
        "SET l2 amount 9",
        "UNDO 1",
        "UNDO 1",
        "LIST a",
        "LIST b",
        "RANK ALL 65",
        "RANK ALL 2",
        "STATS",
        "QUIT",
    ], "errors inside a loop do not disturb later iterations or history")


def error_cases():
    emit("17_err_syntax_args", "error_handling", [
        "BOGUS",
        "ADD",
        "ADD e1 expense",
        "ADD e1 expense 10 c 0 50 9",
        "SET e1",
        "SET e1 amount",
        "DEL",
        "DEL e1 extra",
        "LIST",
        "RANK ALL",
        "STATS",
        "UNDO x",
        "UNDO 0",
        "QUIT",
    ], "malformed arity and non integer arguments")

    emit("18_err_domain_recovery", "error_handling", [
        "ADD bad!id expense 10 c",
        "ADD dup expense 10 c",
        "ADD dup expense -5 c",
        "ADD dup expense 10 c 5 0",
        "ADD ok1 expense 10 c 5 50",
        "ADD dup expense 10 c 5 50",
        "SET nope amount 4",
        "SET ok1 bogus 4",
        "SET ok1 prio 101",
        "SET ok1 amount 100000001",
        "ADD ok2 income 20 salary",
        "LIST ALL",
        "RANK ALL 3",
        "STATS",
        "QUIT",
    ], "domain and range errors followed by valid recovery commands")


def stress_cases():
    rng = random.Random(2026)
    lines = []
    live = []
    cats = ["food", "rent", "fun", "travel", "misc"]
    n = 0
    for i in range(600):
        pick = i % 6
        if pick == 0 or len(live) < 8:
            n += 1
            eid = "s%03d" % n
            kind = "expense" if rng.random() < 0.7 else "income"
            amount = rng.randint(0, 99999)
            cat = cats[rng.randint(0, len(cats) - 1)]
            goal = rng.randint(0, 120000)
            prio = rng.randint(1, 100)
            lines.append("ADD %s %s %d %s %d %d" % (eid, kind, amount, cat, goal, prio))
            live.append(eid)
        elif pick == 1 and len(live) > 0:
            eid = live[rng.randint(0, len(live) - 1)]
            lines.append("SET %s amount %d" % (eid, rng.randint(0, 100000000)))
        elif pick == 2 and len(live) > 0:
            idx = rng.randint(0, len(live) - 1)
            lines.append("DEL " + live[idx])
            live.pop(idx)
        elif pick == 3:
            lines.append("UNDO %d" % rng.randint(1, 3))
        elif pick == 4:
            lines.append("LIST " + ("ALL" if rng.random() < 0.5 else cats[rng.randint(0, 4)]))
        else:
            lines.append("RANK ALL %d" % rng.randint(1, 10))
        if i % 120 == 0:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", lines, "600 deterministic mixed commands with state tracking")

    rng = random.Random(2026)
    lines = []
    live = []
    counter = 0
    for i in range(300):
        roll = rng.random()
        if roll < 0.40 or len(live) == 0:
            counter += 1
            eid = "ch%04d" % counter
            kind = "expense" if roll < 0.3 else "income"
            amount = rng.randint(0, 50000)
            cat = ["food", "rent", "fun"][rng.randint(0, 2)]
            lines.append("ADD %s %s %d %s %d %d" % (
                eid, kind, amount, cat, rng.randint(0, 60000), rng.randint(1, 100)))
            live.append(eid)
        elif roll < 0.58:
            idx = rng.randint(0, len(live) - 1)
            lines.append("SET %s %s %d" % (
                live[idx], rng.choice(["amount", "goal", "prio"]),
                rng.randint(0, 60000)))
        elif roll < 0.72:
            idx = rng.randint(0, len(live) - 1)
            lines.append("DEL " + live[idx])
            live.pop(idx)
        elif roll < 0.84:
            lines.append("UNDO %d" % rng.randint(1, 5))
        elif roll < 0.93:
            lines.append("LIST ALL")
        else:
            lines.append("RANK expense %d" % rng.randint(1, 6))
    lines.append("STATS")
    lines.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", lines,
         "interleaved churn of add, set, del, undo and queries")


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(MANIFEST, "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("wrote %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
