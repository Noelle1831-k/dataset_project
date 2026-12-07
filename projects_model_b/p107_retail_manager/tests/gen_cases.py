"""Generate deterministic Retail Manager inputs and manifest (seed 7777)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
MANIFEST = []


def add(cid, tag, lines, description):
    """Persist one input case and append its manifest descriptor."""
    body = "\n".join(line for line in lines if line is not None)
    if not body.endswith("\n"):
        body += "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    MANIFEST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def product_lines(count=6):
    """Return deterministic catalog setup commands."""
    lines = []
    for index in range(count):
        lines.append("STOCK sku=sku%02d qty=%d cost=%d price=%d" % (
            index, 40 + index * 9, 25 + index * 7, 90 + index * 13))
    return lines


def main():
    """Build all 20 cases across the six required tags."""
    os.makedirs(CASES, exist_ok=True)
    add("01_smoke_basic", "smoke", [
        "INIT cash=200000 capacity=1500 staff=3",
        "STOCK sku=cola qty=200 cost=80 price=220",
        "STOCK sku=chips qty=120 cost=150 price=350",
        "TICK demand=140 staff=3 marketing=500",
        "REPORT", "EXIT"], "init, stock, sell and report")

    add("02_smoke_workflow", "smoke", [
        "INIT cash=300000 capacity=2000 staff=4",
        "STOCK sku=milk qty=90 cost=60 price=140",
        "STOCK sku=bread qty=70 cost=40 price=110",
        "TICK demand=90 staff=4 marketing=0",
        "FILTER sort=sold order=desc limit=2",
        "ROLLBACK steps=1", "TICK demand=60 staff=2 marketing=300",
        "REPORT", "EXIT"], "complete small workflow")

    add("03_func_init_stock", "functional", [
        "INIT cash=100000 capacity=500 staff=1",
        "STOCK sku=a qty=20 cost=10 price=30",
        "INIT cash=75000 capacity=300 staff=2",
        "STOCK sku=b qty=30 cost=5 price=25",
        "REPORT", "EXIT"], "INIT resets catalog and journals")

    add("04_func_restock", "functional", [
        "INIT cash=180000 capacity=800 staff=2",
        "STOCK sku=tea qty=40 cost=50 price=120",
        "STOCK sku=tea qty=25 cost=55 price=135",
        "STOCK sku=tea qty=10 cost=45 price=125",
        "FILTER sort=sku order=asc limit=3", "REPORT", "EXIT"],
        "restock merges quantity and refreshes price")

    add("05_func_tick_sales", "functional", [
        "INIT cash=250000 capacity=1600 staff=3",
        "STOCK sku=red qty=100 cost=40 price=100",
        "STOCK sku=blue qty=100 cost=60 price=200",
        "TICK demand=30 staff=1 marketing=0",
        "TICK demand=200 staff=5 marketing=900",
        "TICK demand=0 staff=0 marketing=10000", "REPORT", "EXIT"],
        "demand allocation, capped stock and daily costs")

    add("06_func_filter_asc", "functional", [
        "INIT cash=400000 capacity=3000 staff=2",
        "STOCK sku=gadget qty=12 cost=90 price=500",
        "STOCK sku=notepad qty=50 cost=10 price=45",
        "STOCK sku=pen qty=80 cost=3 price=20",
        "STOCK sku=bag qty=25 cost=110 price=260",
        "FILTER min_price=40 max_price=300 sort=price order=asc limit=3",
        "FILTER min_price=40 max_price=300 sort=stock order=asc limit=50",
        "EXIT"], "inclusive price predicates and ascending order")

    add("07_func_filter_desc", "functional", [
        "INIT cash=350000 capacity=3000 staff=1",
        "STOCK sku=aa qty=30 cost=20 price=70",
        "STOCK sku=ab qty=30 cost=20 price=70",
        "STOCK sku=ac qty=15 cost=26 price=90",
        "STOCK sku=ad qty=80 cost=5 price=35",
        "TICK demand=80 staff=2 marketing=100",
        "FILTER sort=price order=desc limit=2",
        "FILTER sort=sold order=desc limit=4", "EXIT"],
        "descending primary key with ascending SKU ties")

    add("08_func_rollback_one", "functional", [
        "INIT cash=100000 capacity=400 staff=2",
        "STOCK sku=x qty=50 cost=10 price=40",
        "TICK demand=30 staff=1 marketing=0",
        "ROLLBACK steps=1", "REPORT",
        "STOCK sku=x qty=20 cost=12 price=50",
        "STOCK sku=y qty=10 cost=8 price=30", "ROLLBACK steps=2",
        "REPORT", "EXIT"], "single rollback and redo truncation")

    add("09_func_rollback_chain", "functional", [
        "INIT cash=500000 capacity=2000 staff=2",
        "STOCK sku=p qty=100 cost=20 price=60",
        "STOCK sku=q qty=100 cost=30 price=90",
        "TICK demand=160 staff=2 marketing=200",
        "STOCK sku=r qty=60 cost=40 price=130",
        "ROLLBACK steps=3", "REPORT",
        "TICK demand=40 staff=1 marketing=0",
        "ROLLBACK steps=1", "TICK demand=200 staff=4 marketing=500",
        "REPORT", "EXIT"], "multi-step journal replay chains")

    add("10_func_report", "functional", [
        "INIT cash=600000 capacity=2400 staff=4",
        "STOCK sku=alpha qty=64 cost=25 price=75",
        "STOCK sku=beta qty=48 cost=30 price=101",
        "STOCK sku=gamma qty=52 cost=19 price=83",
        "TICK demand=220 staff=3 marketing=400",
        "TICK demand=20 staff=1 marketing=0",
        "TICK demand=300 staff=5 marketing=1000",
        "REPORT", "EXIT"], "profit margin, median and top SKU rollup")

    add("11_edge_empty", "boundary", [
        "", "   ", "INIT cash=1000 capacity=10 staff=0",
        "FILTER", "FILTER sort=price order=desc limit=1",
        "REPORT", "", "TICK demand=0 staff=0 marketing=0",
        "REPORT", "EXIT"], "blank lines and empty catalog paths")

    add("12_edge_thresholds", "boundary", [
        "INIT cash=5000 capacity=50 staff=0",
        "STOCK sku=edge qty=50 cost=1 price=50",
        "STOCK sku=edge qty=1 cost=0 price=100000",
        "FILTER min_price=50 max_price=50 sort=sku order=asc limit=10",
        "FILTER min_price=51 max_price=50",
        "TICK demand=0 staff=0 marketing=0",
        "TICK demand=10000 staff=100 marketing=10000",
        "ROLLBACK steps=3", "ROLLBACK steps=4",
        "REPORT", "EXIT"], "exact capacity, price bounds and rollback sweep")

    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT cash=0 capacity=1 staff=0",
        "STOCK sku=free qty=1 cost=0 price=1",
        "STOCK sku=free qty=-1 cost=-2 price=-3",
        "STOCK sku=free qty=2 cost=0 price=1",
        "TICK demand=-5 staff=-1 marketing=0",
        "TICK demand=0 staff=0 marketing=0",
        "FILTER min_price=-10 max_price=0",
        "ROLLBACK steps=0", "ROLLBACK steps=1", "REPORT", "EXIT"],
        "zeros, negative inputs and zero-cash boundary")

    add("14_edge_single_ties", "boundary", [
        "INIT cash=90000 capacity=600 staff=1",
        "STOCK sku=zz qty=20 cost=10 price=50",
        "STOCK sku=yy qty=20 cost=10 price=50",
        "STOCK sku=xx qty=20 cost=10 price=50",
        "STOCK sku=www qty=20 cost=10 price=50",
        "TICK demand=60 staff=1 marketing=0",
        "FILTER sort=price order=asc limit=4",
        "FILTER sort=stock order=desc limit=2",
        "FILTER min_price=50 max_price=50 sort=sold order=desc limit=3",
        "EXIT"], "single-price tie ordering across sort modes")

    add("15_cf_early_exits", "control_flow", [
        "INIT cash=20000 capacity=100 staff=2",
        "EXIT", "STOCK sku=ignored qty=1 cost=1 price=1",
        "REPORT", "TICK demand=100 staff=2 marketing=0", "EXIT"],
        "EXIT short-circuits the remaining stream")

    add("16_cf_loop_continue_break", "control_flow", [
        "", "INIT cash=100000 capacity=400 staff=1", "",
        "STOCK sku=ok qty=10 cost=5 price=20",
        "BOGUS command", "",
        "FILTER limit=0", "",
        "STOCK sku=bad! qty=10 cost=1 price=2",
        "REPORT", "TICK demand=10 staff=1 marketing=0",
        "ROLLBACK steps=1", "ROLLBACK steps=99", "REPORT", "EXIT"],
        "blank-line continue, route guards and recovery")

    add("17_err_syntax_args", "error_handling", [
        "INIT cash=abc capacity=100 staff=1",
        "INIT cash=100 capacity=100 staff=1 extra=2",
        "INIT cash=10 capacity=10 staff=1",
        "STOCK sku=x qty=5 cost=2",
        "STOCK sku=x qty=5 cost=2 price=9 price=8",
        "STOCK sku=x=q qty=5 cost=2 price=8",
        "TICK demand=1 staff=1 marketing=1 junk",
        "FILTER sort=price order=sideways limit=2",
        "REPORT extra=1", "EXIT"], "malformed syntax, duplicate keys and arguments")

    add("18_err_domain_recovery", "error_handling", [
        "STOCK sku=a qty=1 cost=1 price=2",
        "INIT cash=10000 capacity=100 staff=1",
        "STOCK sku=a qty=101 cost=1 price=2",
        "STOCK sku=b qty=10 cost=2000 price=3",
        "STOCK sku=valid qty=10 cost=2 price=10",
        "ROLLBACK steps=1", "ROLLBACK steps=1",
        "STOCK sku=bad! qty=1 cost=1 price=1",
        "TICK demand=10 staff=2 marketing=0",
        "FILTER min_price=20 max_price=10",
        "REPORT", "EXIT"], "domain errors followed by valid recovery")

    scale = ["INIT cash=1000000 capacity=6000 staff=3"]
    for index in range(20):
        scale.append("STOCK sku=p%02d qty=50 cost=%d price=%d" % (
            index, 15 + index, 60 + index * 3))
    for cycle in range(160):
        sku = "p%02d" % (cycle % 20)
        scale.append("STOCK sku=%s qty=20 cost=%d price=%d" % (
            sku, 20 + cycle % 31, 70 + (cycle * 7) % 60))
        scale.append("TICK demand=%d staff=%d marketing=%d" % (
            (cycle * 37) % 400, cycle % 6, (cycle * 23) % 500))
        scale.append("FILTER sort=sold order=desc limit=5")
        scale.append("REPORT")
    scale.append("EXIT")
    add("19_stress_scale", "stress", scale, "664-command deterministic scale run")

    churn = ["INIT cash=900000 capacity=5000 staff=2"]
    for index in range(15):
        churn.append("STOCK sku=c%02d qty=%d cost=%d price=%d" % (
            index, 80, 12 + index, 50 + index * 5))
    for cycle in range(700):
        action = RNG.randrange(5)
        sku = "c%02d" % RNG.randrange(15)
        if action == 0:
            churn.append("STOCK sku=%s qty=%d cost=%d price=%d" % (
                sku, RNG.randrange(5, 31), RNG.randrange(3, 40), RNG.randrange(30, 160)))
        elif action == 1:
            churn.append("TICK demand=%d staff=%d marketing=%d" % (
                RNG.randrange(0, 500), RNG.randrange(0, 6), RNG.randrange(0, 800)))
        elif action == 2:
            churn.append("FILTER min_price=%d max_price=%d sort=%s order=%s limit=%d" % (
                RNG.randrange(0, 80), RNG.randrange(100, 220),
                RNG.choice(["price", "stock", "sold", "sku"]),
                RNG.choice(["asc", "desc"]), RNG.randrange(1, 8)))
        elif action == 3:
            churn.append("ROLLBACK steps=%d" % RNG.randrange(1, 5))
        else:
            churn.append("REPORT")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", churn,
        "722-command interleaved mutation, rollback and query churn")

    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump({"schema_version": "2.0", "task_id": "p107_retail_manager",
                   "default_timeout_ms": 2000, "float_tol": None,
                   "cases": MANIFEST}, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(MANIFEST))


if __name__ == "__main__":
    main()
