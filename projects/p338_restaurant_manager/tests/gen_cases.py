"""Deterministic generator for restaurant-manager semantic cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p338_restaurant_manager"
RNG = random.Random(2026)
CASE_META = []
NAMES = ["Pasta", "Rice", "Soup", "Taco", "Curry", "Salad", "Stew", "Cake", "Bread", "Sushi"]


def add_case(cid, tag, description, lines, timeout=2000):
    with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASE_META.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": description,
        }
    )


def build_stress(churn):
    lines = ["INIT 900000 600"]
    cash = 900000
    stock = 600
    dishes = {}
    staff = {}
    for _ in range(600):
        roll = RNG.random()
        if churn:
            roll = (roll + 0.35) % 1.0
        if roll < 0.20:
            qty = RNG.randint(1, 60)
            lines.append("BUY %d" % qty)
            cash -= qty * 180
            stock += qty
        elif roll < 0.34:
            name = RNG.choice(NAMES)
            price = RNG.randint(200, 3000)
            units = RNG.randint(1, 4)
            prep = RNG.randint(10, 120)
            lines.append("DISH %s %d %d %d" % (name, price, units, prep))
            dishes[name] = (price, units, prep)
        elif roll < 0.42:
            sid = RNG.randint(1, 6)
            skill = RNG.randint(0, 100)
            wage = RNG.randint(0, 3000)
            lines.append("STAFF %d %d %d" % (sid, skill, wage))
            staff[sid] = (skill, wage)
        elif roll < 0.70:
            capacity = 500 + 10 * sum(skill for skill, wage in staff.values())
            if dishes and stock > 20:
                name = RNG.choice(list(dishes))
                price, units, prep = dishes[name]
                plates = RNG.randint(1, 6)
                if units * plates <= stock and prep * plates <= capacity:
                    lines.append("SERVE %s %d" % (name, plates))
                    stock -= units * plates
                    cash += price * plates
                    if RNG.random() < 0.04:
                        lines.append("SERVE Ghost 2")
                    continue
            lines.append("BUY 30")
            cash -= 5400
            stock += 30
        elif roll < 0.82:
            wages = sum(wage for skill, wage in staff.values())
            if wages <= cash:
                lines.append("STEP")
                cash -= wages
                stock -= stock // 10
            else:
                lines.append("STATS")
        elif roll < 0.90:
            lines.append("UNDO")
        elif roll < 0.95:
            if dishes and RNG.random() < 0.5:
                name = RNG.choice(list(dishes))
                lines.append("DROP " + name)
                del dishes[name]
            else:
                lines.append("RANK 4")
        else:
            lines.append("STATS")
        if RNG.random() < 0.04:
            lines.append("DISH Bad Name 1 1")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


add_case(
    "01_smoke_basic",
    "smoke",
    "Initialize, add one dish and staff, serve and inspect stats",
    [
        "INIT 300000 120",
        "DISH Ramen 1500 3 90",
        "STAFF 1 50 2000",
        "SERVE Ramen 2",
        "STEP",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "02_smoke_workflow",
    "smoke",
    "Full purchase-menu-staff-serve-step-rank workflow",
    [
        "INIT 250000 200",
        "BUY 50",
        "DISH Rice 800 2 60",
        "DISH Curry 1200 3 100",
        "STAFF 2 60 4000",
        "STAFF 5 30 1500",
        "SERVE Rice 4",
        "SERVE Curry 3",
        "STEP",
        "RANK 5",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "03_func_menu_crud",
    "functional",
    "Create, update, serve and drop menu dishes",
    [
        "INIT 400000 300",
        "DISH Pasta 1200 2 100",
        "DISH Soup 700 1 50",
        "DISH Pasta 1400 3 120",
        "SERVE Pasta 2",
        "DROP Soup",
        "RANK 5",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "04_func_staff_capacity",
    "functional",
    "Retraining staff raises prep capacity and unlocks a serve",
    [
        "INIT 400000 200",
        "DISH Stew 900 2 600",
        "STAFF 1 50 1000",
        "SERVE Stew 2",
        "STAFF 2 60 2500",
        "SERVE Stew 2",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "05_func_step_spoilage",
    "functional",
    "Tick closure pays wages and applies 10 percent spoilage",
    [
        "INIT 100000 100",
        "BUY 50",
        "DISH Bread 300 1 20",
        "SERVE Bread 10",
        "STEP",
        "STATS",
        "STEP",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "06_func_undo_chain",
    "functional",
    "Chained undo walks state back and then reports exhaustion",
    [
        "INIT 200000 100",
        "DISH Alpha 1000 1 50",
        "STAFF 1 20 1000",
        "SERVE Alpha 5",
        "STEP",
        "STATS",
        "UNDO 2",
        "STATS",
        "UNDO 3",
        "UNDO 1",
        "UNDO",
        "UNDO 70",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "07_func_rank_ties",
    "functional",
    "Ranking sorts by net profit then name for exact ties",
    [
        "INIT 300000 300",
        "DISH Alpha 1000 2 50",
        "DISH Beta 1000 2 50",
        "DISH Gamma 2000 2 50",
        "DISH Delta 500 1 30",
        "STAFF 1 70 1000",
        "SERVE Alpha 1",
        "SERVE Beta 1",
        "SERVE Gamma 1",
        "SERVE Delta 2",
        "RANK 4",
        "RANK 2",
        "QUIT",
    ],
)
add_case(
    "08_func_stats_median",
    "functional",
    "Integer mean and median over an odd price list",
    [
        "INIT 500000 400",
        "DISH A 1001 1 40",
        "DISH B 2003 2 80",
        "DISH C 3003 3 120",
        "STAFF 9 100 5000",
        "SERVE A 3",
        "SERVE B 2",
        "SERVE C 1",
        "STEP",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "09_func_cross_state",
    "functional",
    "Undo a drop and a step, then keep serving from restored stock",
    [
        "INIT 150000 80",
        "BUY 20",
        "DISH Toast 400 1 30",
        "DISH Jam 900 1 45",
        "STAFF 4 20 800",
        "SERVE Toast 5",
        "DROP Jam",
        "STEP",
        "RANK 3",
        "UNDO",
        "STATS",
        "SERVE Toast 3",
        "RANK 3",
        "QUIT",
    ],
)
add_case(
    "10_func_capacity_limit",
    "functional",
    "Capacity rejection followed by hiring enough skill",
    [
        "INIT 600000 500",
        "DISH Roast 5000 4 600",
        "STAFF 1 100 0",
        "STAFF 2 100 0",
        "SERVE Roast 5",
        "STAFF 3 100 100",
        "SERVE Roast 5",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "11_edge_empty",
    "boundary",
    "Whitespace-only stdin produces no output",
    ["", "   ", "\t", ""],
)
add_case(
    "12_edge_thresholds",
    "boundary",
    "Exact inclusive boundaries for price, units, prep, plates, skill, wage",
    [
        "INIT 1000000 1000000",
        "DISH MinPrice 1 1 1",
        "DISH MaxPrice 100000 1 600",
        "DISH OverPrice 100001 1 1",
        "DISH OverUnits 500 101 1",
        "DISH OverPrep 500 1 601",
        "STAFF 1 100 100000",
        "STAFF 2 101 0",
        "STAFF 3 0 100001",
        "SERVE MaxPrice 1",
        "SERVE MaxPrice 50",
        "SERVE MaxPrice 51",
        "SERVE MinPrice 0",
        "RANK 64",
        "RANK 0",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero, negative and explicit-plus integers at domain edges",
    [
        "INIT 0 0",
        "STATS",
        "BUY 1",
        "DISH Zero 0 0 0",
        "DISH Neg -5 -2 -3",
        "SERVE Zero 1",
        "SERVE Ghost -1",
        "INIT -0 +0",
        "BUY -0",
        "DISH Plus +1000 +1 +10",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "14_edge_single_and_ties",
    "boundary",
    "Single dish, rank limit beyond entries, repeated identical prices",
    [
        "INIT 90000 10",
        "DISH Solo 250 2 25",
        "DISH Twin 250 2 25",
        "STAFF 1 1 50",
        "SERVE Solo 3",
        "SERVE Twin 1",
        "RANK 10",
        "RANK 1",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "15_cf_early_exits",
    "control_flow",
    "Pre-init guards, unknown commands, arity guards, QUIT short circuit",
    [
        "DISH Ghost 100 1 1",
        "STATS",
        "INIT 100000 50",
        "BOGUS 1 2",
        "DISH 100 1",
        "DISH Ok 500 1 10 extra",
        "SERVE",
        "SERVE Ok 1 2",
        "STATS",
        "QUIT",
        "DISH AfterQuit 1 1 1",
    ],
)
add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Error continues, repeated ticks, undo then tick again",
    [
        "INIT 120000 60",
        "DISH Noodle 600 2 30",
        "STAFF 1 10 100",
        "SERVE Noodle 2",
        "SERVE Noodle 0",
        "SERVE Noodle 100",
        "BUY 40",
        "SERVE Noodle 10",
        "STEP",
        "STEP",
        "STEP",
        "UNDO",
        "STEP",
        "RANK 3",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "17_err_syntax_args",
    "error_handling",
    "Bad arity, bad names and bad numbers followed by recovery",
    [
        "INIT 100000 50",
        "INIT 100000",
        "INIT abc 50",
        "DISH 9Bad 100 1 1",
        "DISH Bad-Name 100 1 1",
        "DISH TooLongNameHere 100 1 1",
        "STAFF 1 50",
        "STAFF x 50 100",
        "SERVE NoDish 1",
        "BUY 0",
        "BUY 1001",
        "RANK",
        "RANK x",
        "DROP",
        "STATS extra",
        "INIT 100000 50",
        "DISH Fine 700 1 10",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "18_err_domain_recovery",
    "error_handling",
    "Stock, price and wage domain errors then corrective commands",
    [
        "INIT 100000 2",
        "DISH Valid 1000 1 10",
        "SERVE Valid 3",
        "BUY 10",
        "SERVE Valid 3",
        "STEP",
        "DISH Huge 1000000 1 1",
        "STAFF 1 100 500000",
        "STAFF 1 50 1000",
        "STEP",
        "UNDO",
        "STATS",
        "QUIT",
    ],
)
add_case(
    "19_stress_scale",
    "stress",
    "620 deterministic mixed commands at scale",
    build_stress(False),
    timeout=4000,
)
add_case(
    "20_stress_adversarial_churn",
    "stress",
    "600 churn-heavy interleaved add/update/drop/serve/undo commands",
    build_stress(True),
    timeout=4000,
)


def max_dish_case():
    lines = ["INIT 900000 5000", "STAFF 1 100 0"]
    for i in range(65):
        name = chr(65 + i // 26) + chr(65 + i % 26)
        lines.append("DISH %s %d 1 10" % (name, 100 + i))
    lines.extend(["RANK 3", "STATS", "QUIT"])
    return lines


add_case(
    "21_func_menu_limit",
    "functional",
    "Menu cap at 64 dishes rejects the 65th, ranking still works",
    max_dish_case(),
)
add_case(
    "22_edge_large_numbers",
    "boundary",
    "Large cash, stock, price and revenue remain exact integers",
    [
        "INIT 1000000000 1000000",
        "BUY 1000",
        "DISH Luxury 100000 100 1",
        "STAFF 1 100 100000",
        "SERVE Luxury 50",
        "STEP",
        "STATS",
        "RANK 1",
        "QUIT",
    ],
)

with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(
        {
            "schema_version": "2.0",
            "task_id": TASK_ID,
            "default_timeout_ms": 2000,
            "float_tol": None,
            "cases": CASE_META,
        },
        handle,
        indent=2,
    )
    handle.write("\n")
print("generated %d cases" % len(CASE_META))
