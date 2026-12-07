#!/usr/bin/env python3
"""Generate the deterministic 20-case QuickBite Plus conformance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST = []


def add(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    block = list(lines)
    if not block or block[-1].split()[0].upper() not in ("EXIT", "QUIT"):
        block.append("EXIT")
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(block) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(dish_id, restaurant, price, rating, prep, cuisine, diet):
    return ("REGISTER id=%s restaurant=%s price=%d rating=%d prep=%d cuisine=%s diet=%s"
            % (dish_id, restaurant, price, rating, prep, cuisine, diet))


def base_catalog():
    return [
        reg("d01", "ramen_lab", 1200, 9000, 15, "japanese", "omnivore"),
        reg("d02", "green_bowl", 800, 9200, 10, "thai", "vegan"),
        reg("d03", "pasta_house", 1600, 8400, 22, "italian", "vegetarian"),
        reg("d04", "taco_spot", 600, 7800, 8, "mexican", "omnivore"),
        reg("d05", "curry_club", 2000, 9600, 30, "indian", "vegan"),
        reg("d06", "sushi_go", 2400, 8800, 18, "japanese", "pescatarian"),
    ]


add("01_smoke_basic", "smoke", "Empty catalog, one registration, filtered discovery, report.",
    ["FILTER", "REPORT", reg("a1", "bite", 1000, 8500, 12, "thai", "vegan"),
     "FILTER sort=price order=asc limit=3", "REPORT"])

add("02_smoke_workflow", "smoke", "Register, edit, plan, undo plan, and render a final report.",
    ["REGISTER id=k1 restaurant=kitchen price=1500 rating=9100 prep=20 cuisine=thai diet=vegan",
     "REGISTER id=k2 restaurant=oven price=700 rating=8700 prep=9 cuisine=italian diet=omnivore",
     "UPDATE id=k1 price=1400 rating=9300",
     "PLAN user=u1 budget=2200 count=2 mode=delivery",
     "FILTER cuisine=thai limit=2", "ROLLBACK steps=1", "REPORT"])

add("03_func_register_filter", "functional", "All predicate branches and id-ordered filtering.",
    base_catalog() + [
        "FILTER max_price=1000 min_rating=8000 sort=price order=asc limit=20",
        "FILTER cuisine=japanese sort=id limit=20",
        "FILTER diet=vegan min_rating=9000 sort=rating limit=20",
        "FILTER max_price=999 sort=value limit=3", "REPORT"])

add("04_func_update_fields", "functional", "Every mutable field, inactive filtering, and report.",
    base_catalog() + [
        "UPDATE id=d02 price=700", "UPDATE id=d02 rating=9500",
        "UPDATE id=d02 prep=7", "UPDATE id=d02 active=0",
        "FILTER active=0 sort=id", "FILTER active=1 cuisine=thai", "REPORT"])

add("05_func_remove_state", "functional", "Remove lookup behavior followed by filter and rollback.",
    base_catalog() + [
        "REMOVE id=d04", "REMOVE id=d04", "FILTER diet=omnivore sort=id",
        "ROLLBACK steps=1", "FILTER diet=omnivore sort=id", "REPORT"])

add("06_func_filter_sorting", "functional", "Ascending and descending scans for every sort key.",
    base_catalog() + [
        "FILTER sort=price order=desc limit=6", "FILTER sort=price order=asc limit=6",
        "FILTER sort=rating order=desc limit=4", "FILTER sort=prep order=asc limit=4",
        "FILTER sort=value order=desc limit=3", "FILTER sort=id order=desc limit=6"])

add("07_func_filter_ties", "functional", "Equal primary keys must fall back to ascending id.",
    [
        reg("t01", "alpha", 1000, 9000, 10, "thai", "vegan"),
        reg("t03", "gamma", 1000, 9000, 10, "thai", "vegan"),
        reg("t02", "beta", 1000, 9000, 10, "thai", "vegan"),
        reg("t00", "zero", 1000, 9000, 10, "thai", "vegan"),
        "FILTER sort=price order=asc limit=4", "FILTER sort=price order=desc limit=4",
        "FILTER sort=id order=asc limit=4", "FILTER sort=id order=desc limit=4",
        "FILTER sort=rating order=desc limit=3"])

add("08_func_plan_budget", "functional", "Pickup, delivery fee, cuisine narrowing, unique picks.",
    [
        reg("p1", "one", 0, 9000, 5, "thai", "vegan"),
        reg("p2", "two", 499, 9500, 6, "thai", "vegan"),
        reg("p3", "three", 1000, 9900, 7, "thai", "vegan"),
        reg("p4", "four", 2500, 8800, 8, "italian", "omnivore"),
        "PLAN user=a budget=499 count=3 mode=delivery",
        "PLAN user=b budget=1000 count=1 cuisine=thai",
        "PLAN user=c budget=3000 count=2 mode=pickup",
        "PLAN user=d budget=1200 count=4 mode=delivery",
        "PLAN user=e budget=999 count=2 mode=pickup cuisine=italian",
        "REPORT"])

add("09_func_rollback_chain", "functional", "Single and multi-step reverse replay with recovery.",
    base_catalog() + [
        "UPDATE id=d01 price=1300", "REMOVE id=d03", "PLAN user=r budget=5000 count=3",
        "ROLLBACK steps=1", "ROLLBACK steps=2", "FILTER sort=id limit=6",
        "ROLLBACK steps=9", "ROLLBACK", "REPORT"])

add("10_func_report_metrics", "functional", "Even-size median, nearest-rank percentile, counters.",
    [
        reg("m1", "r1", 100, 9000, 5, "thai", "vegan"),
        reg("m2", "r2", 300, 9500, 6, "thai", "vegan"),
        reg("m3", "r3", 500, 8000, 7, "italian", "omnivore"),
        reg("m4", "r4", 700, 10000, 8, "italian", "omnivore"),
        "UPDATE id=m3 active=0", "PLAN user=m budget=2000 count=2 mode=pickup",
        "REPORT", "ROLLBACK", "REPORT"])

add("11_edge_empty", "boundary", "Empty filters, plans, rollback journal, and report zeros.",
    ["FILTER", "FILTER cuisine=missing", "FILTER active=0",
     "PLAN user=x budget=0 count=1", "ROLLBACK", "REPORT"])

add("12_edge_thresholds", "boundary", "Inclusive price/rating/prep and fee-budget edges.",
    [
        reg("e0", "free", 0, 0, 1, "free", "any"),
        reg("e1", "line", 1000, 9000, 10, "thai", "vegan"),
        reg("e2", "over", 1001, 9001, 11, "thai", "vegan"),
        reg("e3", "max", 200000, 10000, 180, "lux", "any"),
        "FILTER max_price=0 min_rating=0",
        "FILTER max_price=1000 min_rating=9000",
        "FILTER max_price=1001 min_rating=9001",
        "FILTER max_price=200000 min_rating=10000",
        "PLAN user=t budget=499 count=1 mode=delivery",
        "PLAN user=t2 budget=498 count=1 mode=delivery",
        "PLAN user=t3 budget=0 count=1 mode=pickup",
        "UPDATE id=e3 active=0", "FILTER active=0 sort=id", "REPORT"])

add("13_edge_zero_neg_extremes", "boundary", "Negative and out-of-range scalars recover into valid state.",
    [
        "REGISTER id=n1 restaurant=neg price=-1 rating=5000 prep=5 cuisine=thai diet=vegan",
        "REGISTER id=n2 restaurant=neg price=10 rating=-1 prep=5 cuisine=thai diet=vegan",
        "REGISTER id=n3 restaurant=neg price=10 rating=5000 prep=0 cuisine=thai diet=vegan",
        "REGISTER id=n4 restaurant=neg price=10 rating=5000 prep=181 cuisine=thai diet=vegan",
        "REGISTER id=n5 restaurant=neg price=200001 rating=5000 prep=5 cuisine=thai diet=vegan",
        "REGISTER id=n6 restaurant=neg price=10 rating=10001 prep=5 cuisine=thai diet=vegan",
        reg("z0", "zero", 0, 0, 180, "free", "any"),
        "UPDATE id=absent price=-5", "PLAN user=z budget=0 count=1 mode=pickup",
        "PLAN user=z2 budget=0 count=1 mode=delivery", "ROLLBACK steps=-1",
        "FILTER max_price=0", "REPORT"])

add("14_edge_single_and_ties", "boundary", "Single record, repeated keys, and over-sized plan count.",
    [
        reg("solo", "only", 0, 10000, 1, "thai", "vegan"),
        "FILTER limit=1", "PLAN user=solo budget=0 count=12",
        reg("b", "tie", 1000, 9000, 10, "thai", "vegan"),
        reg("a", "tie", 1000, 9000, 10, "thai", "vegan"),
        reg("c", "tie", 1000, 9000, 10, "thai", "vegan"),
        "UPDATE id=b active=0", "FILTER active=1 sort=price limit=1",
        "PLAN user=tie budget=2000 count=12 mode=pickup", "ROLLBACK", "REPORT"])

add("15_cf_early_exits", "control_flow", "Blank-line continuation, rejected EXIT args, then QUIT.",
    ["", "   ", "REPORT", "EXIT extra=1", "FILTER", "REPORT", "QUIT"])

add("16_cf_loop_continue_break", "control_flow", "Generated guarded registrations and alternating filters.",
    [""] + [reg("l%02d" % i, "loop%d" % (i % 3), i * 100, 5000 + i * 100,
                1 + i, ["thai", "italian", "mexican"][i % 3], ["vegan", "omnivore"][i % 2])
              for i in range(12)] + [
        "FILTER min_rating=6300 max_price=500 sort=price order=asc limit=2",
        "FILTER min_rating=6700 max_price=500 sort=price order=asc limit=2",
        "UNKNOWN key=value", "FILTER cuisine=thai diet=vegan sort=id", "REPORT"])

add("17_err_syntax_args", "error_handling", "Malformed lines, duplicate keys, bad types, then recovery.",
    ["REGISTER", "REGISTER id", "BOGUS=1", "REGISTER id=x id=y", "REGISTER id=x id=y",
     "REGISTER id=x restaurant=r price=1 rating=1 prep=1 cuisine=c diet=d extra=1",
     "REGISTER id=x restaurant=r price=1.5 rating=1 prep=1 cuisine=c diet=d",
     "REGISTER id=x restaurant=r price=1 rating=1 prep=1 cuisine=c",
     "WRONG id=x", reg("ok1", "recover", 1000, 8000, 10, "thai", "vegan"),
     "FILTER limit=0", "FILTER sort=bogus", "FILTER order=sideways",
     "FILTER sort=id limit=1", "REPORT"])

add("18_err_domain_recovery", "error_handling", "Duplicate, missing, budget, mode and no-match recovery.",
    [
        reg("r1", "recover", 1200, 8000, 10, "thai", "vegan"),
        "REGISTER id=r1 restaurant=other price=100 rating=9000 prep=1 cuisine=thai diet=vegan",
        "UPDATE id=missing price=100", "UPDATE id=r1 bogus=1", "REMOVE id=missing",
        "PLAN user=q budget=100 count=1", "PLAN user=q budget=1000 count=1 mode=walk",
        "PLAN user=q budget=1000 count=1 cuisine=italian",
        "ROLLBACK", "REMOVE id=r1", "ROLLBACK", "ROLLBACK",
        "FILTER", "REPORT"])

scale = []
for i in range(480):
    scale.append(reg("s%03d" % i, "kitchen%d" % (i % 17), RNG.randint(0, 8000),
                     RNG.randint(0, 10000), RNG.randint(1, 60),
                     ["thai", "italian", "mexican", "indian", "japanese"][i % 5],
                     ["vegan", "omnivore", "vegetarian"][i % 3]))
for _ in range(50):
    scale.append("UPDATE id=s%03d price=%d rating=%d" % (
        RNG.randint(0, 479), RNG.randint(0, 8000), RNG.randint(0, 10000)))
for _ in range(20):
    scale.append("REMOVE id=s%03d" % RNG.randint(0, 479))
for _ in range(20):
    scale.append("FILTER cuisine=%s sort=value limit=%d" % (
        RNG.choice(["thai", "italian", "mexican", "indian", "japanese"]), RNG.randint(1, 8)))
for i in range(20):
    scale.append("PLAN user=bulk%d budget=%d count=%d mode=%s" % (
        i, RNG.randint(0, 12000), RNG.randint(1, 6), RNG.choice(["pickup", "delivery"])))
for _ in range(15):
    scale.append("REPORT")
for _ in range(20):
    scale.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
add("19_stress_scale", "stress", "650 deterministic registrations, edits, scans and plans.", scale)

churn = [reg("c%03d" % i, "churn%d" % (i % 4), RNG.randint(0, 5000),
             RNG.randint(4000, 10000), RNG.randint(1, 40),
             RNG.choice(["thai", "italian", "mexican"]),
             RNG.choice(["vegan", "omnivore"])) for i in range(20)]
known = ["c%03d" % i for i in range(20)]
for step in range(280):
    mode = step % 6
    if mode == 0:
        new_id = "c%03d" % (20 + step // 2)
        churn.append(reg(new_id, "churn%d" % (step % 5), RNG.randint(0, 5000),
                         RNG.randint(4000, 10000), RNG.randint(1, 40),
                         RNG.choice(["thai", "italian", "mexican"]),
                         RNG.choice(["vegan", "omnivore"])))
        known.append(new_id)
    elif mode == 1:
        churn.append("UPDATE id=%s price=%d active=%d" % (
            RNG.choice(known), RNG.randint(0, 5000), RNG.randint(0, 1)))
    elif mode == 2:
        churn.append("REMOVE id=%s" % RNG.choice(known))
    elif mode == 3:
        churn.append("PLAN user=churn%d budget=%d count=%d mode=%s" % (
            step // 6, RNG.randint(0, 8000), RNG.randint(1, 4),
            RNG.choice(["pickup", "delivery"])))
    elif mode == 4:
        churn.append("FILTER cuisine=%s sort=%s order=%s limit=3" % (
            RNG.choice(["thai", "italian", "mexican"]),
            RNG.choice(["value", "rating", "price", "prep", "id"]),
            RNG.choice(["asc", "desc"])))
    else:
        churn.append("ROLLBACK steps=%d" % RNG.randint(1, 2))
add("20_stress_adversarial_churn", "stress", "300 interleaved create/update/remove/plan/undo cycles.", churn)

MANIFEST.sort(key=lambda item: item["id"])
manifest = {
    "schema_version": "2.0",
    "task_id": "p493_quickbite_plus",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(MANIFEST))
