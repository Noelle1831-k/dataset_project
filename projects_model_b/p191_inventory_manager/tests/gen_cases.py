#!/usr/bin/env python3
"""Generate the deterministic 20-case Inventory Manager conformance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
MANIFEST_PATH = ROOT / "tests" / "manifest.json"
CASES = []


def add_case(case_id, tag, description, lines):
    """Write one .in file and append its manifest entry."""
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    (CASES_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Initialize, buy, sell and report one product", [
    "INIT capacity=50 budget=5000",
    "ADD sku=A price=150 cost=100 reorder=2",
    "RECEIVE sku=A qty=10 unit_cost=100",
    "SELL sku=A qty=4 price=150",
    "REPORT",
    "EXIT",
])
add_case("02_smoke_workflow", "smoke", "Multi-product smoke flow ending with QUIT", [
    "INIT capacity=100 budget=10000",
    "ADD sku=ALPHA price=220 cost=90 reorder=4",
    "ADD sku=BETA price=80 cost=30 reorder=3",
    "ADD sku=GAMMA price=500 cost=250 reorder=2",
    "RECEIVE sku=ALPHA qty=8 unit_cost=90",
    "RECEIVE sku=BETA qty=7 unit_cost=30",
    "RECEIVE sku=GAMMA qty=2 unit_cost=250",
    "SELL sku=ALPHA qty=3 price=220",
    "SELL sku=BETA qty=9 price=80",
    "FILTER min_stock=0 max_stock=10 sort=stock top=3",
    "ROLLBACK steps=1",
    "REPORT top=3",
    "QUIT",
])
add_case("03_func_register", "functional", "Register a catalogue and inspect ordering", [
    "INIT capacity=500 budget=200000",
    "ADD sku=WIDGET price=250 cost=100 reorder=10",
    "ADD sku=GADGET price=700 cost=330 reorder=5",
    "ADD sku=TOOL price=1200 cost=500 reorder=2",
    "REPORT",
    "FILTER sort=sku",
    "EXIT",
])
add_case("04_func_weighted_receipts", "functional", "Weighted floor-average unit cost over three receipts", [
    "INIT capacity=200 budget=100000",
    "ADD sku=PART price=500 cost=120 reorder=20",
    "RECEIVE sku=PART qty=10 unit_cost=100",
    "RECEIVE sku=PART qty=10 unit_cost=141",
    "RECEIVE sku=PART qty=5 unit_cost=300",
    "REPORT sku=PART",
    "FILTER sort=value top=1",
    "EXIT",
])
add_case("05_func_sell_stockout", "functional", "Partial fill and explicit stockout accounting", [
    "INIT capacity=100 budget=5000",
    "ADD sku=A price=300 cost=100 reorder=3",
    "RECEIVE sku=A qty=6 unit_cost=100",
    "SELL sku=A qty=4 price=350",
    "SELL sku=A qty=5 price=350",
    "REPORT sku=A",
    "SELL sku=A qty=2 price=300",
    "REPORT sku=A",
    "EXIT",
])
add_case("06_func_filter_sort", "functional", "All filter sorts, inclusive ranges and top truncation", [
    "INIT capacity=300 budget=50000",
    "ADD sku=S1 price=100 cost=50 reorder=1",
    "ADD sku=S2 price=500 cost=250 reorder=2",
    "ADD sku=S3 price=50 cost=20 reorder=0",
    "ADD sku=S4 price=900 cost=400 reorder=1",
    "RECEIVE sku=S1 qty=5 unit_cost=50",
    "RECEIVE sku=S2 qty=2 unit_cost=250",
    "RECEIVE sku=S3 qty=7 unit_cost=20",
    "RECEIVE sku=S4 qty=1 unit_cost=400",
    "FILTER sort=stock top=3",
    "FILTER sort=value top=4",
    "FILTER min_stock=2 max_stock=5 sort=sku",
    "FILTER min_stock=6 max_stock=6",
    "EXIT",
])
add_case("07_func_rollback_chain", "functional", "Chained rollback across receives and a sale", [
    "INIT capacity=100 budget=10000",
    "ADD sku=A price=250 cost=100 reorder=2",
    "ADD sku=B price=600 cost=200 reorder=2",
    "RECEIVE sku=A qty=5 unit_cost=100",
    "RECEIVE sku=B qty=3 unit_cost=200",
    "SELL sku=A qty=2 price=300",
    "ROLLBACK steps=3",
    "REPORT",
    "ROLLBACK steps=1",
    "FILTER",
    "REPORT",
    "EXIT",
])
add_case("08_func_leaderboard", "functional", "Service-score leaderboard with multi-key ties", [
    "INIT capacity=500 budget=100000",
    "ADD sku=A price=200 cost=80 reorder=2",
    "ADD sku=B price=200 cost=80 reorder=2",
    "ADD sku=C price=300 cost=120 reorder=2",
    "ADD sku=D price=100 cost=40 reorder=1",
    "RECEIVE sku=A qty=10 unit_cost=80",
    "RECEIVE sku=B qty=10 unit_cost=80",
    "RECEIVE sku=C qty=8 unit_cost=120",
    "RECEIVE sku=D qty=4 unit_cost=40",
    "SELL sku=A qty=5 price=200",
    "SELL sku=B qty=5 price=200",
    "SELL sku=C qty=2 price=300",
    "SELL sku=D qty=3 price=100",
    "REPORT top=4",
    "FILTER max_stock=2 sort=stock",
    "EXIT",
])
add_case("09_func_cross_command", "functional", "Cross-command state changes followed by undo and new receipts", [
    "INIT capacity=80 budget=30000",
    "ADD sku=X price=400 cost=150 reorder=5",
    "RECEIVE sku=X qty=9 unit_cost=150",
    "FILTER min_stock=8 max_stock=8",
    "SELL sku=X qty=4 price=450",
    "REPORT sku=X",
    "ROLLBACK steps=2",
    "RECEIVE sku=X qty=12 unit_cost=175",
    "FILTER sort=value top=1",
    "SELL sku=X qty=20 price=420",
    "REPORT top=1",
    "EXIT",
])
add_case("10_func_all_commands", "functional", "Every primary command exercised in one session", [
    "INIT capacity=60 budget=8000",
    "ADD sku=ONE price=100 cost=40 reorder=2",
    "ADD sku=TWO price=80 cost=25 reorder=2",
    "RECEIVE sku=ONE qty=4 unit_cost=40",
    "RECEIVE sku=TWO qty=6 unit_cost=25",
    "FILTER min_stock=4 max_stock=6 sort=stock top=2",
    "SELL sku=ONE qty=3 price=110",
    "SELL sku=TWO qty=7 price=85",
    "ROLLBACK steps=2",
    "REPORT sku=TWO",
    "REPORT top=2",
    "EXIT",
])
add_case("11_edge_empty", "boundary", "Empty catalogue queries and empty-journal rollback", [
    "INIT capacity=0 budget=0",
    "FILTER",
    "REPORT",
    "REPORT top=2",
    "ROLLBACK steps=1",
    "EXIT",
])
add_case("12_edge_thresholds", "boundary", "Exact stock/reorder threshold and inclusive-range sweeps", [
    "INIT capacity=100 budget=10000",
    "ADD sku=T price=100 cost=40 reorder=3",
    "FILTER min_stock=0 max_stock=0",
    "RECEIVE sku=T qty=3 unit_cost=40",
    "FILTER min_stock=3 max_stock=3",
    "FILTER max_stock=2",
    "REPORT sku=T",
    "SELL sku=T qty=1",
    "FILTER min_stock=3 max_stock=3",
    "FILTER min_stock=2 max_stock=2",
    "SELL sku=T qty=2",
    "REPORT sku=T",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Zero costs, maximum capacity and negative-field rejection", [
    "INIT capacity=1000000 budget=1000000000",
    "ADD sku=ZERO price=0 cost=0 reorder=0",
    "RECEIVE sku=ZERO qty=1000000 unit_cost=0",
    "REPORT",
    "SELL sku=ZERO qty=1000000 price=1000000000",
    "REPORT",
    "ADD sku=NEG price=-1 cost=0 reorder=0",
    "ADD sku=NEG price=0 cost=-1 reorder=0",
    "ADD sku=NEG price=0 cost=0 reorder=-1",
    "ADD sku=NEG price=0 cost=0 reorder=0",
    "REPORT",
    "EXIT",
])
add_case("14_edge_single_and_ties", "boundary", "Single-unit stock and deterministic equal-key ties", [
    "INIT capacity=1000 budget=100000",
    "ADD sku=A price=100 cost=50 reorder=1",
    "ADD sku=B price=100 cost=50 reorder=1",
    "ADD sku=C price=100 cost=50 reorder=1",
    "ADD sku=D price=100 cost=50 reorder=0",
    "RECEIVE sku=A qty=5 unit_cost=50",
    "RECEIVE sku=B qty=5 unit_cost=50",
    "RECEIVE sku=C qty=5 unit_cost=50",
    "RECEIVE sku=D qty=2 unit_cost=50",
    "FILTER sort=stock top=3",
    "SELL sku=A qty=1",
    "SELL sku=B qty=1",
    "SELL sku=C qty=1",
    "FILTER sort=stock top=3",
    "REPORT top=3",
    "EXIT",
])
add_case("15_cf_early_exits", "control_flow", "Blank lines and EXIT short-circuit trailing commands", [
    "",
    "INIT capacity=50 budget=5000",
    "ADD sku=A price=100 cost=40 reorder=1",
    "RECEIVE sku=A qty=3 unit_cost=40",
    "",
    "EXIT",
    "REPORT",
    "SELL sku=A qty=1",
    "BOGUS",
    "",
])
add_case("16_cf_loop_continue_break", "control_flow", "Invalid lines continue the loop before valid recovery", [
    "",
    "NOPE",
    "INIT capacity=50",
    "INIT capacity=50 budget=5000",
    "",
    "ADD sku=A price=10 cost=5 reorder=1",
    "ADD sku=A price=10 cost=5 reorder=1",
    "RECEIVE sku=A qty=2 unit_cost=5",
    "RECEIVE sku=B qty=x",
    "ADD sku=B price=100 cost=30 reorder=1",
    "SELL sku=A qty=1",
    "REPORT top=2",
    "EXIT",
])
add_case("17_err_syntax_args", "error_handling", "Malformed tokens and arguments followed by successful recovery", [
    "INIT capacity=100 budget=10000",
    "BOGUS",
    "INIT capacity",
    "INIT capacity=100 budget=1000 budget=2000",
    "ADD sku=A price=10 cost=5 reorder=1 junk=2",
    "ADD sku=A price=10 cost=5",
    "REPORT sku=NOPE",
    "INIT capacity=100 budget=10000",
    "ADD sku=OK price=50 cost=20 reorder=2",
    "RECEIVE sku=OK qty=0",
    "RECEIVE sku=OK qty=3 unit_cost=-5",
    "SELL sku=OK qty=2 price=100",
    "REPORT sku=OK",
    "EXIT",
])
add_case("18_err_domain_recovery", "error_handling", "Capacity, funds, duplicate, lookup and undo-range failures", [
    "INIT capacity=100 budget=20000",
    "ADD sku=A price=200 cost=100 reorder=5",
    "RECEIVE sku=A qty=60 unit_cost=100",
    "RECEIVE sku=A qty=60 unit_cost=100",
    "RECEIVE sku=A qty=1 unit_cost=20000",
    "ADD sku=A price=200 cost=100 reorder=5",
    "SELL sku=B qty=1",
    "RECEIVE sku=B qty=1",
    "ROLLBACK steps=9",
    "FILTER sort=bogus",
    "FILTER min_stock=5 max_stock=2",
    "ADD sku=B price=100 cost=30 reorder=2",
    "SELL sku=A qty=10",
    "ROLLBACK steps=2",
    "REPORT top=5",
    "EXIT",
])

rng = random.Random(7777)
scale = ["INIT capacity=1000000 budget=1000000000"]
scale_skus = []
for index in range(30):
    sku = "SKU%02d" % index
    price = rng.randint(100, 900)
    cost = rng.randint(10, 100)
    reorder = rng.randint(0, 40)
    scale.append("ADD sku=%s price=%d cost=%d reorder=%d" %
                 (sku, price, cost, reorder))
    scale_skus.append(sku)
for _ in range(570):
    pick = rng.random()
    sku = rng.choice(scale_skus)
    if pick < 0.55:
        scale.append("RECEIVE sku=%s qty=%d unit_cost=%d" %
                     (sku, rng.randint(1, 90), rng.randint(10, 100)))
    elif pick < 0.85:
        scale.append("SELL sku=%s qty=%d price=%d" %
                     (sku, rng.randint(1, 120), rng.randint(100, 900)))
    elif pick < 0.95:
        scale.append("FILTER min_stock=0 max_stock=120 sort=stock top=6")
    else:
        scale.append("REPORT top=5")
scale.append("EXIT")
add_case("19_stress_scale", "stress", "Deterministic 30-SKU scale run with 600 generated commands", scale)

churn = ["INIT capacity=100000 budget=10000000"]
for index in range(20):
    churn.append("ADD sku=P%02d price=%d cost=%d reorder=%d" %
                 (index, 100 + index * 7, 20 + index, index % 5))
for cycle in range(118):
    sku = "P%02d" % (cycle % 20)
    churn.append("RECEIVE sku=%s qty=%d unit_cost=%d" %
                 (sku, rng.randint(1, 3), rng.randint(20, 80)))
    churn.append("SELL sku=%s qty=%d price=%d" %
                 (sku, rng.randint(1, 4), rng.randint(100, 300)))
    churn.append("ADD sku=T%03d price=90 cost=30 reorder=1" % cycle)
    churn.append("ROLLBACK steps=2")
    if cycle % 15 == 0:
        churn.append("FILTER min_stock=0 max_stock=10 sort=value top=5")
    if cycle % 17 == 0:
        churn.append("REPORT top=3")
churn.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", "Interleaved create, receive, sell, rollback and query cycles", churn)

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p191_inventory_manager",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
MANIFEST_PATH.write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES))
