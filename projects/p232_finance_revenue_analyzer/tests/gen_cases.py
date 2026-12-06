"""Deterministic generator for the revenue analyzer semantic test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p232_finance_revenue_analyzer"
CATEGORIES = ("product", "service", "subscription", "other")

CASES = []


def add(cid, tag, lines, desc, timeout=2000):
    CASES.append({
        "id": cid,
        "tag": tag,
        "lines": lines,
        "description": desc,
        "timeout": timeout,
    })


def basic_smoke():
    add("01_smoke_basic", "smoke", [
        "SOURCE web product 500000",
        "SOURCE app subscription 300000",
        "BOOK web 120000",
        "GET web",
        "LIST",
        "TOP 2",
    ], "Create two sources, book one, inspect fields and ranking.")


def workflow_smoke():
    add("02_smoke_workflow", "smoke", [
        "SOURCE svc service 900000",
        "SOURCE sub subscription 400000",
        "TARGET sub 450000",
        "BOOK svc 250000",
        "BOOK sub 150000",
        "UNBOOK svc 50000",
        "STATS",
        "UNDO",
        "GET svc",
    ], "Full create/target/book/unbook/stats/undo workflow.")


def func_source_crud():
    add("03_func_source_crud", "functional", [
        "SOURCE a1 product 100",
        "SOURCE a2 service 200",
        "GET a1",
        "SOURCE a1 subscription 100",
        "GET a1",
        "LIST subscription",
        "LIST",
        "SOURCE a1 other 300",
        "TOP 5",
    ], "Source creation, in-place update, and category re-assignment.")


def func_booking():
    add("04_func_booking_totals", "functional", [
        "SOURCE b1 product 1000000",
        "BOOK b1 25000",
        "BOOK b1 75000",
        "BOOK b1 1",
        "GET b1",
        "UNBOOK b1 10000",
        "UNBOOK b1 10",
        "GET b1",
        "UNBOOK b1 90001",
        "STATS",
    ], "Accumulated booking arithmetic and refund accounting.")


def func_targets():
    add("05_func_targets_thresholds", "functional", [
        "SOURCE t1 product 100",
        "SOURCE t2 product 200",
        "SOURCE t3 service 100",
        "TARGET t1 100",
        "BOOK t1 100",
        "BOOK t2 200",
        "BOOK t3 99",
        "STATS",
        "TARGET t2 199",
        "STATS",
        "TARGET t3 99",
        "STATS",
    ], "Exact equality, over-target and under-target counters.")


def func_filter():
    add("06_func_list_filter", "functional", [
        "SOURCE a10 product 10",
        "SOURCE a2 product 20",
        "SOURCE b1 service 30",
        "SOURCE c9 subscription 40",
        "SOURCE d4 other 50",
        "LIST product",
        "LIST service",
        "LIST other",
        "LIST subscription",
        "LIST",
        "LIST hardware",
    ], "Lexicographic identifier ordering and category filtering.")


def func_top():
    add("07_func_top_ranking_ties", "functional", [
        "SOURCE k1 product 1",
        "SOURCE k2 product 1",
        "SOURCE k3 product 1",
        "BOOK k1 500",
        "BOOK k2 500",
        "BOOK k3 500",
        "BOOK k1 100",
        "TOP 3",
        "TOP 1",
        "TOP 10",
        "SOURCE z9 service 1",
        "TOP 4",
    ], "Tie-breaking by identifier for equal revenue, and k bounds.")


def func_undo():
    add("08_func_undo_chain", "functional", [
        "SOURCE u1 product 1000",
        "BOOK u1 400",
        "BOOK u1 300",
        "TARGET u1 2000",
        "UNBOOK u1 100",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "GET u1",
        "UNDO",
        "UNDO",
        "LIST",
        "UNDO",
        "SOURCE u1 product 5",
        "LIST",
    ], "Layered undo replay including creation removal and re-create.")


def func_get_stats():
    add("09_func_get_and_stats", "functional", [
        "SOURCE g1 product 300",
        "SOURCE g2 product 100",
        "SOURCE g3 service 900",
        "BOOK g1 150",
        "BOOK g2 100",
        "BOOK g3 450",
        "GET g2",
        "STATS",
        "UNBOOK g3 450",
        "STATS",
    ], "Median of even counts, gap sign, and per-source detail fields.")


def func_rollup():
    add("10_func_category_rollup", "functional", [
        "SOURCE r1 product 10",
        "SOURCE r2 product 10",
        "SOURCE r3 service 10",
        "SOURCE r4 subscription 10",
        "BOOK r1 7",
        "BOOK r2 7",
        "BOOK r3 14",
        "BOOK r4 0",
        "STATS",
    ], "Category roll-up ordering and best-category tie resolution.")


def edge_empty():
    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t  ",
        "",
    ], "Blank and whitespace-only input yields no output.")


def edge_thresholds():
    add("12_edge_thresholds", "boundary", [
        "SOURCE big product 9000000000000000",
        "BOOK big 9000000000000000",
        "BOOK big 1",
        "GET big",
        "UNBOOK big 9000000000000000",
        "GET big",
        "TARGET big 9000000000000000",
        "STATS",
        "SOURCE big product 0",
        "BOOK big 1",
    ], "Maximum magnitude boundary, overflow rejection, exact refund.")


def edge_extremes():
    add("13_edge_zero_neg_extremes", "boundary", [
        "SOURCE z0 other 0",
        "BOOK z0 0",
        "BOOK z0 -5",
        "TARGET z0 -1",
        "SOURCE bad-id product 10",
        "SOURCE z1 product 9999999999999999999",
        "SOURCE z2 product +100",
        "TARGET z2 000123",
        "BOOK z2 -0",
        "GET z2",
        "SOURCE z3 service 9000000000000001",
        "TOP 0002",
    ], "Zero, signed, oversized and malformed numeric arguments.")


def edge_single():
    add("14_edge_single_and_ties", "boundary", [
        "SOURCE only product 0",
        "TOP 1",
        "STATS",
        "BOOK only 5",
        "TOP 1",
        "TOP 2",
        "SOURCE twin service 0",
        "TOP 2",
        "LIST",
    ], "Single entity, zero totals, and two-way zero tie ranking.")


def cf_early():
    add("15_cf_early_exits", "control_flow", [
        "book ghost 10",
        "SOURCE e1 product 100",
        "BOOK e1 20",
        "list",
        "quit",
        "BOOK e1 999",
        "STATS",
    ], "Early error guards and case-insensitive early exit.")


def cf_loops():
    add("16_cf_loop_continue_break", "control_flow", [
        "SOURCE l1 product 100",
        "SOURCE l2 service 200",
        "BOOK l1 50",
        "BOOK l2 60",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "LIST",
        "SOURCE l3 other 0",
        "BOOK l3 3",
        "GET l3",
        "",
        "TOP 1",
    ], "Undo drain until empty, then recovery and continued processing.")


def err_syntax():
    add("17_err_syntax_args", "error_handling", [
        "SOURCE",
        "SOURCE a product",
        "SOURCE a product 1 extra",
        "TARGET a",
        "TARGET a 1 2",
        "BOOK a",
        "UNBOOK a",
        "UNDO 1",
        "GET",
        "GET a b",
        "LIST a b",
        "TOP",
        "TOP 2 3",
        "STATS 1",
        "FOO bar",
        "SOURCE a other 0",
        "GET a",
    ], "Every arity violation and unknown command, with recovery.")


def err_domain():
    add("18_err_domain_recovery", "error_handling", [
        "BOOK ghost 5",
        "UNBOOK ghost 5",
        "TARGET ghost 5",
        "GET ghost",
        "SOURCE a product 100",
        "UNBOOK a 200",
        "TOP 0",
        "TOP -3",
        "TOP abc",
        "LIST bogus",
        "SOURCE a bogus 100",
        "BOOK a 0",
        "TARGET a 250",
        "BOOK a 250",
        "STATS",
    ], "Domain errors followed by successful recovery commands.")


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(24):
        sid = "s%02d" % i
        lines.append("SOURCE %s %s %d" % (sid, CATEGORIES[i % 4], rng.randrange(0, 500000, 100)))
    for _ in range(560):
        sid = "s%02d" % rng.randrange(0, 24)
        pick = rng.randrange(0, 100)
        if pick < 55:
            lines.append("BOOK %s %d" % (sid, rng.randrange(1, 9000, 5)))
        elif pick < 70:
            lines.append("UNBOOK %s %d" % (sid, rng.randrange(1, 4000, 5)))
        elif pick < 82:
            lines.append("GET %s" % sid)
        elif pick < 90:
            lines.append("TOP %d" % rng.randrange(1, 12))
        elif pick < 96:
            lines.append("LIST %s" % CATEGORIES[rng.randrange(0, 4)])
        else:
            lines.append("STATS")
    add("19_stress_scale", "stress", lines,
        "560 deterministic mixed operations over 24 sources.", 4000)


def stress_churn():
    rng = random.Random(2026)
    lines = []
    for step in range(700):
        sid = "c%03d" % rng.randrange(0, 12)
        pick = rng.randrange(0, 100)
        if pick < 30:
            lines.append("SOURCE %s %s %d" % (sid, CATEGORIES[rng.randrange(0, 4)], rng.randrange(0, 200000, 10)))
        elif pick < 55:
            lines.append("BOOK %s %d" % (sid, rng.randrange(1, 6000, 7)))
        elif pick < 67:
            lines.append("UNBOOK %s %d" % (sid, rng.randrange(1, 2000, 3)))
        elif pick < 77:
            lines.append("TARGET %s %d" % (sid, rng.randrange(0, 250000, 10)))
        elif pick < 90:
            lines.append("UNDO")
        elif pick < 95:
            lines.append("GET %s" % sid)
        elif pick < 98:
            lines.append("LIST")
        else:
            lines.append("STATS")
    add("20_stress_adversarial_churn", "stress", lines,
        "700 interleaved create/update/book/unbook/undo churn steps.", 4000)


def main():
    basic_smoke()
    workflow_smoke()
    func_source_crud()
    func_booking()
    func_targets()
    func_filter()
    func_top()
    func_undo()
    func_get_stats()
    func_rollup()
    edge_empty()
    edge_thresholds()
    edge_extremes()
    edge_single()
    cf_early()
    cf_loops()
    err_syntax()
    err_domain()
    stress_scale()
    stress_churn()
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_name = "cases/%s.in" % case["id"]
        path = os.path.join(HERE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_name,
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": case["timeout"],
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
