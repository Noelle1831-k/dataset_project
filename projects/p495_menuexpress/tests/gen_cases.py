"""Deterministic generator for the MenuExpress semantic-preservation suite.

Writes tests/cases/*.in and tests/manifest.json. Run with:
    python3 tests/gen_cases.py
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")

TAGS = ["smoke", "functional", "boundary", "control_flow", "error_handling", "stress"]


def stress_scale(seed):
    rng = random.Random(seed)
    out = []
    for i in range(6):
        out.append("ADD_RESTAURANT r%d Kitchen%d %d" % (i, i, 600 + i * 300))
    dish = 0
    for r in range(6):
        for j in range(4):
            out.append("ADD_DISH r%d d%d Item%d %d %d %d tag%d"
                       % (r, dish, dish, 300 + 50 * dish, 200 + 40 * j,
                          120 + 20 * dish, (dish + j) % 5))
            dish += 1
    ops = ["menu", "menu", "menu", "show", "sched", "rank", "stats", "undo", "drop"]
    while len(out) < 600:
        kind = ops[rng.randrange(len(ops))]
        mid = "m%d" % rng.randrange(5)
        rid = "r%d" % rng.randrange(6)
        did = "d%d" % rng.randrange(dish)
        if kind == "menu":
            out.append("MENU_ADD %s %s %s %d" % (mid, rid, did, rng.randrange(1, 5)))
        elif kind == "drop":
            out.append("MENU_DROP %s %s" % (mid, did))
        elif kind == "show":
            out.append("MENU_SHOW %s" % mid)
        elif kind == "sched":
            out.append("SCHEDULE %s %s %d"
                       % (mid, rng.choice(["delivery", "pickup"]),
                          rng.randrange(0, 20000)))
        elif kind == "rank":
            out.append("RANK %d tag%d" % (rng.randrange(1, 5), rng.randrange(5)))
        elif kind == "stats":
            out.append("STATS")
        else:
            out.append("UNDO")
    return out


def stress_churn(seed):
    rng = random.Random(seed)
    out = ["ADD_RESTAURANT r0 Diner 800", "ADD_RESTAURANT r1 Bistro 1400"]
    for j in range(10):
        out.append("ADD_DISH r%d d%d Plate%d %d %d %d t%d"
                   % (j % 2, j, j, 400 + 90 * j, 300 + 70 * j, 200 + 30 * j, j % 3))
    out.append("MENU_ADD m0 r0 d0 3")
    body = ["MENU_ADD m0 r0 d1 2", "MENU_ADD m0 r1 d2 1", "MENU_DROP m0 d0",
            "MENU_SHOW m0", "SCHEDULE m0 delivery 100", "UNDO", "UNDO", "STATS",
            "RANK 3 t0", "MENU_ADD m1 r1 d3 4", "MENU_DROP m0 d3", "SCHEDULE m1 pickup 0"]
    while len(out) < 380:
        pick = rng.randrange(len(body))
        if pick >= 7 and rng.randrange(3) == 0:
            out.append("BAD_%d %d" % (len(out), pick))
        else:
            out.append(body[pick])
    return out


CASES = []


def case(cid, tag, desc, body):
    CASES.append({"id": cid, "tag": tag, "description": desc, "body": body})


case("01_smoke_basic", "smoke", "Add one restaurant, two dishes and list a menu",
     ["ADD_RESTAURANT r1 CornerCafe 900",
      "ADD_DISH r1 d1 Latte 450 300 120 coffee",
      "ADD_DISH r1 d2 Muffin 300 200 380 bakery",
      "MENU_ADD m1 r1 d1 2",
      "MENU_SHOW m1",
      "STATS"])

case("02_smoke_workflow", "smoke", "Full flow: catalog, menu, schedule, undo",
     ["ADD_RESTAURANT r1 SushiGo 1500",
      "ADD_DISH r1 d1 SalmonRoll 900 700 320 sushi",
      "ADD_DISH r1 d2 TunaRoll 1100 800 300 sushi",
      "MENU_ADD m1 r1 d1 1",
      "MENU_ADD m1 r1 d2 2",
      "MENU_SHOW m1",
      "SCHEDULE m1 pickup 5000",
      "STATS",
      "UNDO",
      "STATS"])

case("03_func_restaurant_catalog", "functional",
     "Catalog order, duplicate rejection and TOP tie-break by rid",
     ["ADD_RESTAURANT r7 Seventh 400", "ADD_RESTAURANT r2 Second 500",
      "ADD_RESTAURANT r5 Fifth 600", "ADD_RESTAURANT r2 Again 500",
      "ADD_DISH r7 d1 Alpha 500 100 100 hot", "ADD_DISH r2 d2 Beta 600 100 100 hot",
      "ADD_DISH r5 d3 Gamma 700 100 100 cold",
      "STATS", "RANK 5 hot", "ADD_DISH r5 d4 Delta 800 100 100 cold", "STATS"])

case("04_func_menu_pricing", "functional",
     "Quantity accumulation, clamp at 99 and price-descending row order",
     ["ADD_RESTAURANT r1 Grill 1000",
      "ADD_DISH r1 d1 Burger 1200 800 900 grill",
      "ADD_DISH r1 d2 Fries 300 400 500 side",
      "ADD_DISH r1 d3 Shake 550 300 700 drink",
      "MENU_ADD m1 r1 d1 2", "MENU_ADD m1 r1 d2 3", "MENU_ADD m1 r1 d3 1",
      "MENU_ADD m1 r1 d1 1", "MENU_SHOW m1",
      "MENU_ADD m1 r1 d2 97", "MENU_SHOW m1"])

case("05_func_drop_and_empty", "functional",
     "Dropping lines until the menu is empty, then showing and scheduling it",
     ["ADD_RESTAURANT r1 Deli 750", "ADD_DISH r1 d1 Bagel 400 500 250 bread",
      "ADD_DISH r1 d2 Soup 600 600 300 soup",
      "MENU_ADD m1 r1 d1 1", "MENU_ADD m1 r1 d2 1",
      "MENU_DROP m1 d1", "MENU_SHOW m1", "MENU_DROP m1 d2",
      "MENU_SHOW m1", "SCHEDULE m1 pickup 0", "MENU_DROP m1 d2", "STATS"])

case("06_func_schedule_modes", "functional",
     "Delivery fee cap, pickup zero fee and tax floor division",
     ["ADD_RESTAURANT r1 Bbq 1200",
      "ADD_DISH r1 d1 Ribs 4000 3000 900 bbq",
      "ADD_DISH r1 d2 Salad 1000 500 300 green",
      "MENU_ADD m1 r1 d1 2", "MENU_ADD m1 r1 d2 1",
      "SCHEDULE m1 delivery 0", "MENU_SHOW m1",
      "SCHEDULE m1 pickup 9000", "SCHEDULE m1 delivery 9000", "UNDO"])

case("07_func_rank_tiebreak", "functional",
     "Identical scores resolved by dish count then rid, k truncation",
     ["ADD_RESTAURANT r3 Ccc 500", "ADD_RESTAURANT r1 Aaa 500", "ADD_RESTAURANT r2 Bbb 500",
      "ADD_DISH r3 d3 X 1000 200 200 t", "ADD_DISH r1 d1 Y 1000 200 200 t",
      "ADD_DISH r2 d2 Z 1000 200 200 t", "ADD_DISH r1 d4 W 1000 200 200 t",
      "RANK 5 t", "RANK 1 t", "RANK 50 t", "RANK 2 other"])

case("08_func_undo_restore", "functional",
     "Undo restores deleted lines, prior quantities and prior schedules",
     ["ADD_RESTAURANT r1 Cafe 600", "ADD_DISH r1 d1 Tea 200 200 50 drink",
      "MENU_ADD m1 r1 d1 2", "MENU_ADD m1 r1 d1 3", "MENU_SHOW m1",
      "UNDO", "MENU_SHOW m1", "SCHEDULE m1 pickup 100", "UNDO",
      "MENU_DROP m1 d1", "UNDO", "MENU_SHOW m1", "UNDO", "MENU_SHOW m1"])

case("09_func_stats_aggregate", "functional",
     "Multi-menu subtotal aggregation and tag frequency tie-break",
     ["ADD_RESTAURANT r1 One 100", "ADD_RESTAURANT r2 Two 200",
      "ADD_DISH r1 d1 A 300 100 100 zeta", "ADD_DISH r1 d2 B 400 100 100 alpha",
      "ADD_DISH r2 d3 C 500 100 100 alpha", "ADD_DISH r2 d4 D 600 100 100 zeta",
      "MENU_ADD m1 r1 d1 2", "MENU_ADD m1 r1 d2 1", "MENU_ADD m2 r2 d3 3",
      "MENU_ADD m2 r2 d4 1", "STATS", "MENU_DROP m1 d1", "STATS"])

case("10_func_conflict_matrix", "functional",
     "Menu conflict, dish mismatch and capacity guards stay side-effect free",
     ["ADD_RESTAURANT r1 A1 100", "ADD_RESTAURANT r2 A2 100",
      "ADD_DISH r1 d1 M1 100 100 100 t", "ADD_DISH r2 d2 M2 100 100 100 t",
      "MENU_ADD m1 r1 d1 1", "MENU_ADD m1 r2 d2 1", "MENU_ADD m1 r1 d2 1",
      "MENU_ADD m2 r1 d1 1", "MENU_SHOW m1", "MENU_SHOW m2", "STATS"])

case("11_edge_empty", "boundary", "Whitespace-only input must exit cleanly with no output",
     ["", "   ", "\t", "  \r", ""])

case("12_edge_thresholds", "boundary",
     "Exact inclusive limits and the first value outside every range",
     ["ADD_RESTAURANT r1 Zero 0", "ADD_RESTAURANT r2 Max 86400000",
      "ADD_DISH r1 d1 Cheap 1 0 0 lo", "ADD_DISH r1 d2 Dear 1000000 14400000 5000 hi",
      "MENU_ADD m1 r1 d1 1", "MENU_ADD m1 r1 d2 99", "MENU_SHOW m1",
      "SCHEDULE m1 delivery 604800000", "SCHEDULE m1 pickup 0",
      "RANK 50 lo", "RANK 1 hi"])

case("13_edge_zero_neg_extremes", "boundary",
     "Signed zero, leading zeros, negatives and oversized integers",
     ["ADD_RESTAURANT r1 Ok 007", "ADD_DISH r1 d1 D -0 0 0 t",
      "ADD_RESTAURANT r2 Neg -5", "ADD_DISH r1 d2 E 0010 0 0 t",
      "MENU_ADD m1 r1 d1 -1", "MENU_ADD m1 r1 d1 0",
      "MENU_ADD m1 r1 d1 -0", "SCHEDULE m1 pickup -0",
      "ADD_RESTAURANT r3 Big 99999999999", "ADD_RESTAURANT r4 Hex 0x10",
      "ADD_RESTAURANT r5 Plus +5", "RANK -1 t", "MENU_DROP m1 -1", "STATS"])

case("14_edge_single_and_ties", "boundary",
     "One restaurant, one dish, zero-quantity menus and tag ties",
     ["ADD_RESTAURANT r1 Solo 300", "ADD_DISH r1 d1 Only 999 250 111 solo",
      "STATS", "RANK 1 solo", "MENU_ADD m1 r1 d1 1", "STATS",
      "MENU_SHOW m1", "MENU_DROP m1 d1", "MENU_SHOW m1"])

case("15_cf_early_exits", "control_flow",
     "QUIT stops the stream early; commands after it are never executed",
     ["ADD_RESTAURANT r1 First 100", "STATS", "QUIT",
      "ADD_RESTAURANT r2 Ignored 100", "STATS", "BOOM"])

case("16_cf_loop_continue_break", "control_flow",
     "Blank lines are skipped while alternating mutations keep looping",
     ["", "ADD_RESTAURANT r1 Loop 500", "   ",
      "ADD_DISH r1 d1 A 100 100 100 x", "", "ADD_DISH r1 d2 B 200 100 100 y", "\t",
      "MENU_ADD m1 r1 d1 1", "MENU_ADD m1 r1 d2 1", "MENU_DROP m1 d1",
      "MENU_ADD m1 r1 d1 2", "MENU_DROP m1 d2", "MENU_ADD m1 r1 d2 1",
      "MENU_SHOW m1", "UNDO", "UNDO", "UNDO", "UNDO", "MENU_SHOW m1", "STATS"])

case("17_err_syntax_args", "error_handling",
     "Wrong arity for every command plus malformed tokens",
     ["ADD_RESTAURANT", "ADD_RESTAURANT r1", "ADD_DISH r1 d1 n 1 1 1",
      "MENU_ADD m1 r1", "MENU_DROP m1", "MENU_SHOW", "SCHEDULE m1 delivery",
      "RANK 1", "STATS now", "UNDO extra", "", "MENU_SHOW m1 extra"])

case("18_err_domain_recovery", "error_handling",
     "Domain errors followed by valid recovery commands on the same ids",
     ["ADD_RESTAURANT r1 Fix 100", "ADD_DISH r9 d1 X 100 100 100 t",
      "ADD_DISH r1 d1 X 100 100 100 T", "ADD_RESTAURANT r1 Dup 100",
      "MENU_ADD m1 r9 d1 1", "MENU_ADD m1 r1 d9 1",
      "MENU_SHOW m9", "SCHEDULE m9 delivery 0", "RANK 1 nope",
      "MENU_ADD m1 r1 d1 1", "MENU_SHOW m1", "SCHEDULE m1 delivery 1",
      "MENU_DROP m1 d9", "UNDO", "MENU_SHOW m1", "STATS"])

case("21_func_capacity_limits", "functional",
     "Line capacity at 24 distinct dishes and capacity errors that roll back",
     ["ADD_RESTAURANT r1 Wide 100"] +
     ["ADD_DISH r1 d%02d Item%02d %d 100 100 t" % (i, i, 100 + i) for i in range(26)] +
     ["MENU_ADD m1 r1 d%02d 1" % i for i in range(24)] +
     ["MENU_SHOW m1", "MENU_ADD m1 r1 d24 1", "MENU_ADD m1 r1 d25 1",
      "STATS", "UNDO", "MENU_SHOW m1"])

case("22_func_delivery_fee_curve", "functional",
     "Fee curve across the 900 cent cap and tax flooring per subtotal",
     ["ADD_RESTAURANT r1 Curve 700"] +
     ["ADD_DISH r1 d%d F%d %d 100 100 t" % (i, i, p)
      for i, p in enumerate([100, 2000, 10000, 12000, 20000])] +
     ["MENU_ADD m1 r1 d0 1", "SCHEDULE m1 delivery 0",
      "MENU_DROP m1 d0", "MENU_ADD m1 r1 d1 1", "SCHEDULE m1 delivery 0",
      "MENU_DROP m1 d1", "MENU_ADD m1 r1 d2 1", "SCHEDULE m1 delivery 0",
      "MENU_DROP m1 d2", "MENU_ADD m1 r1 d3 1", "SCHEDULE m1 delivery 0",
      "MENU_DROP m1 d3", "MENU_ADD m1 r1 d4 1", "SCHEDULE m1 delivery 0"])

case("19_stress_scale", "stress", "600-command mixed workload over 6 restaurants",
     stress_scale(2026))

case("20_stress_adversarial_churn", "stress",
     "Interleaved add/drop/undo/schedule churn with injected unknown commands",
     stress_churn(77))


def emit():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p495_menuexpress",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for item in CASES:
        text = "\n".join(item["body"])
        if len(text) > 0:
            text += "\n"
        name = item["id"] + ".in"
        with open(os.path.join(CASES_DIR, name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d tags=%s" % (len(CASES), sorted({c["tag"] for c in CASES})))


emit()
