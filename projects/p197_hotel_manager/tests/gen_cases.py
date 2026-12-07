"""Deterministic case generator for p197_hotel_manager (22 cases, 6 tags)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")


def join(lines):
    body = "\n".join(lines).rstrip("\n")
    if body == "":
        return ""
    return body + "\n"


def build_cases():
    cases = []

    def add(cid, tag, desc, lines):
        cases.append({
            "id": cid,
            "tag": tag,
            "description": desc,
            "body": join(lines),
        })

    add("01_smoke_basic", "smoke", "INIT plus one full booking lifecycle", [
        "INIT 2 500",
        "QUERY rooms",
        "BOOK R1 2 alice",
        "CHECKIN B1",
        "CHECKOUT B1 5",
        "STATS",
        "STATE",
        "QUIT",
    ])
    add("02_smoke_workflow", "smoke", "Two rooms, staff hire, rank and undo", [
        "INIT 3 800",
        "ADDROOM DLX 220",
        "BOOK R2 3 bob",
        "CHECKIN B1",
        "CHECKOUT B1 4",
        "STAFF zoe 90",
        "RANK revenue 3",
        "UNDO",
        "STATE",
        "QUIT",
    ])

    add("03_func_book_cycle", "functional", "Book, inspect, check in, check out", [
        "INIT 3 600",
        "BOOK R1 4 carol",
        "QUERY bookings",
        "QUERY booking B1",
        "CHECKIN B1",
        "QUERY occupied",
        "STATE",
        "CHECKOUT B1 5",
        "QUERY room R1",
        "QUERY active",
        "STATS",
    ])
    add("04_func_pricing_classes", "functional", "Class multipliers drive nightly price", [
        "INIT 1 1000",
        "ADDROOM SUP 200",
        "ADDROOM DLX 150",
        "PRICE R2 250",
        "BOOK R2 2 dave",
        "BOOK R3 1 erin",
        "CHECKIN B1",
        "CHECKIN B2",
        "CHECKOUT B1 4",
        "CHECKOUT B2 5",
        "STATS",
        "RANK revenue 3",
    ])
    add("05_func_ranking_tiebreak", "functional", "Equal scores break by room number", [
        "INIT 4 1200",
        "BOOK R1 2 a1",
        "BOOK R2 2 a2",
        "BOOK R3 1 a3",
        "CHECKIN B1",
        "CHECKIN B2",
        "CHECKIN B3",
        "CHECKOUT B1 5",
        "CHECKOUT B2 3",
        "CHECKOUT B3 5",
        "RANK revenue 4",
        "RANK nights 4",
        "RANK rating 4",
        "RANK rating 9",
    ])
    add("06_func_undo_stack", "functional", "Nested undo rewinds capital and bookings", [
        "INIT 2 700",
        "STAFF kim 100",
        "BOOK R1 2 liz",
        "CHECKIN B1",
        "CHECKOUT B1 5",
        "PRICE R2 180",
        "STATE",
        "UNDO",
        "UNDO",
        "STATE",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE",
        "UNDO",
    ])
    add("07_func_staff_wages", "functional", "Hiring, duplicate guard and wage totals", [
        "INIT 2 900",
        "STAFF ana 120",
        "STAFF ben 80",
        "STAFF ana 60",
        "STAFF cy 400",
        "QUERY staff",
        "QUERY staff ben",
        "STATS",
        "STATE",
    ])
    add("08_func_cross_state", "functional", "Undo booking then rebook another room", [
        "INIT 3 1000",
        "PRICE R1 300",
        "BOOK R1 2 mia",
        "UNDO",
        "QUERY room R1",
        "BOOK R2 3 mia",
        "BOOK R1 3 nia",
        "CHECKIN B1",
        "CHECKIN B2",
        "CHECKOUT B1 5",
        "CHECKOUT B2 5",
        "STATS",
    ])
    add("09_func_ratings_median", "functional", "Average and median rating in basis points", [
        "INIT 3 500",
        "BOOK R1 1 r1",
        "BOOK R2 1 r2",
        "BOOK R3 1 r3",
        "CHECKIN B1",
        "CHECKIN B2",
        "CHECKIN B3",
        "CHECKOUT B1 3",
        "CHECKOUT B2 5",
        "CHECKOUT B3 4",
        "STATS",
        "BOOK R1 2 r4",
        "CHECKIN B4",
        "CHECKOUT B4 2",
        "STATS",
    ])
    add("10_func_query_variants", "functional", "Every query selector and error selector", [
        "INIT 2 400",
        "BOOK R1 1 pam",
        "BOOK R2 1 quinn",
        "CHECKIN B2",
        "QUERY rooms",
        "QUERY bookings",
        "QUERY occupied",
        "QUERY active",
        "QUERY room R2",
        "QUERY room R9",
        "QUERY booking B9",
        "QUERY staff ghost",
        "QUERY bogus",
        "QUERY room",
        "STATS",
    ])

    add("11_edge_empty", "boundary", "Whitespace only stdin yields no output", [
        "   ",
        "",
        "\t\t",
        "    ",
        "",
    ])
    add("12_edge_thresholds", "boundary", "Exact inclusive bounds for every numeric field", [
        "INIT 0 0",
        "INIT 40 0",
        "INIT 41 1",
        "BOOK R1 1 t1",
        "CHECKIN B1",
        "CHECKOUT B1 1",
        "CHECKOUT B1 5",
        "BOOK R1 30 t2",
        "BOOK R1 31 t3",
        "BOOK R2 0 t4",
        "PRICE R1 10",
        "PRICE R1 500",
        "PRICE R1 9",
        "PRICE R1 501",
        "STAFF low 10",
        "STAFF high 400",
        "STAFF low2 9",
        "STAFF high2 401",
        "CHECKOUT B2 0",
        "CHECKOUT B2 6",
        "RANK revenue 1",
        "RANK revenue 40",
        "RANK revenue 41",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Signed, padded and oversized tokens", [
        "INIT 2 100",
        "BOOK R1 1 g",
        "BOOK R1 -2 g",
        "BOOK R1 2 g",
        "PRICE R1 -10",
        "PRICE R1 +50",
        "PRICE R1 007",
        "PRICE R1 1.5",
        "STAFF a1 -20",
        "STAFF a2 00020",
        "INIT -1 5",
        "INIT 2 -5",
        "INIT 2 999999999999999999",
        "CHECKOUT B1 0",
        "BOOK R2 999999999999 g",
        "INIT 1 0",
        "BOOK R1 1 z",
        "CHECKIN B3",
        "CHECKOUT B3 3",
        "STATS",
    ])
    add("14_edge_single_and_ties", "boundary", "Single room hotel and all-zero ties", [
        "INIT 1 100",
        "RANK revenue 1",
        "RANK nights 1",
        "RANK rating 1",
        "BOOK R1 1 solo",
        "CHECKIN B1",
        "CHECKOUT B1 5",
        "RANK rating 1",
        "STATS",
        "INIT 3 0",
        "RANK revenue 3",
        "STATE",
    ])

    add("15_cf_early_exits", "control_flow", "Guard clauses reject before mutating", [
        "INIT",
        "INIT 2",
        "INIT 2 3 4",
        "ADDROOM",
        "ADDROOM VIP 100",
        "ADDROOM STD 100",
        "BOOK R3 2 x",
        "BOOK R1 2",
        "BOOK R1 2 ok",
        "CHECKIN",
        "CHECKIN B9",
        "CHECKIN B1",
        "CHECKOUT B1",
        "CHECKOUT B1 4",
        "PRICE R9 100",
        "PRICE R2 999",
        "STAFF",
        "STAFF nan",
        "UNDO x",
        "STATS x",
        "STATE x",
        "STATS",
    ])
    add("16_cf_loop_break_continue", "control_flow", "Long listings and repeated undo drains", [
        "INIT 5 500",
        "BOOK R1 1 a",
        "BOOK R2 1 b",
        "BOOK R3 1 c",
        "BOOK R4 1 d",
        "BOOK R5 1 e",
        "QUERY rooms",
        "QUERY bookings",
        "CHECKIN B1",
        "CHECKIN B3",
        "QUERY occupied",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
    ])

    add("17_err_syntax_args", "error_handling", "Bad verbs, casing, extra tokens, bad ranks", [
        "init 2 100",
        "Init 2 100",
        "FOO bar",
        "",
        "RANK",
        "RANK revenue",
        "RANK revenue 0",
        "RANK revenue -1",
        "RANK bogus 2",
        "RANK revenue two",
        "QUERY",
        "QUERY rooms extra",
        "BOOK R1 two guest",
        "BOOK R1 2 bad!name",
        "STAFF bad name",
        "INIT 2 500",
        "RANK revenue 2",
        "STATS",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "INIT 2 500",
        "CHECKIN B7",
        "CHECKOUT B7 5",
        "PRICE R7 120",
        "BOOK R7 2 ghost",
        "CHECKIN B1",
        "BOOK R1 1 ada",
        "CHECKIN B1",
        "CHECKIN B1",
        "CHECKOUT B1 4",
        "CHECKOUT B1 4",
        "STAFF ada 50",
        "STAFF ada 60",
        "QUERY booking B1",
        "UNDO",
        "UNDO",
        "STATE",
        "RANK revenue 2",
        "STATS",
    ])

    rng = random.Random(2026)
    scale = ["INIT 6 9000"]
    bid = 0
    for cycle in range(30):
        for room in range(1, 7):
            bid += 1
            nights = (cycle + room) % 5 + 1
            scale.append("BOOK R%d %d g%d" % (room, nights, bid))
            scale.append("CHECKIN B%d" % bid)
            scale.append("CHECKOUT B%d %d" % (bid, (cycle + room) % 5 + 1))
        if cycle % 5 == 0:
            for room in range(1, 7):
                scale.append("PRICE R%d %d" % (room, 100 + rng.randrange(0, 200)))
            scale.append("RANK revenue 6")
            scale.append("STATS")
        if cycle % 4 == 0:
            scale.append("STAFF emp%d %d" % (cycle, 50 + rng.randrange(0, 200)))
        if cycle % 7 == 0:
            scale.append("QUERY rooms")
            scale.append("STATE")
    scale.append("QUIT")
    add("19_stress_scale", "stress", "Roughly 600 deterministic lifecycle commands", scale)

    churn_rng = random.Random(2026)
    churn = ["INIT 8 8000"]
    for step in range(540):
        pick = churn_rng.randrange(0, 18)
        if pick == 0:
            churn.append("BOOK R%d %d c%d" % (churn_rng.randrange(1, 9), churn_rng.randrange(1, 8), step))
        elif pick == 1:
            churn.append("CHECKIN B%d" % churn_rng.randrange(1, 41))
        elif pick == 2:
            churn.append("CHECKOUT B%d %d" % (churn_rng.randrange(1, 41), churn_rng.randrange(1, 6)))
        elif pick == 3:
            churn.append("PRICE R%d %d" % (churn_rng.randrange(1, 9), churn_rng.randrange(10, 300)))
        elif pick == 4:
            churn.append("STAFF s%d %d" % (churn_rng.randrange(0, 12), churn_rng.randrange(10, 200)))
        elif pick == 5:
            churn.append("ADDROOM %s %d" % (churn_rng.choice(["STD", "SUP", "DLX"]), churn_rng.randrange(10, 400)))
        elif pick == 6:
            churn.append("UNDO")
        elif pick == 7:
            churn.append("QUERY rooms")
        elif pick == 8:
            churn.append("QUERY bookings")
        elif pick == 9:
            churn.append("QUERY active")
        elif pick == 10:
            churn.append("QUERY room R%d" % churn_rng.randrange(1, 10))
        elif pick == 11:
            churn.append("RANK %s %d" % (churn_rng.choice(["revenue", "nights", "rating"]), churn_rng.randrange(1, 9)))
        elif pick == 12:
            churn.append("STATS")
        elif pick == 13:
            churn.append("STATE")
        elif pick == 14:
            churn.append("CHECKOUT B%d %d" % (churn_rng.randrange(1, 41), churn_rng.randrange(1, 6)))
        elif pick == 15:
            churn.append("BOOK R%d %d c%d" % (churn_rng.randrange(1, 9), churn_rng.randrange(1, 8), step))
        elif pick == 16:
            churn.append("QUERY booking B%d" % churn_rng.randrange(1, 41))
        else:
            churn.append("QUERY staff s%d" % churn_rng.randrange(0, 12))
    churn.append("QUIT")
    add("20_stress_adversarial_churn", "stress", "Interleaved book/checkin/undo/query churn", churn)

    add("21_cf_mixed_branching", "control_flow", "Alternating branches across room states", [
        "INIT 4 1500",
        "BOOK R1 1 a",
        "CHECKIN B1",
        "BOOK R1 1 b",
        "BOOK R2 2 c",
        "CHECKOUT B1 5",
        "BOOK R1 2 d",
        "CHECKIN B2",
        "UNDO",
        "CHECKIN B4",
        "CHECKOUT B4 3",
        "PRICE R2 40",
        "PRICE R2 400",
        "STAFF q1 10",
        "STAFF q2 400",
        "UNDO",
        "QUERY rooms",
        "RANK nights 4",
        "RANK revenue 2",
        "STATS",
        "STATE",
    ])

    return cases


def write_outputs(cases):
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    manifest_cases = []
    for case in cases:
        in_path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(case["body"])
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p197_hotel_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    manifest_path = os.path.join(ROOT, "tests", "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest_cases)


def main():
    cases = build_cases()
    total = write_outputs(cases)
    print("wrote " + str(total) + " cases")


if __name__ == "__main__":
    main()
