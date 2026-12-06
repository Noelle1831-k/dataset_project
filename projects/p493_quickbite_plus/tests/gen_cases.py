"""Deterministic generator for the QuickBite Plus semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 2026


def emit(bucket, cid, tag, desc, lines):
    body = "\n".join(lines) + "\n"
    bucket.append({
        "id": cid,
        "tag": tag,
        "description": desc,
        "content": body,
    })


def literal_cases(bucket):
    emit(bucket, "01_smoke_basic", "smoke", "Add one restaurant, dish, user and inspect the menu.",
         ["ADD_RESTAURANT R1 Bowl Thai 4500 3",
          "ADD_DISH D1 R1 PadThai 1299 180 90",
          "ADD_USER U1 Ann Thai 1500",
          "MENU R1",
          "RECOMMEND U1 3",
          "ORDER O1 U1 D1 1 DELIVERY",
          "STATS",
          "QUIT"])

    emit(bucket, "02_smoke_workflow", "smoke", "Full browse, order, cancel and undo workflow.",
         ["ADD_RESTAURANT R1 Bowl Thai 4500 3",
          "ADD_RESTAURANT R2 Green Vegan 4100 2",
          "ADD_DISH D1 R1 PadThai 1299 180 90",
          "ADD_DISH D2 R2 KaleBowl 899 120 70",
          "ADD_USER U1 Ann Thai 1500",
          "MENU R1 1500 5",
          "ORDER O1 U1 D1 2 DELIVERY",
          "STATS",
          "CANCEL O1",
          "STATS",
          "UNDO",
          "KIT U1 2 4000",
          "QUIT"])

    emit(bucket, "03_func_menu_filtering", "functional",
         "Menu filtering by price window, limit and score ordering.",
         ["ADD_RESTAURANT R1 Noodle Thai 4200 5",
          "ADD_RESTAURANT R2 Leaf Vegan 3900 4",
          "ADD_DISH D1 R1 Pho 1200 150 80",
          "ADD_DISH D2 R1 Ramen 1800 200 80",
          "ADD_DISH D3 R1 Salad 900 90 65",
          "ADD_DISH D4 R1 Tempura 2400 300 95",
          "ADD_DISH D5 R2 Curry 1500 180 70",
          "MENU R1",
          "MENU R1 1800",
          "MENU R1 1500 1",
          "MENU R2 800",
          "MENU R9",
          "QUIT"])

    emit(bucket, "04_func_order_fees", "functional",
         "Delivery fee threshold and pickup exemption.",
         ["ADD_RESTAURANT R1 Grill Grill 4400 6",
          "ADD_DISH D1 R1 Steak 900 260 88",
          "ADD_USER U1 Bo Grill 3000",
          "ORDER O1 U1 D1 2 DELIVERY",
          "ORDER O2 U1 D1 3 DELIVERY",
          "ORDER O3 U1 D1 2 PICKUP",
          "ORDER O4 U1 D1 1 DELIVERY",
          "STATS",
          "QUIT"])

    emit(bucket, "05_func_capacity", "functional",
         "Restaurant capacity gate and recovery after cancellation.",
         ["ADD_RESTAURANT R1 Tiny Thai 3000 2",
          "ADD_RESTAURANT R2 Huge Vegan 3000 9",
          "ADD_DISH D1 R1 Soup 700 100 60",
          "ADD_DISH D2 R2 Stew 700 100 60",
          "ADD_USER U1 Kim Thai 5000",
          "ORDER O1 U1 D1 1 PICKUP",
          "ORDER O2 U1 D1 2 PICKUP",
          "ORDER O3 U1 D1 1 PICKUP",
          "CANCEL O1",
          "ORDER O4 U1 D1 3 DELIVERY",
          "ORDER O5 U1 D2 1 PICKUP",
          "ORDER O6 U1 D2 1 PICKUP",
          "STATS",
          "QUIT"])

    emit(bucket, "06_func_recommend_ties", "functional",
         "Equal scores must break ties by dish id, then by price.",
         ["ADD_RESTAURANT R1 Same Thai 4000 9",
          "ADD_DISH B7 R1 SameSeven 1000 100 60",
          "ADD_DISH B3 R1 SameThree 1000 100 60",
          "ADD_DISH A5 R1 SameFive 1000 100 60",
          "ADD_DISH C1 R1 Cheap 500 100 60",
          "ADD_DISH D9 R1 Pricy 4000 100 60",
          "ADD_USER U1 Zed Thai 2000",
          "RECOMMEND U1 5",
          "RECOMMEND U1 2",
          "ADD_USER U2 Low Thai 0",
          "RECOMMEND U2 3",
          "QUIT"])

    emit(bucket, "07_func_kit_budget", "functional",
         "Weekly kit greedy fill skips unaffordable dishes.",
         ["ADD_RESTAURANT R1 Box Vegan 4200 8",
          "ADD_DISH D1 R1 Oats 500 100 70",
          "ADD_DISH D2 R1 Tofu 900 150 85",
          "ADD_DISH D3 R1 Caviar 9000 200 99",
          "ADD_DISH D4 R1 Rice 300 80 60",
          "ADD_DISH D5 R1 Bean 700 120 75",
          "ADD_USER U1 Mia Vegan 5000",
          "KIT U1 2 5000",
          "KIT U1 1 5000",
          "KIT U1 3 0",
          "KIT U1 8 20000",
          "STATS",
          "QUIT"])

    emit(bucket, "08_func_undo_stack", "functional",
         "Deep undo chain including cancel replay and empty-stack guard.",
         ["ADD_RESTAURANT R1 Stack Thai 4000 5",
          "ADD_DISH D1 R1 Bowl 1100 140 77",
          "ADD_USER U1 Eve Thai 2500",
          "ORDER O1 U1 D1 2 DELIVERY",
          "CANCEL O1",
          "STATS",
          "UNDO",
          "STATS",
          "UNDO",
          "UNDO",
          "UNDO",
          "UNDO",
          "UNDO",
          "STATS",
          "QUIT"])

    emit(bucket, "09_func_stats_aggregation", "functional",
         "Aggregate revenue, floored average and leaderboards.",
         ["ADD_RESTAURANT R1 Alpha Thai 4000 9",
          "ADD_RESTAURANT R2 Beta Vegan 3600 9",
          "ADD_DISH D1 R1 One 1000 100 60",
          "ADD_DISH D2 R1 Two 2000 100 60",
          "ADD_DISH D3 R2 Three 3000 100 60",
          "ADD_USER U1 Kim Thai 6000",
          "ORDER O1 U1 D1 1 PICKUP",
          "ORDER O2 U1 D2 1 PICKUP",
          "ORDER O3 U1 D3 1 PICKUP",
          "ORDER O4 U1 D1 2 PICKUP",
          "STATS",
          "CANCEL O4",
          "STATS",
          "QUIT"])

    emit(bucket, "10_func_cross_state", "functional",
         "Queries react to later mutations and undo restores menus.",
         ["ADD_RESTAURANT R1 Cross Thai 4000 4",
          "ADD_USER U1 Lee Thai 1800",
          "ADD_DISH D1 R1 First 800 100 50",
          "MENU R1",
          "ORDER O1 U1 D1 2 DELIVERY",
          "STATS",
          "UNDO",
          "ADD_DISH D2 R1 Second 1400 200 88",
          "MENU R1",
          "RECOMMEND U1 4",
          "UNDO",
          "MENU R1",
          "STATS",
          "QUIT"])

    emit(bucket, "11_edge_empty", "boundary",
         "Blank lines, whitespace and a bare quit produce no output.",
         ["", "   ", "\t", "QUIT", "", ""])

    emit(bucket, "12_edge_thresholds", "boundary",
         "Exact inclusive windows plus one-past-the-edge rejects.",
         ["ADD_RESTAURANT R1 A Thai 0 999",
          "ADD_RESTAURANT R2 B Thai 5000 1",
          "ADD_RESTAURANT R3 C Thai 5001 1",
          "ADD_RESTAURANT R4 D Thai 0 0",
          "ADD_DISH D1 R1 A 1 1 0",
          "ADD_DISH D2 R1 B 99999 600 100",
          "ADD_DISH D3 R1 C 100000 600 100",
          "ADD_DISH D4 R1 D 1 601 100",
          "ADD_DISH D5 R1 E 1 1 101",
          "ADD_USER U1 X Thai 0",
          "ADD_USER U2 Y Thai 1000000",
          "ADD_USER U3 Z Thai 1000001",
          "ORDER O1 U1 D1 99 PICKUP",
          "ORDER O2 U1 D1 100 PICKUP",
          "ORDER O3 U1 D2 1 DELIVERY",
          "MENU R2 99999 1",
          "MENU R2 99999 51",
          "RECOMMEND U1 20",
          "RECOMMEND U1 21",
          "KIT U1 8 0",
          "STATS",
          "QUIT"])

    emit(bucket, "13_edge_zero_neg_extremes", "boundary",
         "Zero and negative values must be rejected by their windows.",
         ["ADD_RESTAURANT R1 A Thai -1 1",
          "ADD_RESTAURANT R1 A Thai 100 1",
          "ADD_DISH D1 R1 A -5 10 50",
          "ADD_DISH D1 R1 A 0 10 50",
          "ADD_DISH D1 R1 A 10 0 50",
          "ADD_DISH D1 R1 A 10 10 -1",
          "ADD_DISH D1 R1 A 10 10 50",
          "ADD_USER U1 A Thai -100",
          "ADD_USER U1 A Thai 0",
          "ORDER O1 U1 D1 0 PICKUP",
          "ORDER O1 U1 D1 -3 PICKUP",
          "MENU R1 -1",
          "MENU R1 0",
          "KIT U1 0 100",
          "KIT U1 1 0",
          "RECOMMEND U1 0",
          "RECOMMEND U1 -2",
          "STATS",
          "QUIT"])

    emit(bucket, "14_edge_single_and_ties", "boundary",
         "Single records and three-way identical ranking keys.",
         ["ADD_RESTAURANT R1 Solo Thai 1000 3",
          "ADD_DISH B2 R1 Same 1000 100 50",
          "ADD_DISH B1 R1 Same 1000 100 50",
          "ADD_DISH A9 R1 Same 1000 100 50",
          "ADD_USER U1 One Thai 1000",
          "MENU R1",
          "MENU R1 1000 2",
          "RECOMMEND U1 3",
          "ORDER O1 U1 B1 1 DELIVERY",
          "STATS",
          "QUIT"])

    emit(bucket, "15_cf_early_exits", "control_flow",
         "Guard clauses return early, later commands still recover.",
         ["ADD_USER U1 Ann Thai 1200",
          "ADD_RESTAURANT R1 A Thai 4000 2",
          "ADD_RESTAURANT R1 B Thai 4000 2",
          "ADD_DISH D1 R9 Ghost 500 100 50",
          "ADD_DISH D1 R1 Real 500 100 50",
          "ADD_DISH D1 R1 Clone 500 100 50",
          "ORDER O1 U9 D1 1 PICKUP",
          "ORDER O1 U1 D9 1 PICKUP",
          "ORDER O1 U1 D1 1 BOX",
          "ORDER O1 U1 D1 1 PICKUP",
          "ORDER O1 U1 D1 1 PICKUP",
          "MENU R1 500",
          "STATS",
          "QUIT"])

    emit(bucket, "16_cf_loop_continue_break", "control_flow",
         "Kit loop continues past expensive dishes and menu loop breaks at limit.",
         ["ADD_RESTAURANT R1 Loop Vegan 4000 20",
          "ADD_USER U1 Kit Vegan 3000",
          "ADD_DISH D1 R1 A 100 10 95",
          "ADD_DISH D2 R1 B 5000 20 94",
          "ADD_DISH D3 R1 C 200 30 93",
          "ADD_DISH D4 R1 D 9000 40 92",
          "ADD_DISH D5 R1 E 300 50 91",
          "ADD_DISH D6 R1 F 400 60 90",
          "ADD_DISH D7 R1 G 600 70 89",
          "ADD_DISH D8 R1 H 700 80 88",
          "ADD_DISH D9 R1 I 800 90 87",
          "ADD_DISH D10 R1 J 50 100 86",
          "KIT U1 1 3000",
          "KIT U1 4 2000",
          "MENU R1 99999 3",
          "MENU R1 700 5",
          "QUIT"])

    emit(bucket, "17_err_syntax_args", "error_handling",
         "Bad arity, unknown verbs, malformed numbers and invalid ids.",
         ["ADD_RESTAURANT",
          "ADD_RESTAURANT R1",
          "ADD_RESTAURANT R1 N Thai 4000",
          "ADD_DISH D1 R1 N 100 100",
          "ADD_USER U1 N Thai",
          "MENU",
          "RECOMMEND U1",
          "KIT U1",
          "STATS extra",
          "UNDO extra",
          "CANCEL",
          "ORDER O1 U1 D1",
          "NOPE",
          "add_restaurant R1 N Thai 4000 5",
          "ADD_RESTAURANT R1 N Thai 40x0 5",
          "ADD_RESTAURANT R1 N Thai 4.5 5",
          "ADD_RESTAURANT @bad N Thai 4000 5",
          "ADD_RESTAURANT R1 N Thai 4000 5",
          "ADD_DISH D1 R1 N 1o0 10 50",
          "ADD_DISH D1 R1 N 100 10 5O",
          "ADD_DISH D1 R1 N 100 10 50",
          "ORDER O1 U1 D1 2 BOX",
          "ORDER O1 U1 D1 2 PICKUP",
          "QUIT"])

    emit(bucket, "18_err_domain_recovery", "error_handling",
         "Domain violations are followed by valid recovery commands.",
         ["ADD_DISH D1 R1 X 500 100 50",
          "ORDER O1 U1 D1 1 PICKUP",
          "ADD_RESTAURANT R1 A Thai 4000 1",
          "ADD_USER U1 Ann Thai 1000",
          "ADD_DISH D1 R1 X 500 100 50",
          "ORDER O1 U1 D9 1 PICKUP",
          "ORDER O1 U1 D1 1 PICKUP",
          "ORDER O2 U1 D1 1 PICKUP",
          "CANCEL O7",
          "UNDO",
          "UNDO",
          "ADD_RESTAURANT R1 B Thai 4000 1",
          "ADD_DISH D1 R1 Y 600 100 60",
          "ADD_USER U1 Bee Thai 1000",
          "ORDER O1 U1 D1 2 DELIVERY",
          "MENU R1",
          "UNDO",
          "ORDER O3 U1 D1 1 PICKUP",
          "STATS",
          "QUIT"])


def stress_scale(rnd):
    cuisines = ["Thai", "Vegan", "Sushi", "Pizza", "Cafe", "Grill"]
    lines = []
    for i in range(6):
        lines.append("ADD_RESTAURANT R%d House%d %s %d %d" % (
            i, i, cuisines[i], 3000 + i * 200, 2 + i % 3))
    for i in range(30):
        price = 400 + (i * 137) % 4000
        prep = 60 + (i * 29) % 420
        score = 40 + (i * 23) % 60
        lines.append("ADD_DISH D%d R%d Dish%d %d %d %d" % (
            i, i % 6, i, price, prep, score))
    for i in range(6):
        lines.append("ADD_USER U%d User%d %s %d" % (i, i, cuisines[i], 1000 + i * 500))
    for step in range(520):
        kind = step % 10
        if kind < 6:
            lines.append("ORDER O%d U%d D%d %d %s" % (
                step, step % 6, (step * 7) % 30, 1 + step % 3,
                "DELIVERY" if step % 2 == 0 else "PICKUP"))
        elif kind == 6:
            lines.append("MENU R%d %d %d" % (step % 6, 600 + (step * 211) % 3000, 1 + step % 7))
        elif kind == 7:
            lines.append("RECOMMEND U%d %d" % (step % 6, 1 + step % 6))
        elif kind == 8:
            lines.append("KIT U%d %d %d" % (step % 6, 1 + step % 4, 500 + (step * 97) % 4000))
        else:
            if step > 100 and rnd.randint(0, 3) == 0:
                lines.append("CANCEL O%d" % (step - 1))
            else:
                lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn(rnd):
    lines = [
        "ADD_RESTAURANT R1 Alpha Thai 4000 3",
        "ADD_RESTAURANT R2 Beta Vegan 3800 2",
        "ADD_USER U1 Kim Thai 2200",
        "ADD_USER U2 Lou Vegan 900",
    ]
    for i in range(8):
        lines.append("ADD_DISH D%d R%d Gen%d %d %d %d" % (
            i, 1 + i % 2, i, 300 + i * 120, 80 + i * 10, 60 + i * 4))
    for step in range(160):
        pick = step % 7
        if pick == 0:
            lines.append("ADD_DISH D%d R%d Gen%d %d %d %d" % (
                step % 8, 1 + step % 2, step % 8, 300 + step * 37 % 900,
                90 + step % 60, 55 + step % 40))
        elif pick == 1:
            lines.append("ORDER O%d U%d D%d %d %s" % (
                step, 1 + step % 2, (step * 3) % 8, 1 + step % 4,
                "DELIVERY" if step % 3 else "PICKUP"))
        elif pick == 2:
            lines.append("CANCEL O%d" % (step - 2))
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append("MENU R%d %d %d" % (1 + step % 5, 400 + step * 71 % 2200, 1 + step % 6))
        elif pick == 5:
            lines.append("RECOMMEND U%d %d" % (1 + step % 2, 1 + step % 5))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


def build():
    random.seed(SEED)
    rnd = random.Random(SEED)
    bucket = []
    literal_cases(bucket)
    emit(bucket, "19_stress_scale", "stress",
         "Six restaurants, thirty dishes and 520 mixed command rounds.", stress_scale(rnd))
    emit(bucket, "20_stress_adversarial_churn", "stress",
         "Interleaved add, order, cancel, undo, query and stats churn.", stress_churn(rnd))
    return bucket


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p493_quickbite_plus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in cases:
        in_name = item["id"] + ".in"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(item["content"])
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
