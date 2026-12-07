"""Deterministic generator for the BudgetOptimizerLite Plus parity suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
CATS = ["food", "rent", "travel", "books", "music", "health", "fuel", "gifts"]


def write_case(case_id, tag, description, lines):
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(os.path.join(CASES, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def basic_lines():
    return [
        "ADD a1 inc salary 500000 1",
        "ADD a2 exp food 1200 2",
        "ADD a3 exp rent 120000 3",
        "LIST all 0 100000000000",
        "REPORT",
    ]


def workflow_lines():
    return [
        "ADD w1 inc salary 420000 1",
        "ADD w2 exp food 9000 2",
        "ADD w3 exp food 4500 3",
        "ADD w4 exp rent 150000 4",
        "LIMIT food 12000",
        "LIMIT rent 140000",
        "RANK 5",
        "REPORT",
        "UNDO 1",
        "RANK 2",
    ]


def add_list_lines():
    rows = [
        "ADD f1 exp food 500 10",
        "ADD f2 exp food 500 11",
        "ADD f3 exp travel 780 12",
        "ADD f4 inc bonus 2500 13",
        "ADD f5 exp books 300 14",
        "ADD f6 exp travel 1200 15",
        "LIST exp 500 800",
        "LIST all 0 0",
        "LIST inc 0 999999",
        "LIST exp 0 100000000000",
    ]
    return rows


def update_del_lines():
    rows = [
        "ADD u1 exp food 1000 1",
        "ADD u2 exp food 2000 2",
        "ADD u3 inc pay 7000 3",
        "UPDATE u1 exp travel 5000 20",
        "LIST all 0 9999999",
        "DEL u2",
        "LIST all 0 9999999",
        "REPORT",
        "ADD u2 inc gift 300 4",
        "RANK 4",
    ]
    return rows


def limit_rank_lines():
    rows = [
        "ADD r1 exp food 5000 1",
        "ADD r2 exp food 5000 2",
        "ADD r3 exp rent 25000 3",
        "ADD r4 exp gifts 100 4",
        "LIMIT food 10000",
        "LIMIT rent 1000",
        "LIMIT gifts 0",
        "LIMIT food 0",
        "RANK 10",
    ]
    return rows


def undo_chain_lines():
    rows = [
        "ADD h1 exp food 100 1",
        "ADD h2 exp food 200 2",
        "LIMIT food 500",
        "UPDATE h1 exp rent 900 9",
        "DEL h2",
        "UNDO 2",
        "LIST all 0 99999",
        "RANK 5",
        "UNDO 10",
        "LIST all 0 99999",
        "REPORT",
    ]
    return rows


def ordering_lines():
    rows = [
        "ADD o3 exp food 700 3",
        "ADD o1 exp food 700 1",
        "ADD o2 exp rent 700 2",
        "ADD o0 exp travel 900 9",
        "ADD o9 inc pay 700 7",
        "LIST all 700 900",
        "LIST exp 700 700",
        "LIST inc 700 700",
    ]
    return rows


def stats_lines():
    rows = [
        "ADD s1 exp food 101 1",
        "ADD s2 exp food 202 2",
        "ADD s3 exp rent 303 3",
        "ADD s4 exp rent 404 4",
        "ADD s5 inc pay 5000 5",
        "ADD s6 inc pay 2500 6",
        "REPORT",
        "DEL s4",
        "REPORT",
    ]
    return rows


def cross_state_lines():
    rows = [
        "ADD c1 exp food 4000 1",
        "ADD c2 exp food 6000 2",
        "LIMIT food 8000",
        "RANK 3",
        "DEL c1",
        "RANK 3",
        "UNDO 1",
        "RANK 3",
        "UPDATE c2 exp books 9000 5",
        "RANK 3",
        "REPORT",
    ]
    return rows


def income_only_lines():
    rows = [
        "ADD i1 inc pay 100000 1",
        "ADD i2 inc refund 2500 2",
        "LIST exp 0 999999",
        "RANK 3",
        "REPORT",
    ]
    return rows


def thresholds_lines():
    rows = [
        "ADD t1 exp food 1 1",
        "ADD t2 exp food 100000000000 366",
        "ADD t3 exp food 100000000001 367",
        "ADD t4 exp food 1 0",
        "LIMIT food 0",
        "LIMIT food 1",
        "LIMIT food 100000000000",
        "RANK 100",
        "RANK 0",
        "RANK 101",
        "LIST all 1 1",
        "LIST all 100000000000 100000000000",
        "LIST all 5 4",
        "LIST all 0 1000000000000",
    ]
    return rows


def extremes_lines():
    rows = [
        "ADD z1 exp food 0 1",
        "ADD z2 exp food -5 1",
        "ADD z3 exp food -0 1",
        "ADD z4 inc pay +42 1",
        "ADD z5 inc pay 0042 1",
        "ADD z6 exp food 1e3 1",
        "LIST all -1 999999",
        "LIST all 0 -1",
        "RANK -1",
        "UNDO 0",
        "UNDO -3",
        "REPORT",
    ]
    return rows


def single_ties_lines():
    rows = [
        "ADD only exp food 5000 100",
        "LIST all 0 100000",
        "RANK 1",
        "REPORT",
        "ADD twin exp food 1000 101",
        "ADD twin2 exp food 1000 102",
        "LIMIT food 1000",
        "RANK 3",
        "REPORT",
    ]
    return rows


def early_exit_lines():
    return [
        "BOGUS anything",
        "ADD e1 exp food 500 1",
        "QUIT",
        "ADD e2 exp food 900 2",
        "REPORT",
    ]


def loop_control_lines():
    rows = []
    for step in range(1, 30):
        if step % 3 == 0:
            rows.append("DEL ghost%d" % step)
        elif step % 3 == 1:
            rows.append("ADD ctl%d exp food %d %d" % (step, 100 * step, step))
        else:
            rows.append("LIST exp 0 %d" % (100 * step))
    rows.append("UNDO 25")
    rows.append("UNDO 25")
    rows.append("REPORT")
    return rows


def error_syntax_lines():
    return [
        "ADD",
        "ADD x1",
        "ADD x2 exp food",
        "ADD x3 exp food 100",
        "ADD x4 exp food 100 1 extra",
        "LIST",
        "LIST all",
        "LIST all 1",
        "RANK",
        "LIMIT",
        "LIMIT food",
        "UNDO",
        "REPORT extra",
        "add lower exp food 300 4",
        "list ALL 0 500",
    ]


def error_recovery_lines():
    rows = [
        "ADD bad^id exp food 100 1",
        "ADD q1 exp food 100 1",
        "ADD q1 exp food 200 2",
        "UPDATE q9 exp food 100 1",
        "UPDATE q1 exp 100 1",
        "UPDATE q1 exp food 0 1",
        "DEL q7",
        "LIMIT bad^cat 100",
        "LIMIT food -1",
        "ADD q2 exp food 2000 3",
        "LIMIT food 1500",
        "RANK 2",
        "REPORT",
        "UNDO 1",
        "RANK 2",
    ]
    return rows


def stress_scale_lines(rng):
    rows = []
    live = []
    for step in range(640):
        pick = rng.randrange(100)
        if pick < 40:
            ident = "e%03d" % rng.randrange(0, 300)
            amount = rng.randrange(1, 90000)
            if rng.randrange(100) < 8:
                amount = rng.choice([0, -1, 100000000001])
            kind = "inc" if rng.randrange(100) < 30 else "exp"
            rows.append("ADD %s %s %s %d %d" % (ident, kind, rng.choice(CATS), amount, rng.randrange(1, 367)))
        elif pick < 55:
            rows.append("UPDATE e%03d exp %s %d %d" % (rng.randrange(0, 300), rng.choice(CATS), rng.randrange(1, 50000), rng.randrange(1, 367)))
        elif pick < 65:
            rows.append("DEL e%03d" % rng.randrange(0, 300))
        elif pick < 72:
            rows.append("LIMIT %s %d" % (rng.choice(CATS), rng.choice([0, 500, 5000, 20000, 100000])))
        elif pick < 82:
            lo = rng.randrange(0, 10000)
            rows.append("LIST %s %d %d" % (rng.choice(["inc", "exp", "all"]), lo, lo + rng.randrange(0, 40000)))
        elif pick < 90:
            rows.append("RANK %d" % rng.randrange(1, 9))
        elif pick < 96:
            rows.append("UNDO %d" % rng.randrange(1, 4))
        else:
            rows.append("REPORT")
    rows.append("REPORT")
    return rows


def churn_lines(rng):
    rows = []
    for step in range(560):
        ident = "k%02d" % rng.randrange(0, 40)
        mode = rng.randrange(100)
        if mode < 45:
            rows.append("ADD %s %s %s %d %d" % (ident, rng.choice(["inc", "exp"]), rng.choice(CATS), rng.randrange(100, 40000), rng.randrange(1, 367)))
        elif mode < 65:
            rows.append("UPDATE %s exp %s %d %d" % (ident, rng.choice(CATS), rng.randrange(100, 40000), rng.randrange(1, 367)))
        elif mode < 78:
            rows.append("DEL %s" % ident)
        elif mode < 88:
            rows.append("UNDO %d" % rng.randrange(1, 5))
        elif mode < 94:
            rows.append("LIST exp %d %d" % (rng.randrange(0, 5000), rng.randrange(5000, 30000)))
        elif mode < 98:
            rows.append("LIMIT %s %d" % (rng.choice(CATS), rng.randrange(0, 30000)))
        else:
            rows.append("RANK %d" % rng.randrange(1, 5))
    rows.append("REPORT")
    rows.append("RANK 8")
    return rows


def extra_range_lines():
    return [
        "ADD g1 exp food 100 1",
        "ADD g2 exp food 200 2",
        "ADD g3 exp food 300 3",
        "ADD g4 exp food 400 4",
        "LIST exp 100 400",
        "LIST exp 101 399",
        "LIST exp 200 200",
        "LIST all 0 100",
        "UNDO 4",
        "LIST all 0 1000",
    ]


def extra_clamp_lines():
    return [
        "ADD cl1 exp food 900 1",
        "LIMIT food 1800",
        "RANK 3",
        "ADD cl2 exp food 10000 2",
        "RANK 3",
        "LIMIT food 300",
        "RANK 3",
        "LIMIT food 0",
        "RANK 3",
        "REPORT",
    ]


def main():
    os.makedirs(CASES, exist_ok=True)
    rng = random.Random(2026)
    cases = []
    cases.append(write_case("01_smoke_basic", "smoke", "create rows, list, report", basic_lines()))
    cases.append(write_case("02_smoke_workflow", "smoke", "income, expenses, limits, rank, undo", workflow_lines()))
    cases.append(write_case("03_func_add_list", "functional", "add rows and range filters", add_list_lines()))
    cases.append(write_case("04_func_update_del", "functional", "update, delete, re-add", update_del_lines()))
    cases.append(write_case("05_func_limit_rank", "functional", "limits drive basis point utilisation", limit_rank_lines()))
    cases.append(write_case("06_func_undo_chain", "functional", "multi-step inverse replay", undo_chain_lines()))
    cases.append(write_case("07_func_list_ordering", "functional", "amount desc then id asc tie break", ordering_lines()))
    cases.append(write_case("08_func_report_stats", "functional", "mean, lower median, extrema", stats_lines()))
    cases.append(write_case("09_func_cross_state", "functional", "undo restores limits and rows", cross_state_lines()))
    cases.append(write_case("10_func_income_only", "functional", "no expenses present", income_only_lines()))
    cases.append(write_case("11_edge_empty", "boundary", "blank and whitespace only input", ["", "   ", "\t", ""]))
    cases.append(write_case("12_edge_thresholds", "boundary", "amount, day, k and bound edges", thresholds_lines()))
    cases.append(write_case("13_edge_zero_neg_extremes", "boundary", "zero, negative, signed and padded ints", extremes_lines()))
    cases.append(write_case("14_edge_single_and_ties", "boundary", "single row then equal amount ties", single_ties_lines()))
    cases.append(write_case("15_cf_early_exits", "control_flow", "unknown command then QUIT", early_exit_lines()))
    cases.append(write_case("16_cf_loop_continue_break", "control_flow", "alternating valid and missing rows", loop_control_lines()))
    cases.append(write_case("17_err_syntax_args", "error_handling", "arity and integer syntax failures", error_syntax_lines()))
    cases.append(write_case("18_err_domain_recovery", "error_handling", "bad ids and categories then recovery", error_recovery_lines()))
    cases.append(write_case("19_stress_scale", "stress", "640 mixed commands over a wide id pool", stress_scale_lines(rng)))
    cases.append(write_case("20_stress_adversarial_churn", "stress", "churn with undo interleaved", churn_lines(rng)))
    cases.append(write_case("21_func_range_bounds", "functional", "inclusive range boundaries", extra_range_lines()))
    cases.append(write_case("22_edge_limit_clamp", "boundary", "limit cleared and re-armed", extra_clamp_lines()))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p416_budgetoptimizerlite_plus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases", len(cases))


if __name__ == "__main__":
    main()
