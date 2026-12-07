"""Deterministic case generator for CuisineConnect (seed 2026)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CASES = []


def add(cid, tag, desc, body):
    text = body.strip("\n") + "\n"
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": desc,
        "text": text,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
    })


add("01_smoke_basic", "smoke", "Register a restaurant, add dishes, order and schedule", """
RESTAURANT 1 TrattoriaAurora 4 15
DISH 10 1 Margherita 1100 12 VEG
DISH 11 1 Calzone 1450 18 NONE
ORDER 100 1 -1 DELIVERY 2 10:2 11:1
CUSTOM 100 EXTRA
SCHEDULE 100 45
MENU 1
ORDERS 1 ALL
RANK 1 2
STATS
QUIT
""")

add("02_smoke_workflow", "smoke", "Pickup order, customization and one-step rollback", """
RESTAURANT 2 CurryCorner 3 10
DISH 20 2 Thali 1600 20 VEG
DISH 21 2 Lassi 450 4 VEG
ORDER 200 2 120 PICKUP 2 20:1 21:2
CUSTOM 200 SPICY
ORDERS 2 SCHEDULED
UNDO
ORDERS 2 ALL
STATS 2
QUIT
""")

add("03_func_crud_menu", "functional", "Menu CRUD, duplicate rejection and unknown restaurant", """
RESTAURANT 1 NoodleLab 6 12
RESTAURANT 2 RamenYa 2 9
DISH 10 1 DanDan 1250 14 NONE
DISH 11 1 Wonton 900 9 VEG
DISH 12 1 Tofu 700 6 VEGAN
DISH 13 2 Tonkotsu 1700 22 NONE
DISH 14 2 Gyoza 800 11 HALAL
MENU 1
MENU 2
MENU 9
DISH 10 1 Clone 500 5 NONE
DISH 15 7 Orphan 500 5 NONE
ORDERS 1 ALL
QUIT
""")

add("04_func_customize_pricing", "functional", "Customization surcharges, fee math and subtotal clamp", """
RESTAURANT 1 SnackBar 5 8
DISH 10 1 Chips 30 3 NONE
DISH 11 1 Burger 990 16 NONE
DISH 12 1 Salad 400 5 GF
ORDER 100 1 -1 DELIVERY 1 10:1
CUSTOM 100 LESS
ORDERS 1 ALL
ORDER 101 1 -1 DELIVERY 2 11:2 12:1
CUSTOM 101 EXTRA
CUSTOM 101 SPICY
CUSTOM 101 NOSALT
ORDERS 1 ALL
RANK 1 3
STATS
QUIT
""")

add("05_func_schedule_capacity", "functional", "Slot capacity ceiling, cancellation and reschedule", """
RESTAURANT 1 PhoHouse 2 14
DISH 10 1 Pho 1200 18 NONE
DISH 11 1 Rolls 600 7 VEG
ORDER 100 1 -1 DELIVERY 1 10:1
ORDER 101 1 -1 DELIVERY 1 11:2
ORDER 102 1 -1 PICKUP 1 10:2
SCHEDULE 100 60
SCHEDULE 101 60
SCHEDULE 102 60
SCHEDULE 103 60
DEL 102
SCHEDULE 102 60
ORDERS 1 SCHEDULED
DEL 102
UNDO
UNDO
ORDERS 1 ALL
STATS 1
QUIT
""")

add("06_func_undo_chain", "functional", "Deep undo chain restores every intermediate state", """
RESTAURANT 1 BistroNord 4 10
DISH 10 1 Soup 500 6 VEG
ORDER 100 1 30 DELIVERY 1 10:2
CUSTOM 100 EXTRA
CUSTOM 100 SPICY
SCHEDULE 100 90
UNDO
ORDERS 1 ALL
UNDO
ORDERS 1 ALL
UNDO
ORDERS 1 ALL
UNDO
UNDO
MENU 1
UNDO
MENU 3
UNDO
UNDO
UNDO
QUIT
""")

add("07_func_orders_filters", "functional", "Status filters and slot-major listing order", """
RESTAURANT 1 Taqueria 8 11
DISH 10 1 Tacos 750 8 NONE
DISH 11 1 Nachos 650 6 VEG
ORDER 100 1 -1 DELIVERY 1 10:1
ORDER 101 1 105 DELIVERY 1 11:1
ORDER 102 1 30 PICKUP 1 10:3
ORDER 103 1 105 DELIVERY 1 10:1
CUSTOM 103 EXTRA
ORDERS 1 ALL
ORDERS 1 NEW
ORDERS 1 CUSTOMIZED
ORDERS 1 SCHEDULED
ORDERS 1 CANCELED
DEL 101
ORDERS 1 CANCELED
ORDERS 1 ALL
QUIT
""")

add("08_func_ranking_tiebreak", "functional", "Ranking ties broken by units then dish id", """
RESTAURANT 1 TieHouse 9 10
DISH 30 1 Alpha 500 5 NONE
DISH 20 1 Beta 1000 5 NONE
DISH 10 1 Gamma 500 5 NONE
DISH 40 1 Delta 250 5 NONE
ORDER 100 1 -1 PICKUP 2 30:1 20:1
ORDER 101 1 -1 PICKUP 1 10:2
ORDER 102 1 -1 PICKUP 2 20:1 30:1
ORDER 103 1 -1 PICKUP 1 40:2
RANK 1 4
RANK 1 1
RANK 1 9
RANK 4 2
QUIT
""")

add("09_func_stats_aggregate", "functional", "Mean, even median and peak slot aggregation", """
RESTAURANT 1 PlateClub 5 10
DISH 10 1 Pasta 400 7 VEG
DISH 11 1 Steak 2500 20 NONE
ORDER 100 1 30 DELIVERY 1 10:1
ORDER 101 1 30 PICKUP 1 10:3
ORDER 102 1 30 DELIVERY 1 11:1
ORDER 103 1 45 DELIVERY 1 10:2
ORDER 104 1 60 DELIVERY 1 11:1
STATS
STATS 1
DEL 104
STATS
UNDO
STATS
QUIT
""")

add("10_func_multi_restaurant", "functional", "Two restaurants stay isolated across every query", """
RESTAURANT 1 KebabKing 3 12
RESTAURANT 2 SushiZen 2 25
DISH 10 1 Adana 1300 15 HALAL
DISH 11 2 Nigiri 900 6 NONE
DISH 12 2 Miso 300 4 VEGAN
ORDER 100 1 15 DELIVERY 1 10:2
ORDER 101 2 15 PICKUP 2 11:2 12:1
CUSTOM 100 EXTRA
CUSTOM 101 LESS
RANK 1 5
RANK 2 5
STATS 1
STATS 2
STATS
MENU 1
MENU 2
DEL 100
STATS 1
ORDERS 1 CANCELED
QUIT
""")

add("11_edge_empty", "boundary", "Empty and whitespace-only stdin produces no output", """

   
\t
""")

add("12_edge_thresholds", "boundary", "Inclusive bounds for ids, prices, capacity and slot grid", """
RESTAURANT 9999 Zed 200 600
DISH 99999 9999 Top 100000 240 GF
ORDER 999999 9999 1425 PICKUP 1 99999:50
STATS 9999
RESTAURANT 10000 Over 1 1
RESTAURANT 1 Zero 201 601
DISH 1 1 Cheap 1 1 NONE
DISH 2 1 Rich 100001 241 NONE
ORDER 1 1 1440 PICKUP 1 1:1
ORDER 2 1 7 PICKUP 1 1:1
ORDER 3 1 1425 PICKUP 1 1:1
ORDERS 9999 ALL
QUIT
""")

add("13_edge_zero_neg_extremes", "boundary", "Unscheduled -1, negative spam and clamped subtotal", """
RESTAURANT -1 Bad 5 5
RESTAURANT 1 Penny 1 0
DISH 10 1 Crumb 1 1 NONE
ORDER 100 1 -1 DELIVERY 1 10:5
CUSTOM 100 LESS
ORDERS 1 ALL
RANK 1 2
ORDER 101 1 -2 DELIVERY 1 10:1
ORDER 102 1 0 DELIVERY 1 10:50
ORDERS 1 SCHEDULED
STATS
UNDO
UNDO
ORDERS 1 ALL
QUIT
""")

add("14_edge_single_and_ties", "boundary", "Single entity, tied peak slots and tied revenue", """
RESTAURANT 1 Solo 4 5
DISH 10 1 Only 100 5 NONE
DISH 11 1 Pair 100 5 NONE
ORDER 100 1 15 PICKUP 1 10:1
ORDER 101 1 30 PICKUP 1 11:1
ORDER 102 1 30 PICKUP 1 10:1
STATS
RANK 1 5
ORDERS 1 ALL
UNDO
STATS
QUIT
""")

add("15_cf_early_exits", "control_flow", "Guard clauses, unknown verbs and trailing QUIT junk", """
RESTAURANT 1 EarlyExit 3 10
DISH 10 1 Toast 300 4 VEG
ORDER 100 1 15 DELIVERY 1 10:1
CUSTOM 100
SCHEDULE 100
DEL
MENU
RANK 1
STATS 1 2
FOO 1 2 3
ORDERS 1 MAYBE
CUSTOM 100
ORDERS 1 ALL
QUIT ignored trailing tokens
RESTAURANT 2 Never 1 1
""")

add("16_cf_loop_continue_break", "control_flow", "Dense slot loops, canceled rows skipped and dup customs", """
RESTAURANT 1 LoopDiner 4 10
DISH 10 1 Bowl 200 3 NONE
DISH 11 1 Cup 150 2 VEG
ORDER 100 1 15 DELIVERY 1 10:1
ORDER 101 1 15 DELIVERY 1 10:2
ORDER 102 1 15 PICKUP 1 11:1
ORDER 103 1 15 PICKUP 1 11:2
ORDER 104 1 15 DELIVERY 1 10:1
CUSTOM 104 EXTRA
CUSTOM 104 EXTRA
CUSTOM 104 LESS
DEL 101
STATS
RANK 1 2
ORDERS 1 SCHEDULED
ORDERS 1 CANCELED
UNDO
UNDO
UNDO
UNDO
MENU 1
QUIT
""")

add("17_err_syntax_args", "error_handling", "Malformed tokens, arity and enum violations", """
RESTAURANT abc Name 3 3
RESTAURANT 1 Name x 3
RESTAURANT 1 Name 3
DISH 10 1 Name 100 5 BADDIET
DISH 10 1 Name 1O0 5 NONE
DISH 10 1 Name 100 5
ORDER 100 1 15 DELIVERY 2 10:1
ORDER 100 1 15 DELIVERY 0
ORDER 100 1 15 FLY 1 10:1
ORDER 100 1 15 DELIVERY 1 10:1:2
ORDER 100 1 15 DELIVERY 1 10:x
CUSTOM 100 BADCODE
SCHEDULE 100 15x
RANK 1 zero
STATS a b c
!
RESTAURANT 2 Fine 2 2
DISH 10 2 Fine 100 5 NONE
ORDERS 2 ALL
QUIT
""")

add("18_err_domain_recovery", "error_handling", "Out-of-range values and unknown ids followed by recovery", """
RESTAURANT 1 Domain 2 10
DISH 10 1 One 100 5 NONE
DISH 11 1 Two 200 5 NONE
DISH 12 5 Foreign 200 5 NONE
DISH 10 1 Dup 100 5 NONE
ORDER 100 1 15 DELIVERY 1 10:1
ORDER 101 1 15 DELIVERY 1 10:1
ORDER 102 1 15 DELIVERY 1 10:1
ORDER 100 1 15 DELIVERY 1 10:1
ORDER 103 1 15 DELIVERY 1 77:1
CUSTOM 999 EXTRA
CUSTOM 100 EXTRA
CUSTOM 100 EXTRA
CUSTOM 100 LESS
CUSTOM 100 SPICY
CUSTOM 100 NOSALT
SCHEDULE 999 30
SCHEDULE 100 31
DEL 999
DEL 100
DEL 100
UNDO
UNDO
UNDO
ORDERS 1 ALL
MENU 1
STATS 1
QUIT
""")

STRESS_COMMANDS = []


def build_scale():
    rnd = random.Random(2026)
    lines = []
    slots = [0, 15, 30, 45, 60, 75, 90, 105, 120, 135]
    for r in range(1, 5):
        lines.append("RESTAURANT %d House%d %d %d" % (r, r, 6 + r, 5 + r))
    for r in range(1, 5):
        for d in range(1, 9):
            did = r * 100 + d
            lines.append("DISH %d %d Item%d %d %d %s" % (
                did, r, did, 300 + rnd.randrange(0, 40) * 50,
                4 + rnd.randrange(0, 20),
                ["VEG", "VEGAN", "GF", "HALAL", "NONE"][d % 5]))
    customs = ["EXTRA", "LESS", "SPICY", "NOSALT"]
    for i in range(1, 301):
        oid = 1000 + i
        rid = 1 + (i % 4)
        mode = "DELIVERY" if i % 3 else "PICKUP"
        slot = slots[i % 10]
        first = rid * 100 + 1 + (i % 8)
        second = rid * 100 + 1 + ((i + 3) % 8)
        qty = 1 + (i % 4)
        if first == second:
            lines.append("ORDER %d %d %d %s 1 %d:%d" % (oid, rid, slot, mode, first, qty))
        else:
            lines.append("ORDER %d %d %d %s 2 %d:%d %d:1" % (
                oid, rid, slot, mode, first, qty, second))
        if i % 5 == 0:
            code = customs[i % 4]
            lines.append("CUSTOM %d %s" % (oid, code))
            if i % 7 == 0:
                lines.append("CUSTOM %d %s" % (oid, customs[(i + 1) % 4]))
        if i % 11 == 0:
            lines.append("SCHEDULE %d %d" % (oid, slots[(i + 4) % 10]))
        if i % 13 == 0:
            lines.append("DEL %d" % (oid - 2))
        if i % 17 == 0:
            lines.append("UNDO")
        if i % 25 == 0:
            lines.append("MENU %d" % rid)
            lines.append("ORDERS %d SCHEDULED" % rid)
        if i % 50 == 0:
            lines.append("RANK %d 3" % rid)
            lines.append("STATS %d" % rid)
    lines.append("STATS")
    lines.append("ORDERS 1 ALL")
    lines.append("RANK 2 5")
    lines.append("QUIT")
    STRESS_COMMANDS.append("\n".join(lines))


def build_churn():
    rnd = random.Random(2026)
    lines = []
    for r in range(1, 4):
        lines.append("RESTAURANT %d Churn%d %d %d" % (r, r, 8, 6 + r))
    for r in range(1, 4):
        for d in range(1, 7):
            lines.append("DISH %d %d Dish%d %d %d NONE" % (r * 100 + d, r, d, 200 + d * 70, 4 + d))
    next_oid = 500
    codes = ["EXTRA", "LESS", "SPICY", "NOSALT"]
    oids = []
    for step in range(1, 561):
        pick = rnd.randrange(0, 100)
        if pick < 26 or len(oids) < 4:
            rid = 1 + rnd.randrange(0, 3)
            d1 = rid * 100 + 1 + rnd.randrange(0, 6)
            slot = -1 if step % 4 == 0 else 15 * rnd.randrange(0, 12)
            mode = "DELIVERY" if step % 2 else "PICKUP"
            lines.append("ORDER %d %d %d %s 1 %d:%d" % (
                next_oid, rid, slot, mode, d1, 1 + rnd.randrange(0, 3)))
            oids.append(next_oid)
            next_oid += 1
        elif pick < 45:
            oid = oids[rnd.randrange(0, len(oids))]
            lines.append("CUSTOM %d %s" % (oid, codes[rnd.randrange(0, 4)]))
        elif pick < 60:
            oid = oids[rnd.randrange(0, len(oids))]
            lines.append("SCHEDULE %d %d" % (oid, 15 * rnd.randrange(0, 12)))
        elif pick < 70:
            oid = oids[rnd.randrange(0, len(oids))]
            lines.append("DEL %d" % oid)
        elif pick < 80:
            lines.append("UNDO")
        elif pick < 88:
            lines.append("ORDERS %d %s" % (1 + rnd.randrange(0, 3),
                                           ["ALL", "NEW", "SCHEDULED", "CANCELED"][rnd.randrange(0, 4)]))
        elif pick < 94:
            lines.append("RANK %d %d" % (1 + rnd.randrange(0, 3), 1 + rnd.randrange(0, 5)))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("QUIT")
    STRESS_COMMANDS.append("\n".join(lines))


build_scale()
build_churn()
add("19_stress_scale", "stress", "Eight hundred deterministic mixed workload commands",
    STRESS_COMMANDS[0])
add("20_stress_adversarial_churn", "stress", "Interleaved create, customize, cancel, undo and query churn",
    STRESS_COMMANDS[1])


def write_all():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p498_cuisineconnect",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        path = os.path.join(HERE, case["in_file"])
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": case["in_file"],
            "out_file": case["out_file"],
            "expected_exit_code": case["expected_exit_code"],
            "timeout_ms": case["timeout_ms"],
            "description": case["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(CASES))


if __name__ == "__main__":
    write_all()
