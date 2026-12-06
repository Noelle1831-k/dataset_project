"""Deterministic generator for the ShopSearch semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
CATS = ["Home", "Tech", "Garden", "Sport"]
SHOPS = ["Alpha", "Beta", "Gamma", "Delta"]


def build(cases, cid, tag, desc, lines):
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def scenario_smoke(cases):
    build(cases, "01_smoke_basic", "smoke", "Basic catalog adds plus search and ranking", [
        "ADD s1 Desk Home 4599 4500 4",
        "ADD s2 Pen Office 199 4800 12",
        "",
        "SEARCH pen",
        "STATS *",
        "TOP 2 *",
        "QUIT",
    ])
    build(cases, "02_smoke_workflow", "smoke", "Full workflow: review, offer, filter, undo, delete", [
        "ADD a Phone Tech 79900 4600 3",
        "REVIEW a 4",
        "REVIEW a 5",
        "OFFER a ShopX 74900",
        "OFFER a ShopY 76900",
        "OFFERS a",
        "TOP 1 *",
        "FILTER Tech 0 80000 0",
        "UPDATE a stock 0",
        "FILTER Tech 0 80000 0",
        "UNDO",
        "SEARCH phone",
        "DEL a",
        "UNDO",
        "STATS *",
    ])


def scenario_functional(cases):
    build(cases, "03_func_add_review", "functional", "Review counters and blended effective ratings", [
        "ADD r1 Alpha Home 1000 4000 7",
        "ADD r2 Beta Home 2000 9000 7",
        "REVIEW r1 5",
        "REVIEW r1 5",
        "REVIEW r1 4",
        "REVIEW r2 1",
        "REVIEW r2 2",
        "REVIEW r2 2",
        "REVIEW r2 3",
        "REVIEW missing 5",
        "TOP 2 Home",
        "STATS Home",
        "OFFERS r1",
    ])
    build(cases, "04_func_offer_compare", "functional", "Retailer price comparison, replacement and spread", [
        "ADD o1 Lamp Home 3000 5000 5",
        "OFFER o1 X 2800",
        "OFFER o1 Y 2600",
        "OFFERS o1",
        "OFFER o1 X 2750",
        "OFFERS o1",
        "FILTER Home 0 3000 0",
        "FILTER Home 0 2599 0",
        "ADD o2 Rug Home 9000 5000 5",
        "OFFER o2 Z 9500",
        "OFFERS o2",
        "STATS Home",
    ])
    build(cases, "05_func_update_fields", "functional", "Field updates across all five mutable fields", [
        "ADD u1 Kettle Home 4000 4200 3",
        "UPDATE u1 price 3500",
        "UPDATE u1 rating 8600",
        "UPDATE u1 stock 0",
        "UPDATE u1 name SteelKettle",
        "UPDATE u1 category Kitchen",
        "SEARCH kettle",
        "FILTER Kitchen 0 4000 8000",
        "UPDATE u1 weight 12",
        "UPDATE u1 rating 12000",
        "UPDATE u1 price -5",
        "UPDATE u1 category Kitchen",
        "STATS Kitchen",
    ])
    build(cases, "06_func_delete_undo", "functional", "Delete then undo restores reviews, offers and prices", [
        "ADD d1 Mixer Home 5000 6000 2",
        "REVIEW d1 5",
        "REVIEW d1 4",
        "OFFER d1 M1 4700",
        "OFFER d1 M2 4600",
        "DEL d1",
        "SEARCH mixer",
        "UNDO",
        "OFFERS d1",
        "SEARCH mixer",
        "UPDATE d1 price 100",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS *",
    ])
    build(cases, "07_func_search_rank", "functional", "Case-insensitive substring search with rating ties", [
        "ADD g1 DeskLamp Home 3000 5000 4",
        "ADD g2 lampstand Home 2500 5000 4",
        "ADD g3 LAMP Home 1500 5000 4",
        "ADD g4 Torch Home 1500 9000 4",
        "ADD g5 lampoff Home 900 9900 0",
        "SEARCH LAMP",
        "SEARCH lamp",
        "SEARCH torch",
        "SEARCH zzz",
        "SEARCH la",
    ])
    build(cases, "08_func_filter_range", "functional", "Inclusive range bounds, categories and wildcards", [
        "ADD f1 Chair Home 5000 4000 3",
        "ADD f2 Table Home 3000 4000 3",
        "ADD f3 Bench Home 3000 6000 3",
        "ADD f4 Cable Tech 500 9900 3",
        "ADD f5 Sofa Home 12000 9500 0",
        "FILTER Home 0 100000000 0",
        "FILTER * 3000 5000 4000",
        "FILTER Tech 0 100000000 10000",
        "FILTER Home 3000 3000 0",
        "FILTER * 0 0 0",
        "FILTER Nope 0 100000000 0",
    ])
    build(cases, "09_func_top_ranking", "functional", "TOP truncation, composite scores and tie-breaks", [
        "ADD k1 Pad Tech 2000 7000 6",
        "ADD k2 Pad Tech 2000 7000 6",
        "ADD k3 Pad Tech 2000 7000 6",
        "ADD k4 Pad Tech 2000 7000 9",
        "REVIEW k4 1",
        "ADD k5 Pad Tech 1000 7000 6",
        "TOP 3 Tech",
        "TOP 10 Tech",
        "TOP 100 *",
        "TOP 0 Tech",
        "TOP 101 Tech",
        "TOP 1 Nope",
    ])
    build(cases, "10_func_stats_aggregate", "functional", "Median parity, integer mean and offer coverage", [
        "ADD t1 A Cat1 100 5000 2",
        "ADD t2 B Cat1 300 7000 2",
        "ADD t3 C Cat1 200 9000 2",
        "ADD t4 D Cat1 900 1000 0",
        "OFFER t1 R1 50",
        "OFFER t1 R1 50",
        "OFFER t2 R2 500",
        "STATS Cat1",
        "STATS *",
        "ADD t5 E Cat2 7 10000 1",
        "ADD t6 F Cat2 8 0 1",
        "STATS Cat2",
        "STATS Cat3",
    ])


def scenario_boundary(cases):
    build(cases, "11_edge_empty", "boundary", "Blank and whitespace-only input produces no output", [
        "",
        "   ",
        "\t",
        "    \t   ",
        "",
        "QUIT",
    ])
    build(cases, "12_edge_thresholds", "boundary", "Exact inclusive bounds for every numeric domain", [
        "ADD e0 ZeroCat Cat0 0 0 0",
        "ADD e1 MaxCat MaxCat 100000000 10000 1000000",
        "REVIEW e1 1",
        "REVIEW e1 5",
        "OFFER e1 Cheap 0",
        "OFFER e1 Pricey 100000000",
        "FILTER * 0 100000000 0",
        "FILTER * 1 1 1",
        "TOP 1 *",
        "TOP 100 *",
        "UPDATE e1 stock 0",
        "FILTER * 0 100000000 0",
        "TOP 100 *",
        "STATS *",
        "ADD e2 Edge Cat 1 1 1",
        "FILTER * 2 1 0",
        "UPDATE e2 rating 10000",
        "UPDATE e2 stock 1000000",
        "TOP 1 *",
    ])
    build(cases, "13_edge_zero_neg_extremes", "boundary", "Zeros, negatives, leading zeros and overflow tokens", [
        "ADD z0 Zed Cat 0 0 0",
        "REVIEW z0 0",
        "REVIEW z0 -3",
        "OFFER z0 Shop -100",
        "OFFER z0 Shop 0",
        "UPDATE z0 stock -1",
        "UPDATE z0 price 999999999999999999999",
        "ADD z1 -5 Cat 007 000900 00001",
        "REVIEW z1 0005",
        "FILTER * -1 10 0",
        "FILTER * 0 10 0",
        "OFFERS z0",
        "STATS *",
    ])
    build(cases, "14_edge_single_and_ties", "boundary", "Single product, offer price ties and identical scores", [
        "ADD q1 Only Solo 100 5000 1",
        "REVIEW q1 5",
        "OFFER q1 B 400",
        "OFFER q1 A 400",
        "OFFERS q1",
        "ADD q2 Twin Solo 100 5000 1",
        "TOP 2 Solo",
        "ADD q1 Duplicate Solo 100 5000 1",
        "STATS Solo",
        "UNDO",
        "STATS Solo",
    ])


def scenario_control(cases):
    build(cases, "15_cf_early_exits", "control_flow", "Guard clauses and QUIT terminating the input loop", [
        "ADD q1 Quux A 900 5000 3",
        "ADD q1 Dup A 100 1000 1",
        "REVIEW missing 2",
        "UPDATE q1 bogus 3",
        "FILTER A 5 1 0",
        "QUIT",
        "ADD never ShouldNotRun A 100 1000 1",
        "SEARCH Quux",
        "STATS *",
    ])
    build(cases, "16_cf_loop_continue_break", "control_flow", "Blank lines skipped, errors recovered, visibility toggles", [
        "",
        "ADD c1 Loop Home 700 5000 2",
        "   ",
        "NOTACOMMAND",
        "REVIEW c1 3",
        "REVIEW c1 0",
        "REVIEW c1 4",
        "REVIEW c1 5",
        "\\t",
        "FILTER Home 0 1000 0",
        "UPDATE c1 stock 0",
        "FILTER Home 0 1000 0",
        "FILTER Home -5 1000 0",
        "UPDATE c1 stock 1",
        "FILTER Home 0 1000 0",
        "UNDO",
        "UNDO",
        "UNDO",
        "TOP 5 *",
        "OFFERS c1",
        "REVIEW c1 1",
    ])


def scenario_errors(cases):
    build(cases, "17_err_syntax_args", "error_handling", "Arity, numeric syntax and unknown commands", [
        "ADD",
        "ADD a b c 1 2",
        "ADD a b c 1 2 3 4",
        "REVIEW",
        "REVIEW a",
        "REVIEW a 2 3",
        "OFFER a b",
        "UPDATE a",
        "DEL",
        "SEARCH",
        "FILTER a 1 2",
        "TOP",
        "STATS",
        "OFFERS",
        "ADD p A B 1.5 2 3",
        "ADD p A B 1 2.0 3",
        "ADD p A B +1 2 3",
        "ADD p A B 1 1e3 3",
        "ADD p A B 0x10 2 3",
        "add p A B 1 2 3",
        "ADD p2 A B 010 010 010",
        "SEARCH A",
    ])
    build(cases, "18_err_domain_recovery", "error_handling", "Domain errors leave state intact and later commands recover", [
        "ADD m1 Good Cat 5000 4000 2",
        "ADD m1 Again Cat 10 10 1",
        "REVIEW nope 3",
        "REVIEW m1 6",
        "OFFER nope X 1",
        "OFFER m1 X -1",
        "UPDATE m1 rating 10001",
        "UPDATE m1 price 100000001",
        "UPDATE m1 stock -2",
        "UPDATE m1 color Red",
        "UPDATE nope stock 9",
        "DEL nope",
        "UNDO",
        "UNDO",
        "UNDO",
        "SEARCH good",
        "STATS Cat",
        "OFFERS m1",
        "TOP 1 Cat",
        "SEARCH " + "miss",
    ])


def scenario_stress(cases):
    rng = random.Random(2026)
    lines = []
    ids = []
    for i in range(120):
        pid = "s%03d" % i
        lines.append("ADD {} Item{} {} {} {} {}".format(
            pid, i, CATS[i % 4], rng.randrange(0, 90000),
            rng.randrange(0, 10001), rng.randrange(0, 25)))
        ids.append(pid)
    for _ in range(200):
        lines.append("REVIEW {} {}".format(rng.choice(ids), rng.randrange(1, 6)))
    for _ in range(150):
        lines.append("OFFER {} {} {}".format(
            rng.choice(ids), rng.choice(SHOPS), rng.randrange(0, 95000)))
    for _ in range(60):
        low = rng.randrange(0, 40000)
        high = low + rng.randrange(0, 60000)
        lines.append("FILTER {} {} {} {}".format(
            rng.choice(CATS + ["*"]), low, high, rng.randrange(0, 10001)))
    for _ in range(30):
        lines.append("TOP {} {}".format(rng.randrange(1, 11), rng.choice(CATS + ["*"])))
    for _ in range(20):
        lines.append("STATS " + rng.choice(CATS + ["*"]))
    for _ in range(20):
        lines.append("SEARCH Item" + str(rng.randrange(0, 120)))
    build(cases, "19_stress_scale", "stress", "600 deterministic commands over a 120 product catalog", lines)

    rng = random.Random(2026)
    lines = []
    for i in range(40):
        lines.append("ADD ch{} Churn{} {} {} {} {}".format(
            i, i, rng.choice(CATS), rng.randrange(0, 50000),
            rng.randrange(0, 10001), rng.randrange(0, 10)))
    for step in range(230):
        pid = "ch" + str(rng.randrange(0, 40))
        action = rng.randrange(0, 8)
        if action == 0:
            lines.append("REVIEW {} {}".format(pid, rng.randrange(1, 6)))
        elif action == 1:
            lines.append("OFFER {} {} {}".format(pid, rng.choice(SHOPS), rng.randrange(0, 60000)))
        elif action == 2:
            field = rng.choice(["price", "rating", "stock"])
            value = rng.randrange(0, 120000) if field == "price" else rng.randrange(0, 12000)
            lines.append("UPDATE {} {} {}".format(pid, field, value))
        elif action == 3:
            lines.append("DEL " + pid)
        elif action == 4:
            lines.append("UNDO")
        elif action == 5:
            lines.append("FILTER {} 0 100000000 0".format(rng.choice(CATS + ["*"])))
        elif action == 6:
            lines.append("TOP {} {}".format(rng.randrange(1, 6), rng.choice(CATS + ["*"])))
        else:
            lines.append("STATS " + rng.choice(CATS + ["*"]))
    build(cases, "20_stress_adversarial_churn", "stress", "270 interleaved mutations, deletes and undos", lines)


def main():
    cases = []
    scenario_smoke(cases)
    scenario_functional(cases)
    scenario_boundary(cases)
    scenario_control(cases)
    scenario_errors(cases)
    scenario_stress(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p484_shopsearch",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
