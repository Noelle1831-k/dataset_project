"""Deterministic generator for FinanceMaster semantic-preservation cases."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
rng = random.Random(2026)
CASES = []


def emit(case_id, tag, description, lines):
    path = os.path.join(CASE_DIR, case_id + ".in")
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_smoke():
    emit("01_smoke_basic", "smoke", "INIT, one tick, cash query and stats", [
        "INIT 5000000 400000 250000",
        "STEP 1",
        "QUERY CASH",
        "STATS",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "invest, price and step workflow ending in rank/eval", [
        "INIT 20000000 2000000 1500000",
        "INVEST MARKETING 300000",
        "INVEST RND 200000",
        "STEP 5",
        "PRICE 9000",
        "STEP 2",
        "RANK",
        "EVAL",
        "QUIT",
    ])


def build_functional():
    emit("03_func_init_step", "functional", "batched ticks with zero and over-cap step guards", [
        "INIT 100000000 1500000 1000000",
        "STEP 1", "STEP 7", "STEP 60",
        "QUERY STATE", "QUERY NET",
        "STEP 0", "STEP 61",
        "STATS", "QUIT",
    ])
    emit("04_func_invest_levels", "functional", "department investments crossing level thresholds", [
        "INIT 50000000 3000000 2000000",
        "INVEST HR 150000", "INVEST OPS 250000",
        "INVEST RND 1000000", "INVEST MARKETING 2000000",
        "QUERY DEPT HR", "QUERY DEPT OPS", "QUERY DEPT RND", "QUERY DEPT MARKETING",
        "INVEST HR 5000", "INVEST SALES 100000",
        "STATS", "QUIT",
    ])
    emit("05_func_price_elasticity", "functional", "price elasticity at extremes and baseline", [
        "INIT 10000000 1000000 700000",
        "PRICE 15000", "STEP 2",
        "PRICE 5000", "STEP 2",
        "PRICE 10000", "QUERY NET", "STATS", "QUIT",
    ])
    emit("06_func_undo_chain", "functional", "three-step undo chain then empty-stack undo", [
        "INIT 30000000 2500000 1400000",
        "INVEST OPS 400000", "PRICE 8000", "STEP 4",
        "UNDO", "QUERY STATE", "UNDO", "UNDO",
        "QUERY HISTORY", "UNDO", "UNDO", "RANK", "QUIT",
    ])
    emit("07_func_query_matrix", "functional", "every read-only query variant", [
        "INIT 8000000 600000 500000",
        "QUERY CASH", "QUERY STATE", "QUERY DEPT RND", "QUERY HISTORY", "QUERY NET",
        "INVEST RND 300000", "STEP 3",
        "QUERY HISTORY", "QUERY DEPT RND", "QUERY CASH",
        "QUERY BOGUS", "QUERY", "QUIT",
    ])
    emit("08_func_stats_eval", "functional", "negative nets improving to profit with stats/eval", [
        "INIT 6000000 300000 500000",
        "STEP 3", "INVEST OPS 600000", "STEP 2",
        "INVEST OPS 500000", "STEP 5",
        "STATS", "EVAL", "QUIT",
    ])
    emit("09_func_rank_ties", "functional", "ranking tie-breaks by level then invested then name", [
        "INIT 40000000 2000000 1000000",
        "INVEST HR 100000", "INVEST OPS 100000",
        "INVEST RND 100000", "INVEST MARKETING 100000",
        "RANK", "INVEST MARKETING 100000", "INVEST HR 100000", "RANK", "QUIT",
    ])
    emit("10_func_full_cycle", "functional", "interleaved state across invest/price/step/undo", [
        "INIT 25000000 1800000 1300000",
        "INVEST MARKETING 600000", "STEP 4", "PRICE 11000", "STEP 3",
        "INVEST RND 500000", "STEP 6",
        "QUERY STATE", "QUERY NET", "STATS", "EVAL", "RANK",
        "UNDO", "STEP 2", "STATS", "QUIT",
    ])
    emit("21_func_reinit_reset", "functional", "re-INIT clears history and resets all counters", [
        "INIT 10000000 1000000 500000",
        "STEP 2", "INVEST RND 200000", "UNDO", "STEP 1", "STATS",
        "INIT 500000 100000 200000",
        "QUERY HISTORY", "STATS", "RANK", "UNDO", "QUERY STATE", "QUIT",
    ])


def build_boundary():
    emit("11_edge_empty", "boundary", "empty and whitespace-only stdin produces no output", [
        "", "   ", "\t", "  \t  ",
    ])
    emit("12_edge_thresholds", "boundary", "exact price, step and level-cap boundaries", [
        "INIT 100000000 1000000 900000",
        "PRICE 4999", "PRICE 5000", "PRICE 5001",
        "PRICE 14999", "PRICE 15000", "PRICE 15001",
        "STEP 1", "STEP 60", "STEP 0", "STEP 61",
        "INVEST OPS 1000000", "INVEST OPS 1000000", "QUERY DEPT OPS",
        "STATS", "QUIT",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "zero state, negative args, out-of-range money", [
        "INIT 0 0 0", "STEP 1", "STEP 60", "STATS", "EVAL",
        "INIT -1 0 0", "INIT 1 -2 3", "INIT 1000000001 0 0",
        "INIT 0 0 1000000000", "STEP 1", "STATS", "QUIT",
    ])
    emit("14_edge_single_and_ties", "boundary", "single-department increments and cash floor", [
        "INIT 1000000 100000 90000",
        "INVEST RND 100000", "QUERY DEPT RND", "STEP 2", "QUERY CASH",
        "INVEST RND 100000", "QUERY DEPT RND", "STEP 2", "QUERY CASH",
        "RANK", "QUIT",
    ])
    emit("22_edge_median_even", "boundary", "even tick count uses lower-middle median", [
        "INIT 5000000 500000 400000", "STEP 1",
        "PRICE 14000", "STEP 1",
        "PRICE 5000", "STEP 1",
        "PRICE 15000", "STEP 1",
        "STATS", "QUIT",
    ])


def build_control_flow():
    emit("15_cf_early_exits", "control_flow", "QUIT stops processing and arity guards exit early", [
        "INIT 5000000 500000 400000", "QUERY CASH", "STEP 2",
        "QUERY", "PRICE", "INIT 1 1", "STEP abc",
        "QUIT", "STEP 100", "INVEST HR 999999", "FOO",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "alternating prices, rejected steps, undo drain", [
        "INIT 2000000 150000 120000",
        "STEP 1", "STEP 2", "PRICE 5000", "STEP 1", "PRICE 15000", "STEP 1",
        "STEP 0", "STEP 1", "STEP 2", "UNDO", "UNDO",
        "QUERY STATE", "STEP 1", "STEP 1", "STATS", "QUIT",
    ])


def build_errors():
    emit("17_err_syntax_args", "error_handling", "malformed arity, integers and unknown commands", [
        "INIT", "INIT 1 2", "INIT 1 2 3 4", "INIT 1 2 x", "INIT 1.5 2 3", "INIT +100 200 300",
        "STEP", "STEP 1 2", "STEP one", "PRICE 1 2", "PRICE abc",
        "INVEST", "INVEST HR", "INVEST HR abc",
        "QUERY", "QUERY DEPT", "QUERY DEPT NOPE", "UNDO extra", "FOO BAR", "QUIT",
    ])
    emit("18_err_domain_recovery", "error_handling", "NO_INIT/NO_FUNDS/INSOLVENT/NO_HISTORY recovery", [
        "QUERY CASH", "STEP 1", "STATS",
        "INIT 300000 200000 150000", "STEP 1",
        "INVEST HR 300000", "INVEST HR 10000", "QUERY CASH", "STEP 1", "STATS",
        "UNDO", "UNDO", "QUERY STATE", "STEP 1", "EVAL",
        "INIT 1000 0 500000", "STEP 1", "STEP 60", "STATS", "QUERY CASH", "QUIT",
    ])


def build_stress():
    lines = ["INIT 900000000 3000000 2000000"]
    for i in range(320):
        dept = ["HR", "MARKETING", "OPS", "RND"][i % 4]
        amount = rng.randrange(10, 200) * 10000
        lines.append("INVEST " + dept + " " + str(amount))
        if i % 3 == 0:
            lines.append("STEP " + str(rng.randrange(1, 4)))
        if i % 20 == 0:
            lines.append("PRICE " + str(rng.randrange(5000, 15001)))
        if i % 15 == 0:
            lines.append("QUERY DEPT " + dept)
        if i % 30 == 0:
            lines.append("STATS")
        if i % 25 == 0:
            lines.append("UNDO")
        if i % 10 == 0:
            lines.append("RANK")
    while len(lines) < 530:
        lines.append("QUERY CASH")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", "530-command scale run with rotating investment policy", lines)

    churn = ["INIT 800000000 2500000 2600000"]
    depts = ["OPS", "RND", "HR", "MARKETING"]
    for i in range(190):
        churn.append("INVEST " + depts[i % 4] + " " + str((i % 90 + 1) * 10000))
        mode = i % 3
        if mode == 0:
            churn.append("STEP 1")
        elif mode == 1:
            churn.append("PRICE " + str(6000 + (i % 40) * 200))
        else:
            churn.append("QUERY DEPT " + depts[(i + 1) % 4])
        if i % 5 == 0:
            churn.append("UNDO")
        if i % 7 == 0:
            churn.append("STATS")
        if i % 11 == 0:
            churn.append("QUERY NOPE")
    while len(churn) < 540:
        churn.append("QUERY CASH")
    churn.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", "interleaved invest/step/undo/query churn with junk", churn)


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p280_financemaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES), "cases")


if __name__ == "__main__":
    main()
