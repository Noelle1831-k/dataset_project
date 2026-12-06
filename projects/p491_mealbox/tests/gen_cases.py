"""Deterministic generator for the MealBox semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)

CASES = []


def emit(name, tag, lines, description):
    """Register one case and write its input file."""
    body = "\n".join(lines)
    if body and not body.endswith("\n"):
        body += "\n"
    path = os.path.join(CASE_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def catalog_lines(count, price_base=900, prep_base=20):
    lines = []
    for index in range(1, count + 1):
        lines.append("DISH %d rest%d %d %d %d" % (
            index, index % 5, prep_base + (index * 7) % 90,
            price_base + index * 33, 300 + (index * 11) % 400))
    return lines


def build_smoke():
    emit("01_smoke_basic", "smoke", [
        "DISH 1 thai 20 1250 640",
        "DISH 2 sushi 15 1800 520",
        "BOX 1 alice 2",
        "PICK 1 1",
        "PICK 1 2",
        "CONFIRM 1",
        "STATS",
    ], "two dishes packed into one box, priced and summarised")

    emit("02_smoke_workflow", "smoke", [
        "DISH 7 ramen 25 1499 720",
        "DISH 8 poke 10 1199 480",
        "DISH 9 curry 30 1350 690",
        "BOX 5 bob 4",
        "PICK 5 7",
        "PICK 5 8",
        "LIST OPEN",
        "CONFIRM 5",
        "LIST CONFIRMED",
        "RANK 3",
        "BOX 6 cara 0",
        "PICK 6 9",
        "PICK 6 7",
        "PICK 6 8",
        "CONFIRM 6",
        "STATS",
        "UNDO",
        "LIST OPEN",
    ], "full plan-browse-pack-confirm-rank-undo workflow")


def build_functional():
    emit("03_func_catalog_crud", "functional", [
        "DISH 11 thai 12 700 410",
        "DISH 11 thai 12 700 410",
        "DISH 12 ramen 40 950 650",
        "BOX 20 alice 1",
        "BOX 20 alice 1",
        "BOX 21 bob 6",
        "DISH 13 pho 0 1 0",
        "LIST ALL",
        "STATS",
    ], "catalog create, duplicate rejection and multi-status listing")

    emit("04_func_pick_drop", "functional", [
        "DISH 30 a1 10 500 200",
        "DISH 31 a2 10 600 220",
        "DISH 32 a3 10 700 240",
        "DISH 33 a4 10 800 260",
        "DISH 34 a5 10 900 280",
        "BOX 40 dana 3",
    ] + ["PICK 40 %d" % dish for dish in (30, 31, 32, 33, 34)] + [
        "DROP 40 31",
        "DROP 40 31",
        "PICK 40 31",
        "DROP 40 30",
        "PICK 40 34",
        "LIST OPEN",
        "UNDO",
        "UNDO",
        "LIST OPEN",
    ], "pick up to capacity, drop, re-pick and multi-step undo")

    emit("05_func_confirm_pricing", "functional", [
        "DISH 50 a 5 1999 100",
        "DISH 51 b 5 1 100",
        "DISH 52 c 5 400 100",
        "DISH 53 d 5 600 100",
        "BOX 60 u1 1",
        "PICK 60 50",
        "PICK 60 51",
        "CONFIRM 60",
        "BOX 61 u2 2",
        "PICK 61 50",
        "PICK 61 51",
        "PICK 61 52",
        "CONFIRM 61",
        "BOX 62 u3 3",
        "PICK 62 50",
        "PICK 62 51",
        "PICK 62 52",
        "PICK 62 53",
        "CONFIRM 62",
        "BOX 63 u4 4",
        "PICK 63 53",
        "CONFIRM 63",
        "STATS",
        "RANK 4",
    ], "discount basis points for 2, 3 and 4 picks plus insufficient picks")

    emit("06_func_scheduling_slots", "functional", [
        "DISH 70 a 345 100 10",
        "DISH 71 b 345 100 10",
        "BOX 80 s1 5",
        "PICK 80 70",
        "PICK 80 71",
        "CONFIRM 80",
        "DISH 72 a 0 100 10",
        "DISH 73 b 0 100 10",
        "BOX 81 s2 5",
        "PICK 81 72",
        "PICK 81 73",
        "CONFIRM 81",
        "DISH 74 a 120 100 10",
        "DISH 75 b 120 100 10",
        "BOX 82 s3 6",
        "PICK 82 74",
        "PICK 82 75",
        "CONFIRM 82",
        "DISH 76 a 226 100 10",
        "DISH 77 b 226 100 10",
        "BOX 83 s4 6",
        "PICK 83 76",
        "PICK 83 77",
        "CONFIRM 83",
        "DISH 78 a 346 100 10",
        "DISH 79 b 346 100 10",
        "BOX 84 s5 6",
        "PICK 84 78",
        "PICK 84 79",
        "CONFIRM 84",
        "STATS",
        "LIST ALL",
    ], "packing arithmetic around 120 minute slot boundaries including overflow")

    emit("07_func_undo_chain", "functional", [
        "DISH 90 a 10 500 100",
        "DISH 91 b 10 600 100",
        "BOX 95 una 2",
        "PICK 95 90",
        "PICK 95 91",
        "CONFIRM 95",
        "CANCEL 95",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL",
        "STATS",
        "UNDO",
    ], "six chained inverses unwind confirm, cancel, picks, box and dish")

    emit("08_func_list_filters", "functional", [
        "DISH 100 a 10 500 100",
        "DISH 101 b 10 600 100",
        "BOX 110 open1 0",
        "BOX 111 open2 6",
        "BOX 112 conf1 3",
        "BOX 113 canc1 3",
        "PICK 112 100",
        "PICK 112 101",
        "CONFIRM 112",
        "PICK 113 100",
        "PICK 113 101",
        "CONFIRM 113",
        "CANCEL 113",
        "LIST OPEN",
        "LIST CONFIRMED",
        "LIST CANCELLED",
        "LIST ALL",
        "LIST open",
    ], "status filters isolate open, confirmed, cancelled and all boxes")

    emit("09_func_rank_tiebreak", "functional", [
        "DISH 120 a 10 1000 100",
        "DISH 121 b 10 1000 100",
        "DISH 122 c 10 500 100",
        "BOX 130 t1 1",
        "PICK 130 120",
        "PICK 130 121",
        "CONFIRM 130",
        "BOX 131 t2 1",
        "PICK 131 120",
        "PICK 131 121",
        "CONFIRM 131",
        "BOX 132 t3 6",
        "PICK 132 120",
        "PICK 132 121",
        "CONFIRM 132",
        "BOX 133 t4 6",
        "PICK 133 120",
        "PICK 133 122",
        "CONFIRM 133",
        "RANK 2",
        "RANK 4",
        "RANK 9",
        "STATS",
    ], "equal totals resolved by slot then id, with short and oversized limits")

    emit("10_func_stats_aggregate", "functional", [
        "DISH 140 a 10 700 100",
        "DISH 141 b 10 900 100",
        "DISH 142 c 10 1100 100",
        "BOX 150 g1 0",
        "PICK 150 140",
        "PICK 150 141",
        "PICK 150 142",
        "CONFIRM 150",
        "BOX 151 g2 1",
        "PICK 151 141",
        "PICK 151 142",
        "CONFIRM 151",
        "BOX 152 g3 2",
        "PICK 152 142",
        "PICK 152 140",
        "CONFIRM 152",
        "BOX 153 g4 3",
        "PICK 153 141",
        "LIST OPEN",
        "STATS",
        "RANK 2",
        "STATS",
    ], "revenue, floor average ticket and top-dish tie resolution")


def build_boundary():
    emit("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
    ], "whitespace-only input produces no output and a clean exit")

    emit("12_edge_thresholds", "boundary", [
        "DISH 160 edge 1440 500000 5000",
        "DISH 161 edge 0 1 0",
        "BOX 170 edge 0",
        "BOX 171 edge 6",
        "BOX 172 edge 7",
        "BOX 173 edge -1",
        "DISH 162 edge 1441 100 100",
        "DISH 163 edge 10 500001 100",
        "DISH 164 edge 10 100 5001",
        "DISH 165 edge 10 100 -1",
        "BOX 174 edge -0",
        "LIST ALL",
    ], "inclusive numeric thresholds swept from just-below to just-above")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "DISH 0 zero 10 100 100",
        "DISH -5 neg 10 100 100",
        "DISH 180 neg 0 0 0",
        "DISH 181 huge 10 1234567890123456 100",
        "DISH 182 huge 1234567890123456 100 100",
        "DISH 183 ok 0 1 0",
        "BOX 0 zero 0",
        "BOX 185 edge -0",
        "BOX 186 edge 0",
        "PICK 0 183",
        "PICK 186 183",
        "CONFIRM 186",
        "STATS",
    ], "zero, negative, leading-zero and overflowing numeric literals")

    emit("14_edge_single_and_ties", "boundary", [
        "DISH 190 solo 0 100 0",
        "BOX 195 solo 0",
        "PICK 195 190",
        "CONFIRM 195",
        "STATS",
        "DISH 191 duo 0 100 0",
        "PICK 195 191",
        "CONFIRM 195",
        "BOX 196 twin 0",
        "PICK 196 190",
        "PICK 196 191",
        "CONFIRM 196",
        "BOX 197 twin2 0",
        "PICK 197 190",
        "PICK 197 191",
        "CONFIRM 197",
        "RANK 3",
        "STATS",
    ], "single-pick rejection, then identical boxes resolved by id ties")


def build_control_flow():
    emit("15_cf_early_exits", "control_flow", [
        "DISH 200 a 10 500 100",
        "STATS",
        "",
        "NOPE 1 2",
        "BOX 205 a 0",
        "PICK 205 200",
        "",
        "QUIT",
        "DISH 201 late 10 500 100",
        "STATS",
    ], "early exit on QUIT and blank lines skipped before routing")

    emit("16_cf_loop_continue_break", "control_flow", [
        "DISH 210 a 10 500 100",
        "DISH 211 b 10 600 100",
        "DISH 212 c 10 700 100",
        "DISH 213 d 10 800 100",
        "DISH 214 e 10 900 100",
        "BOX 220 loop 1",
        "PICK 220 210",
        "PICK 220 211",
        "PICK 220 212",
        "PICK 220 213",
        "PICK 220 214",
        "PICK 220 210",
        "DROP 220 214",
        "DROP 220 214",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL",
        "PICK 220 213",
        "PICK 220 214",
        "CONFIRM 220",
        "STATS",
    ], "capacity break, duplicate skip and undo drain exercised repeatedly")


def build_errors():
    emit("17_err_syntax_args", "error_handling", [
        "DISH",
        "DISH 1",
        "DISH a b c d e",
        "DISH 1 rest 10 100",
        "BOX",
        "BOX 1 user",
        "BOX one user 2",
        "PICK 1",
        "DROP 3 4 5",
        "LIST",
        "LIST open",
        "LIST UNKNOWN",
        "RANK",
        "RANK two",
        "RANK 0",
        "STATS extra",
        "UNDO extra",
        "BOGUS 1 2",
        "DISH 230 good 10 500 100",
        "BOX 231 good 2",
        "PICK 231 230",
        "LIST OPEN",
    ], "malformed arity, types, unknown enums and commands followed by recovery")

    emit("18_err_domain_recovery", "error_handling", [
        "BOX 240 a 0",
        "DISH 241 a 10 500 100",
        "DISH 241 a 10 500 100",
        "BOX 240 a 0",
        "PICK 999 241",
        "PICK 240 999",
        "PICK 240 241",
        "PICK 240 241",
        "DROP 240 999",
        "DROP 240 241",
        "CONFIRM 240",
        "CANCEL 240",
        "PICK 240 241",
        "CONFIRM 240",
        "CANCEL 999",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL",
        "STATS",
    ], "missing ids, duplicates and wrong-state guards with valid recovery")


def build_stress():
    lines = catalog_lines(80, 700, 10)
    for box in range(1, 61):
        lines.append("BOX %d user%d %d" % (1000 + box, box % 11, box % 7))
    for box in range(1, 61):
        for slot in range(4):
            dish = (box * 4 + slot) % 80 + 1
            lines.append("PICK %d %d" % (1000 + box, dish))
    for box in range(1, 51):
        lines.append("CONFIRM %d" % (1000 + box))
    for box in range(41, 51):
        lines.append("CANCEL %d" % (1000 + box))
    for box in range(1, 11):
        lines.append("DROP %d %d" % (1000 + box, box % 80 + 1))
    for _ in range(10):
        lines.append("UNDO")
    for _ in range(6):
        lines.append("LIST ALL")
        lines.append("LIST CONFIRMED")
        lines.append("RANK 8")
        lines.append("STATS")
    lines.extend([
        "PICK 9999 1",
        "PICK 1001 1",
        "DISH 1 rest0 10 500 100",
        "RANK 0",
        "LIST BAD",
        "UNDO",
        "STATS",
    ])
    emit("19_stress_scale", "stress", lines,
         "large catalog, sixty boxes, confirms, cancels and repeated analytics")

    RNG.seed(2026)
    churn = catalog_lines(20, 800, 5)
    for box in range(1, 16):
        churn.append("BOX %d churn%d %d" % (2000 + box, box % 4, box % 7))
    dish_pool = list(range(1, 21))
    for step in range(430):
        kind = RNG.choice(["PICK", "PICK", "PICK", "DROP", "CONFIRM",
                           "CANCEL", "UNDO", "LIST", "RANK", "STATS", "BOX"])
        box = 2001 + RNG.randrange(0, 15)
        dish = dish_pool[RNG.randrange(0, len(dish_pool))]
        if kind == "PICK":
            churn.append("PICK %d %d" % (box, dish))
        elif kind == "DROP":
            churn.append("DROP %d %d" % (box, dish))
        elif kind == "CONFIRM":
            churn.append("CONFIRM %d" % box)
        elif kind == "CANCEL":
            churn.append("CANCEL %d" % box)
        elif kind == "UNDO":
            churn.append("UNDO")
        elif kind == "LIST":
            churn.append("LIST " + RNG.choice(["OPEN", "CONFIRMED", "ALL"]))
        elif kind == "RANK":
            churn.append("RANK %d" % RNG.randrange(1, 12))
        elif kind == "STATS":
            churn.append("STATS")
        else:
            churn.append("BOX %d new%d %d" % (2000 + box, step % 7, step % 7))
    emit("20_stress_adversarial_churn", "stress", churn,
         "interleaved create, mutate, delete, undo and query churn")


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p491_mealbox",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
