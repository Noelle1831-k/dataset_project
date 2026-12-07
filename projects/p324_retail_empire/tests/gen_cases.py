"""Deterministic case generator for the Retail Empire engine (seed 2026)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"

CASES_META = []


def emit(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES_META.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def catalog_lines(specs):
    lines = []
    for sku, name, price, cost, stock, category in specs:
        lines.append("ADD %d %s %d %d %d %s" % (sku, name, price, cost, stock, category))
    return lines


# ---------------------------------------------------------------- smoke
emit("01_smoke_basic", "smoke", "init, two products, one tick and a stats snapshot", [
    "INIT 200000 120",
    "ADD 10 apple 250 150 40 grocery",
    "ADD 20 lamp 1800 1000 12 other",
    "MARKET 3000",
    "STEP",
    "STATS",
    "RANK 5",
    "QUIT",
])

emit("02_smoke_workflow", "smoke", "price change, restock, campaign, tick and undo", [
    "INIT 500000 200",
    "ADD 1 cola 150 90 60 grocery",
    "ADD 2 shoes 4500 2500 20 apparel",
    "PRICE 1 120",
    "STEP",
    "BUY 2 10",
    "MARKET 8000",
    "STEP",
    "RANK 0",
    "UNDO",
    "STATS",
    "QUIT",
])

# ----------------------------------------------------------- functional
emit("03_func_catalog_price", "functional", "catalog construction and repeated repricing", [
    "INIT 1000000 500",
    "ADD 101 alpha 999 700 25 grocery",
    "ADD 102 beta 2500 1400 10 apparel",
    "ADD 103 gamma 7800 5000 6 electronics",
    "PRICE 102 2100",
    "PRICE 103 15000",
    "PRICE 101 549",
    "STATS",
    "RANK 0",
    "QUIT",
])

emit("04_func_restock_buy", "functional", "restocking within and beyond free capacity", [
    "INIT 300000 150",
    "ADD 5 rice 500 300 30 grocery",
    "BUY 5 40",
    "BUY 5 100",
    "STEP",
    "BUY 5 50",
    "BUY 5 1",
    "STATS",
    "RANK 0",
    "QUIT",
])

emit("05_func_market_awareness", "functional", "campaign spend, awareness cap and decay", [
    "INIT 400000 200",
    "ADD 7 soap 400 250 50 grocery",
    "MARKET 10000",
    "MARKET 25000",
    "STEP",
    "STEP",
    "MARKET 6000",
    "STATS",
    "QUIT",
])

emit("06_func_demand_curve", "functional", "price relative to fair value drives demand", [
    "INIT 600000 400",
    "ADD 1 cheap 100 200 50 grocery",
    "ADD 2 fair 400 200 50 grocery",
    "ADD 3 dear 1200 200 50 grocery",
    "ADD 4 elec 900 600 30 electronics",
    "STEP",
    "RANK 0",
    "STATS",
    "STEP",
    "RANK 3",
    "QUIT",
])

emit("07_func_undo_chain", "functional", "consecutive undo frames and empty stack", [
    "INIT 100000 100",
    "ADD 1 widget 100 60 10 grocery",
    "PRICE 1 150",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "RANK 0",
    "QUIT",
])

emit("08_func_rank_ties", "functional", "equal revenue resolves by sold then ascending sku", [
    "INIT 900000 300",
    "ADD 3 same 100 60 10 grocery",
    "ADD 1 same 100 60 10 grocery",
    "ADD 2 same 100 60 10 grocery",
    "ADD 4 low 100 60 2 grocery",
    "STEP",
    "RANK 0",
    "RANK 2",
    "QUIT",
])

emit("09_func_category_filter", "functional", "ranking restricted to a category", [
    "INIT 800000 300",
    "ADD 11 oats 300 180 20 grocery",
    "ADD 12 milk 220 140 30 grocery",
    "ADD 13 tee 900 500 15 apparel",
    "ADD 14 usb 1500 900 10 electronics",
    "MARKET 4000",
    "STEP",
    "RANK 0 grocery",
    "RANK 1 apparel",
    "RANK 4 nope",
    "QUIT",
])

emit("10_func_stats_aggregate", "functional", "multi-tick aggregate accounting identity", [
    "INIT 750000 260",
    "ADD 21 bread 180 110 40 grocery",
    "ADD 22 jacket 5200 3100 8 apparel",
    "ADD 23 phone 9000 6200 5 electronics",
    "MARKET 12000",
    "STEP",
    "PRICE 22 4600",
    "STEP",
    "BUY 21 25",
    "STEP",
    "STATS",
    "RANK 0",
    "QUIT",
])

emit("21_func_loss_making", "functional", "below-cost pricing yields negative gross profit", [
    "INIT 50000 60",
    "ADD 1 loss 50 200 20 grocery",
    "ADD 2 win 900 400 20 apparel",
    "STEP",
    "STATS",
    "RANK 0",
    "STEP",
    "STATS",
    "QUIT",
])

# ------------------------------------------------------------- boundary
emit("11_edge_empty", "boundary", "whitespace-only stdin exits zero with no output", [
    "   ",
    "",
    "\t ",
    "  ",
])

emit("12_edge_thresholds", "boundary", "capacity exactly full and price exactly at fair value", [
    "INIT 1000000 100",
    "ADD 1 exact 200 100 100 grocery",
    "ADD 2 over 200 100 1 grocery",
    "ADD 3 fair 400 200 0 grocery",
    "PRICE 3 401",
    "STEP",
    "STEP",
    "PRICE 3 400",
    "BUY 3 1",
    "STATS",
    "QUIT",
])

emit("13_edge_zero_neg_extremes", "boundary", "zero cash, zero stock and negative arguments", [
    "INIT 0 1",
    "ADD 1 zero 1 1 0 other",
    "BUY 1 1",
    "MARKET 1",
    "MARKET -5",
    "ADD -1 bad 10 5 1 other",
    "ADD 2 bad 0 5 1 other",
    "STEP",
    "STATS",
    "RANK 0",
    "QUIT",
])

emit("14_edge_single_and_ties", "boundary", "single product, oversized k and undo with no frames", [
    "INIT 50000 10",
    "UNDO",
    "ADD 9 only 700 400 10 apparel",
    "STEP",
    "RANK 99",
    "RANK 0",
    "STATS",
    "QUIT",
])

emit("22_edge_awareness_cap", "boundary", "awareness clamps at 200 and decays after each tick", [
    "INIT 5000000 100",
    "ADD 1 item 100 50 50 grocery",
    "MARKET 1000000",
    "MARKET 1000000",
    "MARKET 1000000",
    "STATS",
    "STEP",
    "STATS",
    "STEP",
    "STATS",
    "QUIT",
])

# --------------------------------------------------------- control flow
emit("15_cf_early_exits", "control_flow", "guards before INIT and an early QUIT skip trailing input", [
    "STATS",
    "STEP",
    "RANK 0",
    "INIT 100 10",
    "QUIT",
    "ADD 1 ghost 10 5 1 grocery",
    "STEP",
])

emit("16_cf_loop_continue_break", "control_flow", "tick loop skips empty shelves and zero demand", [
    "INIT 900000 600",
    "ADD 1 empty 100 60 0 grocery",
    "ADD 2 pricy 5000 100 10 other",
    "ADD 3 cheap 80 60 25 grocery",
    "ADD 4 filled 600 300 20 apparel",
    "ADD 5 empty2 300 150 0 electronics",
    "ADD 6 mid 1400 700 12 electronics",
    "ADD 7 bulk 250 150 40 grocery",
    "MARKET 5000",
    "STEP",
    "STEP",
    "STEP",
    "RANK 0",
    "STATS",
    "QUIT",
])

# -------------------------------------------------------- error handling
emit("17_err_syntax_args", "error_handling", "unknown verbs, wrong arity, bad integers and ranges", [
    "BOGUS 1 2",
    "INIT",
    "INIT 100",
    "INIT abc 10",
    "INIT 100 1.5",
    "ADD 1 1 2 3 4",
    "ADD 1 a 2 1 5 grocery",
    "INIT 20000 20",
    "STEP 1",
    "RANK",
    "RANK -1",
    "MARKET 0",
    "PRICE 1 0",
    "QUIT extra",
    "QUIT",
])

emit("18_err_domain_recovery", "error_handling", "domain rejections followed by valid recovery commands", [
    "INIT 50000 50",
    "ADD 1 a 100 60 10 grocery",
    "ADD 1 b 200 100 5 other",
    "PRICE 2 300",
    "BUY 2 5",
    "BUY 1 100",
    "MARKET 99999",
    "ADD 2 b 300 200 100 other",
    "STEP",
    "STATS",
    "RANK 0",
    "QUIT",
])

# --------------------------------------------------------------- stress
def stress_scale(seed):
    rng = random.Random(seed)
    lines = ["INIT 250000 400"]
    categories = ["grocery", "apparel", "electronics", "other"]
    for sku in range(1, 21):
        price = rng.randint(200, 6000)
        cost = rng.randint(100, 3000)
        lines.append("ADD %d item%d %d %d %d %s" % (
            sku, sku, price, cost, rng.randint(0, 20), rng.choice(categories)))
    while len(lines) < 640:
        action = rng.randint(0, 5)
        sku = rng.randint(1, 20)
        if action == 0:
            lines.append("BUY %d %d" % (sku, rng.randint(1, 30)))
        elif action == 1:
            lines.append("PRICE %d %d" % (sku, rng.randint(50, 9000)))
        elif action == 2:
            lines.append("MARKET %d" % rng.randint(1, 4000))
        elif action == 3:
            lines.append("STEP")
        elif action == 4:
            lines.append("RANK %d" % rng.randint(0, 5))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


emit("19_stress_scale", "stress", "640 deterministic chained commands over twenty product lines",
     stress_scale(2026))


def stress_churn(seed):
    rng = random.Random(seed)
    lines = ["INIT 400000 250"]
    categories = ["grocery", "apparel", "other"]
    for sku in range(1, 9):
        lines.append("ADD %d churn%d %d %d %d %s" % (
            sku, sku, rng.randint(150, 4000), rng.randint(80, 2000),
            rng.randint(2, 25), rng.choice(categories)))
    while len(lines) < 320:
        action = rng.randint(0, 6)
        if action == 0:
            lines.append("STEP")
        elif action == 1:
            lines.append("UNDO")
        elif action == 2:
            lines.append("PRICE %d %d" % (rng.randint(1, 10), rng.randint(10, 6000)))
        elif action == 3:
            lines.append("BUY %d %d" % (rng.randint(1, 10), rng.randint(1, 20)))
        elif action == 4:
            lines.append("MARKET %d" % rng.randint(1, 2000))
        elif action == 5:
            lines.append("ADD %d extra%d %d %d %d %s" % (
                100 + rng.randint(0, 20), rng.randint(0, 999),
                rng.randint(200, 3000), rng.randint(100, 1500),
                rng.randint(0, 10), rng.choice(categories)))
        else:
            lines.append("RANK %d" % rng.randint(0, 10))
    lines.append("STATS")
    lines.append("QUIT")
    return lines


emit("20_stress_adversarial_churn", "stress",
     "interleaved add, price, restock, campaign, tick, undo, rank and stats",
     stress_churn(4048))

manifest = {
    "schema_version": "2.0",
    "task_id": "p324_retail_empire",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_META,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES_META))
