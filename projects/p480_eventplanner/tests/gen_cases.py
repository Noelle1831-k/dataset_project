"""Deterministic generator for the EventPlanner semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p480_eventplanner"
CATS = ["caterer", "photographer", "decorator", "entertainment"]
TYPES = ["wedding", "conference", "party"]

CASES = []


def add_case(cid, tag, lines, description):
    text = "\n".join(lines)
    if text:
        text += "\n"
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(120):
        vid = 200 + i
        cat = CATS[i % 4]
        price = 100000 + rng.randrange(0, 60) * 100000
        cap = 20 + rng.randrange(0, 40) * 10
        rating = rng.randrange(0, 21) * 500
        lines.append("VENDOR %d %s V%03d %d %d %d tag%d"
                     % (vid, cat, i, price, cap, rating, i % 7))
    for i in range(40):
        eid = 300 + i
        req = ",".join(rng.sample(CATS, rng.randrange(1, 5)))
        lines.append("EVENT %d %s %d %d 2026%02d%02d %s"
                     % (eid, TYPES[i % 3], rng.randrange(20, 400),
                        1000000 + rng.randrange(0, 30) * 500000,
                        1 + i % 12, 1 + i % 27, req))
    for step in range(440):
        eid = 300 + rng.randrange(0, 40)
        vid = 200 + rng.randrange(0, 120)
        mode = step % 6
        if mode == 0:
            lines.append("PLAN %d" % eid)
        elif mode == 1:
            lines.append("RECOMMEND %d %s %d"
                         % (eid, CATS[rng.randrange(0, 4)], 1 + rng.randrange(0, 5)))
        elif mode == 2:
            lines.append("QUERY %s %d"
                         % (CATS[rng.randrange(0, 4)], rng.randrange(0, 11) * 1000))
        elif mode == 3:
            lines.append("STATS %d" % eid)
        elif mode == 4:
            lines.append("UPDATE %d %d %d %d"
                         % (vid, 100000 + rng.randrange(0, 80) * 100000,
                            20 + rng.randrange(0, 50) * 10,
                            rng.randrange(0, 21) * 500))
        else:
            lines.append("UNDO")
    lines.append("QUIT")
    return lines


def build_churn():
    rng = random.Random(2026)
    lines = []
    for i in range(30):
        vid = 400 + i
        lines.append("VENDOR %d %s C%03d %d %d %d churn"
                     % (vid, CATS[i % 4], i, 200000 + i * 10000,
                        50 + i, 3000 + i * 100))
    for i in range(15):
        eid = 600 + i
        lines.append("EVENT %d %s %d %d 202608%02d caterer,photographer,decorator"
                     % (eid, TYPES[i % 3], 30 + i * 8,
                        1000000 + i * 200000, 1 + i % 28))
    spare = 500
    for step in range(360):
        eid = 600 + rng.randrange(0, 15)
        mode = step % 5
        if mode == 0:
            lines.append("VENDOR %d %s N%03d %d %d %d fresh"
                         % (spare, CATS[rng.randrange(0, 4)], spare,
                            150000 + rng.randrange(0, 20) * 50000,
                            40 + rng.randrange(0, 60), rng.randrange(0, 21) * 500))
            spare += 1
        elif mode == 1:
            lines.append("UPDATE %d %d %d %d"
                         % (400 + rng.randrange(0, 30),
                            120000 + rng.randrange(0, 30) * 50000,
                            40 + rng.randrange(0, 40), rng.randrange(0, 21) * 400))
        elif mode == 2:
            lines.append("REMOVE %d" % (spare - 1 - rng.randrange(0, 5)))
        elif mode == 3:
            lines.append("PLAN %d" % eid)
        else:
            lines.append(rng.choice(["UNDO", "QUERY caterer 4000",
                                     "STATS %d" % eid]))
    lines.append("QUIT")
    return lines


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)

    add_case("01_smoke_basic", "smoke", [
        "EVENT 1 wedding 80 3000000 20260718 caterer",
        "VENDOR 11 caterer GoldenSpoon 900000 120 8700 family",
        "PLAN 1",
        "STATS 1",
        "QUIT",
    ], "create one event and one vendor, plan and summarise")

    add_case("02_smoke_workflow", "smoke", [
        "EVENT 2 conference 200 9000000 20260910 caterer,photographer,decorator",
        "VENDOR 21 caterer MetroBites 2200000 260 9100 corporate",
        "VENDOR 22 photographer FrameOne 1500000 400 8600 digital",
        "VENDOR 23 decorator StageCraft 1800000 300 7800 modern",
        "PLAN 2",
        "RECOMMEND 2 caterer 2",
        "UPDATE 21 2400000 260 9300",
        "QUERY caterer 9000",
        "STATS 2",
        "UNDO",
        "STATS 2",
        "QUIT",
    ], "full workflow including update and rollback")

    add_case("03_func_events", "functional", [
        "EVENT 10 wedding 150 8000000 20260501 caterer,decorator",
        "EVENT 11 conference 400 20000000 20261120 photographer,entertainment",
        "EVENT 12 party 50 1500000 20251231 -",
        "EVENT 10 party 10 100000 20250101 caterer",
        "EVENT 0 wedding 10 100 20250101 caterer",
        "PLAN 10",
        "STATS 12",
        "PLAN 99",
        "EVENT 13 wedding 1 1 20000101 entertainment",
        "STATS 13",
        "QUIT",
    ], "event creation, duplicate rejection and empty requirement sets")

    add_case("04_func_vendors", "functional", [
        "VENDOR 31 caterer CopperPot 1200000 220 8400 vegan",
        "VENDOR 32 photographer Shutter 900000 400 8900 outdoor",
        "VENDOR 33 decorator BloomRoom 700000 300 7600 rustic",
        "VENDOR 34 entertainment BrassBand 1100000 500 9200 live",
        "VENDOR 31 caterer CopyCat 100 10 1000 x",
        "VENDOR 35 caterer Bad@Name 100 10 1000 x",
        "QUERY entertainment 0",
        "QUERY decorator 8000",
        "QUIT",
    ], "vendor registry across all categories with duplicate and name guards")

    add_case("05_func_update", "functional", [
        "EVENT 20 party 100 4000000 20260801 caterer",
        "VENDOR 41 caterer Alpha 2000000 150 7000 a",
        "VENDOR 42 caterer Beta 1000000 150 7000 b",
        "RECOMMEND 20 caterer 2",
        "UPDATE 41 800000 150 9000",
        "RECOMMEND 20 caterer 2",
        "UPDATE 42 1000000 150 9500",
        "RECOMMEND 20 caterer 2",
        "UPDATE 77 100 10 100",
        "UNDO",
        "RECOMMEND 20 caterer 2",
        "QUIT",
    ], "updates reorder the ranking and undo restores the previous scores")

    add_case("06_func_plan_budget", "functional", [
        "EVENT 30 wedding 120 2500000 20260601 caterer,photographer,decorator",
        "VENDOR 51 caterer Big 2200000 300 9900 x",
        "VENDOR 52 caterer Small 600000 150 6000 y",
        "VENDOR 53 photographer Cam 1400000 400 9500 z",
        "VENDOR 54 photographer Snap 700000 200 8000 w",
        "VENDOR 55 decorator Deco 500000 250 7000 d",
        "PLAN 30",
        "STATS 30",
        "QUIT",
    ], "greedy planner must respect the shrinking remaining budget")

    add_case("07_func_plan_missing", "functional", [
        "EVENT 40 conference 200 5000000 20261010 caterer,photographer,decorator,entertainment",
        "VENDOR 61 caterer Lunch 1500000 250 8000 a",
        "PLAN 40",
        "RECOMMEND 40 photographer 3",
        "STATS 40",
        "QUIT",
    ], "requirements without matching vendors produce MISS lines")

    add_case("08_func_recommend", "functional", [
        "EVENT 50 party 100 3000000 20260704 caterer",
        "VENDOR 71 caterer TieA 500000 200 8000 a",
        "VENDOR 72 caterer TieB 500000 200 8000 b",
        "VENDOR 73 caterer TieC 400000 200 8000 c",
        "VENDOR 74 caterer Tiny 1000 50 10000 d",
        "RECOMMEND 50 caterer 2",
        "RECOMMEND 50 caterer 10",
        "QUERY caterer 8000",
        "QUIT",
    ], "top-k ranking with price and id tie-breaks and capacity filtering")

    add_case("09_func_query_filter", "functional", [
        "VENDOR 81 caterer R0 100000 20 0 a",
        "VENDOR 82 caterer R4999 100000 20 4999 b",
        "VENDOR 83 caterer R5000 100000 20 5000 c",
        "VENDOR 84 photographer R5001 100000 20 5001 d",
        "VENDOR 85 decorator R10000 100000 20 10000 e",
        "QUERY caterer 0",
        "QUERY caterer 5000",
        "QUERY caterer 5001",
        "QUERY photographer 10000",
        "QUERY entertainment 0",
        "QUIT",
    ], "rating threshold sweeps on both sides of each boundary")

    add_case("10_func_undo_chain", "functional", [
        "VENDOR 91 caterer First 100000 10 1000 a",
        "EVENT 60 wedding 10 1000000 20260101 caterer",
        "VENDOR 92 caterer Second 200000 20 2000 b",
        "UPDATE 91 300000 30 3000",
        "REMOVE 92",
        "PLAN 60",
        "UNDO",
        "QUERY caterer 0",
        "UNDO",
        "QUERY caterer 0",
        "UNDO",
        "QUERY caterer 0",
        "UNDO",
        "QUERY caterer 0",
        "UNDO",
        "QUERY caterer 0",
        "QUIT",
    ], "chained rollbacks across create, update and remove mutations")

    add_case("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t\t",
        "  \t  ",
        "",
        "QUIT",
    ], "blank and whitespace-only input produces no output")

    add_case("12_edge_thresholds", "boundary", [
        "EVENT 70 conference 100 1000000 20260303 caterer",
        "VENDOR 101 caterer ExactCap 500000 100 5000 a",
        "VENDOR 102 caterer UnderCap 100000 99 10000 b",
        "VENDOR 103 caterer PriceMax 1000000 200 6000 c",
        "VENDOR 104 caterer PriceOver 1000001 200 7000 d",
        "RECOMMEND 70 caterer 5",
        "PLAN 70",
        "QUERY caterer 5000",
        "QUERY caterer 10000",
        "STATS 70",
        "EVENT 71 party 1 1 20991231 -",
        "VENDOR 105 entertainment Z 1 1 0 e",
        "PLAN 71",
        "QUIT",
    ], "exact == boundaries for capacity, price, rating and date extrema")

    add_case("13_edge_zero_neg_extremes", "boundary", [
        "EVENT 0 wedding 10 100 20250101 caterer",
        "EVENT 80 wedding 0 100 20250101 caterer",
        "EVENT 81 wedding 10 0 20250101 caterer",
        "EVENT 82 wedding 10 100 19991231 -",
        "EVENT 83 wedding 10 100 21000101 -",
        "EVENT 84 wedding -5 100 20250101 -",
        "VENDOR 0 caterer Zed 100 100 100 t",
        "VENDOR 96 caterer Zero 0 100 100 t",
        "VENDOR 97 caterer Neg -100 100 100 t",
        "VENDOR 98 caterer Rate -1 100 100 t",
        "VENDOR 99 caterer BigRate 100 100 10001 t",
        "UPDATE 96 100 100 100",
        "REMOVE 96",
        "EVENT 85 party 1 1 20000101 -",
        "STATS 85",
        "QUIT",
    ], "zero, negative and out-of-range fields are rejected without crashing")

    add_case("14_edge_single_and_ties", "boundary", [
        "EVENT 90 wedding 50 2000000 20260202 caterer",
        "VENDOR 111 caterer Solo 800000 60 5000 only",
        "RECOMMEND 90 caterer 1",
        "PLAN 90",
        "STATS 90",
        "VENDOR 112 caterer Twin 800000 60 5000 copy",
        "RECOMMEND 90 caterer 2",
        "QUERY caterer 0",
        "QUIT",
    ], "single-vendor plan then an exact duplicate resolved by vendor id")

    add_case("15_cf_early_exits", "control_flow", [
        "PLAN 1",
        "STATS 1",
        "RECOMMEND 1 caterer 1",
        "QUERY caterer 0",
        "EVENT 120 party 10 100000 20250505 -",
        "FOO bar",
        "event 121 party 10 100000 20250505 -",
        "QUIT",
        "EVENT 122 wedding 1 1 20250101 -",
    ], "guard clauses on missing entities, unknown command and QUIT early exit")

    add_case("16_cf_loop_continue_break", "control_flow", [
        "VENDOR 131 caterer A 100000 10 1000 a",
        "VENDOR 132 photographer B 100000 10 2000 b",
        "VENDOR 133 caterer C 100000 10 3000 c",
        "VENDOR 134 decorator D 100000 10 4000 d",
        "VENDOR 135 caterer E 100000 10 5000 e",
        "VENDOR 136 entertainment F 100000 10 6000 f",
        "VENDOR 137 caterer G 100000 10 7000 g",
        "VENDOR 138 caterer H 100000 10 8000 h",
        "QUERY caterer 0",
        "QUERY caterer 6000",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUIT",
    ], "filter loops skip non-matching rows and undo drains until UNDO_EMPTY")

    add_case("17_err_syntax_args", "error_handling", [
        "EVENT",
        "EVENT 1 wedding 10 100 20250101",
        "EVENT 1 wedding 10 100 20250101 caterer extra",
        "VENDOR 1 caterer Name 100 10 100",
        "UPDATE 1 100 10",
        "UPDATE",
        "PLAN",
        "PLAN 1 2",
        "RECOMMEND 1 caterer",
        "RECOMMEND 1 caterer 0",
        "QUERY caterer",
        "QUERY nope 0",
        "REMOVE",
        "REMOVE abc",
        "QUIT",
    ], "arity and token-type validation on every command family")

    add_case("18_err_domain_recovery", "error_handling", [
        "EVENT 130 wedding 10 100000 20250606 caterer",
        "VENDOR 141 caterer Ok 50000 10 5000 a",
        "VENDOR 142 nope Bad 50000 10 5000 a",
        "VENDOR 143 caterer Bad@ 50000 10 5000 a",
        "VENDOR 144 caterer Good2 40000 10 6000 b",
        "EVENT 131 conference 0 100000 20250606 caterer",
        "UPDATE 141 45000 10 7000",
        "QUERY caterer 0",
        "RECOMMEND 130 caterer 2",
        "PLAN 130",
        "STATS 130",
        "QUIT",
    ], "domain rejections are followed by valid commands that still succeed")

    add_case("19_stress_scale", "stress", build_scale(),
             "600+ deterministic commands over 120 vendors and 40 events")

    add_case("20_stress_adversarial_churn", "stress", build_churn(),
             "interleaved add, update, remove, undo, plan and stats churn")

    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
