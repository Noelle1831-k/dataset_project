#!/usr/bin/env python3
"""Deterministic generator for the Inventory Trading Board test suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
CASES = []
CATS = ["gear", "potion", "weapon", "scroll", "food"]


def add(case_id, tag, lines, description):
    # Materialise one stdin fixture and register its manifest entry.
    os.makedirs(CASES_DIR, exist_ok=True)
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="ascii") as handle:
        if lines:
            handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "REGISTER mira Ranger",
    "REGISTER dax Rogue",
    "POST blade mira sword gear 2 1200",
    "BUY blade dax 1",
], "Two registrations, one listing and a single purchase.")

add("02_smoke_workflow", "smoke", [
    "REGISTER mira Ranger",
    "REGISTER dax Rogue",
    "POST blade mira sword gear 2 1200",
    "POST tonic dax potion consumable 5 300",
    "BUY blade dax 2",
    "RATE mira 5",
    "FILTER gear 5000",
    "REMOVE tonic dax",
    "ROLLBACK 2",
    "EXIT",
], "Full happy path across every command verb.")

add("03_func_register_dup", "functional", [
    "REGISTER alpha Knight",
    "REGISTER alpha Squire",
    "REGISTER beta Mage",
    "REGISTER gamma",
    "RATE beta 4",
    "RATE beta 5",
    "FILTER gear 100",
], "Duplicate registration followed by a fresh trader.")

add("04_func_post_lifecycle", "functional", [
    "REGISTER seller Smith",
    "REGISTER other Buyer",
    "POST l1 seller sword gear 3 500",
    "POST l2 seller potion potion 10 25",
    "POST l2 seller shield gear 1 900",
    "POST l3 ghost orb gear 1 100",
    "POST l4 seller gems scroll 0 100",
    "POST l5 seller gems scroll 1 0",
    "FILTER * 1000",
], "Listing creation, duplicate ids, unknown sellers and bad quantities.")

add("05_func_buy_partial", "functional", [
    "REGISTER seller Smith",
    "REGISTER buyer Jones",
    "POST stack seller ore gear 10 1234",
    "BUY stack buyer 3",
    "BUY stack buyer 7",
    "BUY stack buyer 1",
    "POST stack seller ore gear 2 1234",
    "BUY stack buyer 2",
], "Partial fills, exact sell-out, then a reused listing id.")

add("06_func_buy_multi", "functional", [
    "REGISTER anna A",
    "REGISTER bob B",
    "REGISTER cid C",
    "POST lot anna ember scroll 5 999",
    "BUY lot bob 2",
    "BUY lot cid 2",
    "BUY lot anna 1",
    "BUY lot bob 1",
    "FILTER scroll 1000",
], "Two buyers share one listing while the seller attempts a self trade.")

add("07_func_remove_owner", "functional", [
    "REGISTER owner O",
    "REGISTER thief T",
    "POST keep owner relic gear 2 777",
    "REMOVE keep thief",
    "REMOVE keep owner",
    "REMOVE keep owner",
    "FILTER gear 1000",
], "Ownership guard, successful withdrawal and a repeat removal.")

add("08_func_filter_sort", "functional", [
    "REGISTER zed Z",
    "REGISTER amy A",
    "REGISTER bob B",
    "POST z1 zed sword gear 1 900",
    "POST a1 amy axe gear 2 900",
    "POST b1 bob bow gear 3 900",
    "POST p1 zed elixir potion 4 400",
    "POST p2 amy herb potion 5 400",
    "RATE zed 3",
    "RATE amy 5",
    "RATE bob 4",
    "FILTER gear 900",
    "FILTER potion 400 1",
    "FILTER * 1000 3",
], "Price ties broken by rating then listing id, plus wildcard limits.")

add("09_func_rate_rollup", "functional", [
    "REGISTER rita R",
    "REGISTER sam S",
    "RATE rita 4",
    "RATE rita 5",
    "RATE rita 3",
    "RATE sam 5",
    "RATE sam 5",
    "RATE sam 0",
    "RATE rita 1",
    "RATE sam 6",
], "Basis-point means, floor rounding and invalid score rejection.")

add("10_func_rollback_chain", "functional", [
    "REGISTER a Alpha",
    "REGISTER b Beta",
    "POST l1 a ore gear 5 200",
    "BUY l1 b 2",
    "RATE a 4",
    "ROLLBACK 2",
    "BUY l1 b 2",
    "RATE a 5",
    "FILTER gear 500",
    "ROLLBACK 3",
    "REGISTER a Again",
    "FILTER * 100",
], "Two-step rollback replay, full unwind and post-unwind re-registration.")

add("11_func_wildcard_limit", "functional", [
    "REGISTER w W",
    "POST g1 w one gear 1 100",
    "POST g2 w two gear 1 200",
    "POST g3 w three gear 1 300",
    "POST p1 w four potion 1 150",
    "POST p2 w five potion 1 250",
    "FILTER * 100000000 2",
    "FILTER gear 200",
    "FILTER * 0",
    "FILTER gear 300 50",
], "Wildcard matching, inclusive ceilings and limit clamping.")

add("12_func_fee_rounding", "functional", [
    "REGISTER merchant M",
    "REGISTER client C",
    "POST f1 merchant penny gear 1 1",
    "POST f2 merchant cheap gear 1 399",
    "POST f3 merchant fair gear 1 400",
    "POST f4 merchant bulk gear 3 12345",
    "POST f5 merchant odd gear 1 9999",
    "BUY f1 client 1",
    "BUY f2 client 1",
    "BUY f3 client 1",
    "BUY f4 client 3",
    "BUY f5 client 1",
], "Fee floor behaviour at 0, 399, 400, 12345 and 9999 cents.")

add("13_edge_empty", "boundary", ["", "   ", "\t", ""],
    "Whitespace-only input reaches EOF without output.")

add("14_edge_thresholds", "boundary", [
    "REGISTER m M",
    "REGISTER n N",
    "POST qmax m cap gear 1000 1",
    "POST qbig m cap gear 1001 1",
    "POST pmax m cap gear 1 100000000",
    "POST pbig m cap gear 1 100000001",
    "POST pzero m cap gear 1 0",
    "BUY qmax n 1000",
    "BUY pmax n 1",
    "BUY qmax n 1",
] + ["POST b%d m item%d gear 1 %d" % (i, i, 100 + i) for i in range(50)] + [
    "FILTER gear 100 1",
    "FILTER gear 100 50",
    "FILTER gear 100 51",
    "FILTER gear 149",
    "FILTER gear 148",
    "RATE m 1",
    "RATE m 5",
], "Exact quantity, price, funds, inclusive range and limit boundaries.")

add("15_edge_zero_neg_extremes", "boundary", [
    "REGISTER a A",
    "REGISTER b B",
    "POST z a item gear 0 10",
    "POST z a item gear -1 10",
    "POST z a item gear 5 0",
    "POST z a item gear 5 -5",
    "POST z a item gear 999999999999 10",
    "POST z a item gear 5 999999999999",
    "BUY z b 0",
    "BUY z b -2",
    "FILTER gear -1",
    "FILTER gear 100 0",
    "ROLLBACK 0",
    "ROLLBACK -1",
    "ROLLBACK 999999999999",
    "RATE a 0",
    "RATE a 6",
    "RATE a 007",
    "POST lead a item gear 007 0010",
], "Zero, negative, oversized and zero-padded numeric literals.")

add("16_edge_single_and_ties", "boundary", [
    "REGISTER a A",
    "REGISTER b B",
    "REGISTER c C",
    "POST z9 a sword gear 1 500",
    "POST a1 b axe gear 1 500",
    "RATE a 5",
    "RATE b 3",
    "FILTER gear 500",
    "POST t2 c bow gear 1 700",
    "POST t1 a bow gear 1 700",
    "RATE c 4",
    "RATE a 4",
    "FILTER * 700",
    "FILTER potion 1000",
], "Single-character ids, rating ties and listing-id tie-breaks.")

add("17_cf_early_exits", "control_flow", [
    "REGISTER a A",
    "REGISTER b B",
    "POST l a ore gear 2 100",
    "BUY l b 1",
    "QuIt ignore trailing tokens",
    "REGISTER ghost G",
    "FILTER * 100",
], "Mixed-case QUIT stops the loop before trailing commands run.")

add("18_cf_loop_continue_break", "control_flow", [
    "",
    "register a A",
    "Register b B",
    "   ",
    "POST l a ore gear 2 100",
    "FILTER gear",
    "FILTER * 100",
    "BUY l b 1",
    "BUY l a 1",
    "FILTER gear 100",
    "",
    "RATE a 5",
    "rollback 1",
    "FILTER gear 100",
    "EXIT",
    "BUY l b 1",
], "Blank-line continues, mixed-case verbs and an EXIT break.")

add("19_err_syntax_args", "error_handling", [
    "REGISTER",
    "REGISTER only",
    "REGISTER a b c",
    "POST l1",
    "POST l1 a item cat 2",
    "POST l1 a item cat 2 100 extra",
    "BUY l1",
    "BUY l1 a",
    "REMOVE l1",
    "FILTER",
    "FILTER gear",
    "FILTER gear 100 2 extra",
    "RATE a",
    "ROLLBACK",
    "ROLLBACK 1 2",
    "FROBNICATE a b",
    "filter gear 100",
], "Every verb rejects wrong arity while the loop keeps running.")

add("20_err_domain_recovery", "error_handling", [
    "REGISTER ok_1 K",
    "REGISTER ok_1 K2",
    "REGISTER bad/id X",
    "REGISTER toolongidentifier123 X",
    "POST l1 missing sword gear 1 100",
    "POST l1 ok_1 sword gear 1 100",
    "POST l1 ok_1 sword gear 1 100",
    "BUY l1 ok_1 1",
    "BUY absent ok_1 1",
    "BUY l1 stranger 1",
    "BUY l1 ok_1 5",
    "RATE stranger 5",
    "REMOVE l1 stranger",
    "ROLLBACK 1",
    "FILTER gear 100",
    "REGISTER late L",
    "BUY l1 late 1",
    "FILTER gear 100",
], "Domain failures followed by valid recovery operations.")

stress_lines = []
for i in range(18):
    stress_lines.append("REGISTER P%02d tag%d" % (i, i))
sellers = {}
for i in range(160):
    lid = "L%04d" % i
    seller = "P%02d" % RNG.randrange(18)
    sellers[lid] = seller
    stress_lines.append("POST %s %s item%03d %s %d %d" % (
        lid, seller, i, RNG.choice(CATS), RNG.randint(1, 25), RNG.randint(100, 5000)))
next_lid = 160
for _ in range(420):
    roll = RNG.randrange(100)
    if roll < 38:
        stress_lines.append("BUY L%04d P%02d %d" % (
            RNG.randrange(next_lid), RNG.randrange(18), RNG.randint(1, 4)))
    elif roll < 54:
        stress_lines.append("RATE P%02d %d" % (RNG.randrange(18), RNG.randint(1, 5)))
    elif roll < 70:
        stress_lines.append("FILTER %s %d %d" % (
            RNG.choice(CATS + ["*"]), RNG.randint(0, 8000), RNG.randint(1, 10)))
    elif roll < 80:
        lid = "L%04d" % RNG.randrange(next_lid)
        stress_lines.append("REMOVE %s %s" % (lid, sellers[lid]))
    elif roll < 90:
        stress_lines.append("ROLLBACK %d" % RNG.randint(1, 4))
    else:
        lid = "L%04d" % next_lid
        seller = "P%02d" % RNG.randrange(18)
        sellers[lid] = seller
        stress_lines.append("POST %s %s item%03d %s %d %d" % (
            lid, seller, next_lid, RNG.choice(CATS), RNG.randint(1, 25), RNG.randint(100, 5000)))
        next_lid += 1
add("21_stress_scale", "stress", stress_lines,
    "598 deterministic commands across the whole board.")

churn = []
for i in range(6):
    churn.append("REGISTER C%d T%d" % (i, i))
known = {}
for i in range(12):
    lid = "X%02d" % i
    seller = "C%d" % (i % 6)
    known[lid] = seller
    churn.append("POST %s %s good%d %s 4 %d" % (
        lid, seller, i, CATS[i % len(CATS)], 300 + i * 40))
for cycle in range(150):
    phase = cycle % 7
    if phase == 0:
        lid = "X%02d" % (cycle % 12)
        seller = "C%d" % ((cycle + 2) % 6)
        known[lid] = seller
        churn.append("POST %s %s wave%d gear 2 %d" % (lid, seller, cycle, 200 + cycle))
    elif phase == 1:
        churn.append("BUY X%02d C%d %d" % (RNG.randrange(12), RNG.randrange(6), RNG.randint(1, 3)))
    elif phase == 2:
        churn.append("RATE C%d %d" % (RNG.randrange(6), RNG.randint(1, 5)))
    elif phase == 3:
        lid = "X%02d" % RNG.randrange(12)
        churn.append("REMOVE %s %s" % (lid, known[lid]))
    elif phase == 4:
        churn.append("ROLLBACK %d" % RNG.randint(1, 3))
    elif phase == 5:
        churn.append("FILTER * %d %d" % (RNG.randint(100, 900), RNG.randint(1, 6)))
    else:
        churn.append("BUY X%02d C%d 1" % (cycle % 12, (cycle + 1) % 6))
        churn.append("FILTER gear %d" % (300 + cycle))
add("22_stress_adversarial_churn", "stress", churn,
    "Interleaved create/update/remove/rollback/query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p161_inventory_trading_board",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="ascii") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASES))
