"""Deterministic generator for the Price Comparison Assistant test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TASK_ID = "p489_price_comparison_assistant"

CASES = []


def emit(cid, tag, desc, lines):
    """Register one case and write its input file."""
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def offer_line(oid, product, retailer, base, ship, coupon, stock, rating):
    return "ADD %s %s %s %d %d %d %d %d" % (
        oid, product, retailer, base, ship, coupon, stock, rating)


def build_smoke():
    emit("01_smoke_basic", "smoke", "One offer added then queried", [
        offer_line("o1", "phone", "shopA", 100000, 500, 1000, 7, 450),
        "QUERY phone",
        "STATS phone",
        "SIZE",
        "DEPTH",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "Add, edit, rank and undo a small catalog", [
        offer_line("a1", "lamp", "bright", 5000, 200, 0, 3, 400),
        offer_line("a2", "lamp", "glow", 4500, 300, 500, 5, 320),
        "OFFER a1 base 4800",
        "TOP lamp 3",
        "UNDO",
        "QUERY lamp - 0 -",
        "QUIT",
    ])


def build_functional():
    emit("03_func_crud_basics", "functional", "Create, read, update and delete one row", [
        offer_line("k1", "kettle", "alpha", 3000, 100, 0, 4, 300),
        "QUERY kettle",
        "OFFER k1 stock 0",
        "QUERY kettle",
        "UPDATE k1 3200 150 250 2 380",
        "QUERY kettle",
        "DELETE k1",
        "QUERY kettle",
        "QUIT",
    ])
    emit("04_func_undo_chain", "functional", "Three-step undo chain restores earlier state", [
        offer_line("u1", "mouse", "mega", 2000, 100, 0, 10, 300),
        "UPDATE u1 2600 180 100 6 420",
        "DELETE u1",
        offer_line("u2", "mouse", "mini", 1800, 90, 0, 8, 250),
        "UNDO 1",
        "QUERY mouse",
        "UNDO 1",
        "QUERY mouse",
        "UNDO 2",
        "QUERY mouse",
        "DEPTH",
        "QUIT",
    ])
    emit("05_func_filter_matrix", "functional", "Ceiling, rating and retailer filters compose", [
        offer_line("f1", "ssd", "north", 9000, 400, 0, 5, 460),
        offer_line("f2", "ssd", "north", 8500, 500, 300, 4, 480),
        offer_line("f3", "ssd", "south", 9200, 0, 0, 6, 300),
        offer_line("f4", "ssd", "east", 7000, 900, 0, 0, 500),
        "QUERY ssd",
        "QUERY ssd - 0 -",
        "QUERY ssd 9000",
        "QUERY ssd - 470 -",
        "QUERY ssd - - north",
        "QUERY ssd 9200 400 north",
        "QUIT",
    ])
    emit("06_func_topk_ties", "functional", "Top-K tie breaking by rating then id", [
        offer_line("t1", "cable", "one", 1500, 0, 0, 3, 450),
        offer_line("t2", "cable", "two", 1500, 0, 0, 3, 450),
        offer_line("t3", "cable", "three", 1500, 0, 0, 3, 500),
        offer_line("t4", "cable", "four", 1400, 100, 0, 2, 200),
        offer_line("t5", "cable", "five", 1300, 0, 0, 0, 500),
        "TOP cable 2",
        "TOP cable 1",
        "TOP cable 9",
        "TOP cable 0",
        "TOP cable 101",
        "QUIT",
    ])
    emit("07_func_coupon_math", "functional", "Coupon floor division and shipping stacking", [
        offer_line("c1", "chair", "wood", 19999, 0, 1500, 2, 400),
        offer_line("c2", "chair", "metal", 19999, 700, 333, 2, 400),
        offer_line("c3", "chair", "glass", 1, 0, 9000, 2, 400),
        "QUERY chair",
        "STATS chair",
        "SAVINGS 20000 12000",
        "SAVINGS 0 100",
        "SAVINGS 500 700",
        "QUIT",
    ])
    emit("08_func_stats_shapes", "functional", "Median, mean and outliers on mixed stocks", [
        offer_line("s1", "tv", "a", 1000, 0, 0, 1, 300),
        offer_line("s2", "tv", "b", 2000, 0, 0, 0, 300),
        offer_line("s3", "tv", "c", 3000, 0, 0, 1, 300),
        offer_line("s4", "tv", "d", 4000, 0, 0, 1, 300),
        "STATS tv",
        "OFFER s2 stock 1",
        "STATS tv",
        "OFFER s4 stock 0",
        "STATS tv",
        "QUIT",
    ])
    emit("09_func_retailer_tie", "functional", "Top retailer tie picks lexicographic winner", [
        offer_line("r1", "pad", "zeta", 500, 0, 0, 1, 300),
        offer_line("r2", "pad", "alpha", 500, 0, 0, 1, 300),
        offer_line("r3", "pad", "zeta", 600, 0, 0, 1, 300),
        offer_line("r4", "pad", "alpha", 600, 0, 0, 0, 300),
        "STATS pad",
        "DELETE r1",
        "STATS pad",
        "QUIT",
    ])
    emit("10_func_cross_command", "functional", "State carries across every command family", [
        offer_line("x1", "desk", "loft", 12000, 900, 500, 4, 470),
        offer_line("x2", "desk", "loft", 11000, 800, 0, 2, 410),
        "TOP desk 2",
        "QUERY desk 11500",
        "OFFER x2 coupon 9000",
        "TOP desk 2",
        "STATS desk",
        "DELETE x1",
        "UNDO",
        "SIZE",
        "DEPTH",
        "QUIT",
    ])


def build_boundary():
    emit("11_edge_empty", "boundary", "Blank and whitespace lines produce no output", [
        "",
        "   ",
        "\t",
        "QUIT",
    ])
    emit("12_edge_thresholds", "boundary", "Inclusive ceiling and rating boundary sweeps", [
        offer_line("b1", "bulb", "x", 1000, 0, 0, 1, 250),
        offer_line("b2", "bulb", "y", 1000, 100, 0, 1, 251),
        offer_line("b3", "bulb", "z", 1000, 0, 1000, 1, 250),
        "QUERY bulb 1000",
        "QUERY bulb 1099",
        "QUERY bulb 1100",
        "QUERY bulb - 250 -",
        "QUERY bulb - 251 -",
        "QUERY bulb 900",
        "QUIT",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero stock, negative numbers and max bounds", [
        offer_line("z1", "fan", "cold", 99999999, 9999999, 9000, 100000, 500),
        offer_line("z2", "fan", "warm", 1, 0, 0, 0, 0),
        "ADD z3 fan cold -1 0 0 0 0",
        "ADD z4 fan cold 100000000 0 0 0 0",
        "ADD z5 fan cold 100 0 9001 0 0",
        "OFFER z1 rating 501",
        "OFFER z2 stock -1",
        "QUERY fan",
        "STATS fan",
        "UNDO 0",
        "UNDO 10000",
        "QUIT",
    ])
    emit("14_edge_single_and_ties", "boundary", "Single row and identical totals with distinct ids", [
        offer_line("e1", "cup", "solo", 700, 0, 0, 1, 100),
        "TOP cup 5",
        "QUERY cup",
        "STATS cup",
        offer_line("e2", "cup", "duo", 600, 100, 0, 1, 100),
        "QUERY cup",
        "TOP cup 5",
        "STATS cup",
        "QUIT",
    ])


def build_control_flow():
    emit("15_cf_early_exits", "control_flow", "Guard clauses short-circuit before mutation", [
        "ADD",
        "ADD only_id",
        "ADD g1 cup solo 500 0 0 1 100 extra",
        "OFFER",
        "OFFER g1",
        "OFFER g1 nope 5",
        "TOP",
        "TOP g1",
        "STATS",
        "STATS g1 g2",
        "DELETE",
        "DELETE ghost",
        "UNDO 1 2",
        "QUIT",
    ])
    emit("16_cf_loop_continue", "control_flow", "Filter loops skip non-matching rows then resume", [
        offer_line("l1", "mug", "a", 900, 0, 0, 0, 300),
        offer_line("l2", "mug", "b", 800, 0, 0, 1, 200),
        offer_line("l3", "mug", "c", 700, 0, 0, 1, 400),
        offer_line("l4", "mug", "d", 600, 0, 0, 1, 400),
        offer_line("l5", "mug", "e", 500, 0, 0, 0, 500),
        "QUERY mug",
        "QUERY mug - 400 -",
        "TOP mug 3",
        "STATS mug",
        "DELETE l4",
        "QUERY mug",
        "UNDO",
        "STATS mug",
        "QUIT",
    ])


def build_errors():
    emit("17_err_syntax_args", "error_handling", "Malformed verbs, arity and types are rejected", [
        "BOGUS a b c",
        "ADD a1 p r",
        "ADD a2 p r x y z w v",
        "OFFER a2 base nine",
        "UPDATE a2 1 2 3",
        "add a3 p r 100 0 0 1 100",
        "OFFER a3 BASE 200",
        "QUERY",
        "TOP a3 -1",
        "TOP a3 abc",
        "STATS",
        "UNDO abc",
        "SAVINGS x y",
        "SIZE 1",
        "DEPTH 1",
        "QUIT",
    ])
    emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "DELETE missing",
        "OFFER missing base 10",
        offer_line("d1", "pen", "ink", 200, 0, 0, 1, 300),
        "ADD d1 pen ink 300 0 0 1 300",
        "OFFER d1 coupon 9500",
        "OFFER d1 ship 10000000",
        "UPDATE d1 0 0 0 1 300",
        "QUERY pen",
        "DELETE d1",
        "QUERY pen",
        "UNDO 1",
        "QUERY pen",
        "STATS pen",
        "QUIT",
    ])


def build_stress():
    rng = random.Random(2026)
    products = ["phone", "lamp", "kettle", "mouse", "ssd", "chair", "tv", "pad", "desk", "cup"]
    retailers = ["north", "south", "east", "west", "central"]
    lines = []
    ids = []
    for i in range(400):
        oid = "s%03d" % i
        product = products[rng.randrange(len(products))]
        retailer = retailers[rng.randrange(len(retailers))]
        base = rng.randrange(100, 50000)
        ship = rng.randrange(0, 900)
        coupon = rng.randrange(0, 4000)
        stock = rng.randrange(0, 6)
        rating = rng.randrange(0, 501)
        lines.append(offer_line(oid, product, retailer, base, ship, coupon, stock, rating))
        ids.append(oid)
    for _ in range(120):
        pick = ids[rng.randrange(len(ids))]
        field = ["base", "ship", "coupon", "stock", "rating"][rng.randrange(5)]
        values = {
            "base": rng.randrange(100, 50000),
            "ship": rng.randrange(0, 900),
            "coupon": rng.randrange(0, 4000),
            "stock": rng.randrange(0, 6),
            "rating": rng.randrange(0, 501),
        }
        lines.append("OFFER %s %s %d" % (pick, field, values[field]))
    for i in range(50):
        product = products[rng.randrange(len(products))]
        ceiling = rng.randrange(2000, 60000)
        lines.append("QUERY %s %d" % (product, ceiling))
        lines.append("TOP %s %d" % (product, rng.randrange(1, 8)))
        lines.append("STATS %s" % product)
    for i in range(30):
        lines.append("UNDO %d" % rng.randrange(1, 6))
    lines.append("SIZE")
    lines.append("DEPTH")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", "600+ mixed commands over a 400-row catalog",
         lines)

    rng = random.Random(777)
    lines = []
    for i in range(40):
        oid = "c%02d" % i
        product = products[i % len(products)]
        lines.append(offer_line(oid, product, retailers[i % len(retailers)],
                                rng.randrange(100, 9000), rng.randrange(0, 400),
                                rng.randrange(0, 2000), rng.randrange(0, 4),
                                rng.randrange(0, 501)))
    for i in range(220):
        action = rng.randrange(0, 6)
        oid = "c%02d" % rng.randrange(0, 45)
        if action == 0:
            lines.append(offer_line(oid, products[rng.randrange(len(products))],
                                    retailers[rng.randrange(len(retailers))],
                                    rng.randrange(100, 9000), rng.randrange(0, 400),
                                    rng.randrange(0, 2000), rng.randrange(0, 4),
                                    rng.randrange(0, 501)))
        elif action == 1:
            lines.append("UPDATE %s %d %d %d %d %d" % (
                oid, rng.randrange(100, 9000), rng.randrange(0, 400),
                rng.randrange(0, 2000), rng.randrange(0, 4), rng.randrange(0, 501)))
        elif action == 2:
            lines.append("DELETE %s" % oid)
        elif action == 3:
            lines.append("UNDO %d" % rng.randrange(1, 4))
        elif action == 4:
            lines.append("QUERY %s" % products[rng.randrange(len(products))])
        else:
            lines.append("TOP %s %d" % (products[rng.randrange(len(products))],
                                        rng.randrange(1, 6)))
    lines.append("STATS cup")
    lines.append("SIZE")
    lines.append("DEPTH")
    lines.append("QUIT")
    emit("20_stress_adversarial_churn", "stress",
         "Interleaved add/update/delete/undo churn on a shared id pool", lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    doc = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(doc, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
