#!/usr/bin/env python3
"""Generate 20 deterministic semantic-preservation cases for the retail engine."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TASK_ID = "p069_retail_simulator"
CASES = []


def add_case(case_id, tag, description, text):
    if not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def join_lines(lines):
    return "\n".join(lines) + "\n"


def build_scale_case():
    rng = random.Random(2026)
    lines = ["INIT 1000000000 50 1000"]
    ids = []
    for i in range(25):
        pid = "p{0:02d}".format(i)
        category = "c" + str(i % 4)
        cost = rng.randint(20, 900)
        price = cost + rng.randint(30, 700)
        stock = rng.randint(20, 250)
        lines.append("ADD {0} N{1} {2} {3} {4} {5}".format(
            pid, i, category, cost, price, stock))
        ids.append(pid)
    next_id = 25
    actions = ["update", "advance", "top", "filter", "find", "stats", "undo"]
    while len(lines) < 700:
        action = rng.choice(actions)
        if action == "update":
            pid = rng.choice(ids)
            price = rng.randint(30, 1600)
            stock = rng.randint(0, 300)
            promo = rng.randint(0, 4000)
            lines.append("UPDATE {0} {1} {2} {3}".format(pid, price, stock, promo))
        elif action == "advance":
            lines.append("ADVANCE " + str(rng.randint(1, 4)))
        elif action == "top":
            category = "*" if rng.randint(0, 2) == 0 else "c" + str(rng.randint(0, 3))
            lines.append("QUERY TOP {0} {1}".format(rng.randint(1, 10), category))
        elif action == "filter":
            category = "*" if rng.randint(0, 1) == 0 else "c" + str(rng.randint(0, 3))
            lines.append("QUERY FILTER {0} {1}".format(
                category, rng.choice([-1, 100, 500, 900, 1600])))
        elif action == "find":
            term = rng.choice(["N1", "N2", "p0", "p1", "N9"])
            lines.append("QUERY FIND " + term)
        elif action == "stats":
            lines.append("QUERY STATS")
        else:
            lines.append("UNDO " + str(rng.randint(1, 3)))
        if action == "update" and len(ids) < 48 and rng.randint(0, 5) == 0:
            pid = "q{0:02d}".format(next_id)
            next_id += 1
            cost = rng.randint(15, 700)
            price = cost + rng.randint(20, 500)
            stock = rng.randint(0, 180)
            lines.append("ADD {0} M{1} c{2} {3} {4} {5}".format(
                pid, next_id, next_id % 4, cost, price, stock))
            ids.append(pid)
    lines.append("QUIT")
    return join_lines(lines)


def build_churn_case():
    rng = random.Random(2026)
    lines = ["INIT 2000000 20 450"]
    ids = []
    for i in range(12):
        pid = "d{0:02d}".format(i)
        category = "x" + str(i % 3)
        cost = rng.randint(10, 300)
        price = cost + rng.randint(20, 250)
        lines.append("ADD {0} C{1} {2} {3} {4} 30".format(
            pid, i, category, cost, price))
        ids.append(pid)
    next_id = 12
    total = 0
    while total < 530:
        for step in range(6):
            action = step % 3
            if action == 0:
                pid = rng.choice(ids)
                lines.append("UPDATE {0} {1} {2} {3}".format(
                    pid, rng.randint(20, 600), rng.randint(0, 80),
                    rng.randint(0, 5000)))
            elif action == 1:
                lines.append("ADVANCE " + str(rng.randint(1, 3)))
            else:
                if len(ids) > 5 and rng.randint(0, 2) == 0:
                    lines.append("DELETE " + rng.choice(ids))
                else:
                    lines.append("QUERY TOP 3")
            total += 1
        undos = rng.randint(1, 2)
        lines.append("UNDO " + str(undos))
        total += 1
        if total % 7 == 0 and len(ids) < 19:
            pid = "e{0:02d}".format(next_id)
            next_id += 1
            lines.append("ADD {0} E{1} x{2} {3} {4} {5}".format(
                pid, next_id, next_id % 3, rng.randint(10, 200),
                rng.randint(250, 700), rng.randint(10, 50)))
            ids.append(pid)
            total += 1
        if total % 11 == 0:
            lines.append(rng.choice(["QUERY STATS", "QUERY FILTER x1 400"]))
            total += 1
    lines.append("QUIT")
    return join_lines(lines)


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    add_case("01_smoke_basic", "smoke", "Single product listing and aggregate output.",
             join_lines([
                 "INIT 500000 3 1000",
                 "ADD coffee Coffee cafe 150 350 30",
                 "QUERY ALL",
                 "QUERY STATS",
                 "QUIT",
             ]))
    add_case("02_smoke_workflow", "smoke", "Create, simulate, rank and rollback one tick.",
             join_lines([
                 "INIT 1000000 4 900",
                 "ADD tea Tea cafe 120 300 20",
                 "ADD mug Mug home 80 220 10",
                 "ADD bean Bean cafe 60 180 15",
                 "QUERY FILTER cafe -1",
                 "ADVANCE 3",
                 "QUERY TOP 2",
                 "UNDO 1",
                 "QUERY TOP 3",
                 "QUIT",
             ]))
    add_case("03_func_catalog_crud", "functional", "Add, update and delete product records.",
             join_lines([
                 "INIT 800000 3 0",
                 "ADD a Alpha misc 40 120 5",
                 "ADD b Beta misc 60 180 4",
                 "ADD c Gamma home 90 200 3",
                 "UPDATE b 160 8 250",
                 "DELETE c",
                 "QUERY ALL",
                 "UNDO 2",
                 "QUERY ALL",
                 "QUIT",
             ]))
    add_case("04_func_update_inventory", "functional", "Absolute stock updates buy increments only.",
             join_lines([
                 "INIT 5000 2 0",
                 "ADD box Box home 100 250 5",
                 "UPDATE box 240 10 0",
                 "UPDATE box 260 2 100",
                 "QUERY ALL",
                 "UPDATE box 0 2 0",
                 "UPDATE missing 1 1 0",
                 "QUERY ALL",
                 "QUIT",
             ]))
    add_case("05_func_advance_formula", "functional", "Advance formula, fees and cumulative totals.",
             join_lines([
                 "INIT 200000 3 700",
                 "ADD low Low food 20 80 40",
                 "ADD mid Mid food 70 170 30",
                 "ADD high High food 300 500 20",
                 "ADVANCE 5",
                 "QUERY ALL",
                 "QUERY STATS",
                 "ADVANCE 2",
                 "QUERY STATS",
                 "QUIT",
             ]))
    add_case("06_func_promotion_pricing", "functional", "Promotion rounding and demand changes.",
             join_lines([
                 "INIT 150000 3 0",
                 "ADD p1 Promo1 food 100 200 50",
                 "ADD p2 Promo2 food 100 200 50",
                 "ADD p3 Promo3 food 100 200 50",
                 "UPDATE p2 200 50 5000",
                 "UPDATE p3 200 50 9000",
                 "QUERY ALL",
                 "ADVANCE 2",
                 "QUERY TOP 3",
                 "QUERY STATS",
                 "QUIT",
             ]))
    add_case("07_func_query_filter_search", "functional", "Category, ceiling and substring predicates.",
             join_lines([
                 "INIT 400000 5 0",
                 "ADD red Red home 50 100 5",
                 "ADD blue Blue tech 80 200 5",
                 "ADD green Green home 100 300 5",
                 "QUERY FILTER home 250",
                 "QUERY FILTER * 150",
                 "QUERY FILTER tech -1",
                 "QUERY FIND e",
                 "QUERY FIND Red",
                 "QUERY FIND Missing",
                 "QUIT",
             ]))
    add_case("08_func_ranking_ties", "functional", "Profit, sold and id tie-breaking.",
             join_lines([
                 "INIT 500000 5 0",
                 "ADD b1 Beta home 100 300 5",
                 "ADD a1 Alpha home 100 300 5",
                 "ADD c1 Gamma tech 100 300 5",
                 "QUERY TOP 3",
                 "ADVANCE 1",
                 "QUERY TOP 3 home",
                 "QUERY TOP 1",
                 "QUERY TOP 9",
                 "QUIT",
             ]))
    add_case("09_func_undo_replay", "functional", "Multi-step undo replay of successful mutations.",
             join_lines([
                 "INIT 600000 4 300",
                 "ADD a Apple home 80 200 10",
                 "ADD b Berry food 40 120 20",
                 "UPDATE a 180 14 1000",
                 "DELETE b",
                 "ADVANCE 2",
                 "QUERY STATS",
                 "UNDO 5",
                 "QUERY ALL",
                 "UNDO 1",
                 "QUERY ALL",
                 "UNDO 1",
                 "QUERY ALL",
                 "QUIT",
             ]))
    add_case("10_func_cross_command_state", "functional", "State remains coherent across commands and undo.",
             join_lines([
                 "INIT 900000 5 500",
                 "ADD x Xray tech 120 300 12",
                 "ADD y Yankee home 70 190 18",
                 "ADVANCE 2",
                 "UPDATE x 280 7 2000",
                 "ADD z Zulu food 30 90 25",
                 "DELETE y",
                 "UNDO 2",
                 "QUERY FILTER * 300",
                 "QUERY TOP 2 tech",
                 "QUERY STATS",
                 "UNDO 1",
                 "QUERY STATS",
                 "QUIT",
             ]))
    add_case("11_edge_empty", "boundary", "Whitespace-only stdin yields no output.",
             "   \n\n\t\n")
    add_case("12_edge_thresholds", "boundary", "Exact numeric bounds and one-past failures.",
             join_lines([
                 "INIT 1000000000000 1 1000000000",
                 "ADD maxp MaxP cap 1000000000 1000000000 10000",
                 "UPDATE maxp 1000000000 10000 9000",
                 "ADVANCE 365",
                 "QUERY STATS",
                 "UPDATE maxp 1000000000 10001 9000",
                 "UPDATE maxp 1000000000 10000 9001",
                 "QUIT",
             ]))
    add_case("13_edge_zero_neg_extremes", "boundary", "Zero cash, free-fee limits and negative balances.",
             join_lines([
                 "INIT 0 2 1000000000",
                 "ADD z Zero home 1 2 0",
                 "ADVANCE 3",
                 "QUERY STATS",
                 "ADD q Q home 1 2 1",
                 "INIT -1 2 0",
                 "INIT 1 2 -3",
                 "ADD bad Bad home -1 2 0",
                 "QUERY ALL",
                 "QUIT",
             ]))
    add_case("14_edge_single_and_ties", "boundary", "Single-product median and repeated tie queries.",
             join_lines([
                 "INIT 1000 2 0",
                 "ADD only Only misc 1 100 3",
                 "ADVANCE 1",
                 "QUERY STATS",
                 "QUERY TOP 1",
                 "QUERY TOP 2",
                 "ADD twin Twin misc 1 100 0",
                 "QUERY TOP 2",
                 "QUERY STATS",
                 "QUIT",
             ]))
    add_case("15_cf_early_exits", "control_flow", "Guard clauses, invalid QUIT arity and recovery.",
             join_lines([
                 "ADD early Early misc 1 2 0",
                 "QUIT now",
                 "INIT 1000 2 0",
                 "ADD a A misc 1 2 0",
                 "QUERY TOP 0",
                 "QUERY TOP 1",
                 "QUIT",
             ]))
    add_case("16_cf_loop_continue_break", "control_flow", "Empty-stock continue and top-k early break.",
             join_lines([
                 "INIT 10000 4 0",
                 "ADD zero Zero misc 10 20 0",
                 "ADD live Live misc 10 20 8",
                 "ADD dead Dead misc 10 20 0",
                 "ADVANCE 4",
                 "QUERY TOP 20",
                 "QUERY FILTER none -1",
                 "QUERY FIND z",
                 "QUERY STATS",
                 "QUIT",
             ]))
    add_case("17_err_syntax_args", "error_handling", "Syntax, type and argument failures followed by recovery.",
             join_lines([
                 "INIT",
                 "INIT 1 2",
                 "INIT 1 0 0",
                 "INIT 1 2 0 extra",
                 "INIT 5000 3 0",
                 "ADD a",
                 "ADD a A misc x 2 0",
                 "ADD a A misc 1 2",
                 "ADD !bad Name misc 1 2 0",
                 "UPDATE nope 10 1 0",
                 "ADVANCE 0",
                 "UNDO 0",
                 "QUERY",
                 "QUERY TOP x",
                 "QUERY BAD",
                 "STATS",
                 "ADD good Good misc 40 100 5",
                 "QUERY ALL",
                 "QUIT",
             ]))
    add_case("18_err_domain_recovery", "error_handling", "Duplicates, capacity, funds and history errors recover.",
             join_lines([
                 "INIT 1000 3 0",
                 "ADD a A misc 100 200 5",
                 "ADD a Again misc 1 2 0",
                 "ADD b B misc 100 200 5",
                 "ADD c C misc 100 200 5",
                 "ADD d D misc 1 2 0",
                 "ADD poor Poor misc 1000 2000 5",
                 "DELETE missing",
                 "UNDO 1",
                 "UPDATE a 190 8 0",
                 "UNKNOWN",
                 "QUERY TOP 5",
                 "UNDO 3",
                 "QUERY ALL",
                 "QUIT",
             ]))
    add_case("19_stress_scale", "stress", "Seven hundred deterministic mixed operations.",
             build_scale_case())
    add_case("20_stress_adversarial_churn", "stress", "Interleaved churn with frequent rollback.",
             build_churn_case())

    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES), "cases")


if __name__ == "__main__":
    main()
