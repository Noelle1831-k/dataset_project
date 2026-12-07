"""Deterministic case generator for the p029 city planner protocol suite."""
import json
import random

from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TAGS = ("smoke", "functional", "boundary", "control_flow", "error_handling", "stress")

CASES.mkdir(parents=True, exist_ok=True)


def emit(entries, cid, tag, lines, desc):
    text = "\n".join(lines)
    if len(text) > 0:
        text = text + "\n"
    (CASES / (cid + ".in")).write_text(text)
    entries.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 4000 if tag == "stress" else 2000,
        "description": desc,
    })


def road_row(width, y):
    lines = []
    for x in range(width):
        lines.append("BUILD ROAD " + str(x) + " " + str(y))
    return lines


def smoke_cases(entries):
    emit(entries, "01_smoke_basic", "smoke", [
        "INIT 8 8 20000 800",
        "BUILD ROAD 0 0",
        "BUILD RES 1 0",
        "BUILD COM 2 0",
        "STATS",
        "QUIT",
    ], "one road, two buildings and a stats snapshot")

    emit(entries, "02_smoke_workflow", "smoke",
         ["INIT 12 9 30000 1200"] + road_row(4, 0) + [
             "BUILD RES 3 1",
             "BUILD RES 4 1",
             "BUILD COM 2 1",
             "BUILD IND 3 2",
             "BUILD PARK 1 1",
             "STEP 2",
             "QUERY 4",
             "LIST RES",
             "RANK 5",
             "STATS",
             "QUIT",
         ], "median city with two ticks, query, list, rank and stats")


def functional_cases(entries):
    emit(entries, "03_func_placement", "functional",
         ["INIT 5 5 50000 1000"] + road_row(5, 0) + [
             "BUILD RES 0 1",
             "BUILD RES 1 1 2",
             "BUILD COM 2 1 3",
             "BUILD IND 3 1 4",
             "BUILD PARK 4 1 5",
             "BUILD RES 0 1",
             "BUILD ROAD 1 1",
             "BUILD UNKNOWN 2 2",
             "BUILD RES -1 2",
             "STATS",
             "QUIT",
         ], "every land-use type, level variants, duplicate and bad-type rejects")

    emit(entries, "04_func_upgrade_budget", "functional",
         ["INIT 6 6 20000 1000",
          "BUILD ROAD 0 0",
          "BUILD RES 1 0",
          "UPGRADE 2",
          "UPGRADE 2",
          "UPGRADE 2",
          "UPGRADE 2",
          "UPGRADE 2",
          "QUERY 2",
          "UPGRADE 2",
          "UPGRADE 1",
          "STATS",
          "QUIT",
         ], "cost schedule 1->5, level cap rejection and road upgrade refusal")

    emit(entries, "05_func_demolish_refund", "functional",
         ["INIT 8 8 30000 900",
          "BUILD ROAD 0 0",
          "BUILD RES 1 0 3",
          "BUILD COM 2 0 2",
          "BUILD PARK 3 0 4",
          "DEMOLISH 2",
          "DEMOLISH 3",
          "DEMOLISH 4",
          "DEMOLISH 9",
          "BUILD RES 1 0",
          "QUERY 1",
          "STATS",
          "QUIT",
         ], "floor-halved refunds, missing id, cell reuse after demolition")

    emit(entries, "06_func_road_connectivity", "functional",
         ["INIT 12 12 80000 1500",
          "BUILD ROAD 0 0",
          "BUILD RES 4 0",
          "BUILD RES 5 0",
          "BUILD COM 6 0",
          "BUILD RES 8 8",
          "BUILD RES 7 8",
          "BUILD RES 9 8",
          "BUILD RES 8 7",
          "BUILD RES 8 9",
          "BUILD IND 2 2 2",
          "QUERY 2",
          "QUERY 3",
          "QUERY 4",
          "QUERY 5",
          "STATS",
          "QUIT",
         ], "BFS distance cutoff at 4 and a fully walled-in building at -1")

    emit(entries, "07_func_step_economy", "functional",
         ["INIT 14 14 120000 5000"] + road_row(6, 0) + [
             "BUILD RES 1 1 2",
             "BUILD RES 3 1 3",
             "BUILD COM 5 1 4",
             "BUILD IND 4 2 3",
             "BUILD PARK 2 2 2",
             "STEP 1",
             "STEP 3",
             "STATS",
             "DEMOLISH 3",
             "STEP 2",
             "STATS",
             "QUIT",
         ], "revenue/upkeep accumulation across ticks and a mid-run demolition")

    emit(entries, "08_func_query_list", "functional",
         ["INIT 7 7 20000 700",
          "BUILD ROAD 0 0",
          "BUILD RES 1 0",
          "BUILD RES 2 0",
          "BUILD COM 3 0",
          "BUILD PARK 0 1",
          "LIST RES",
          "LIST COM",
          "LIST IND",
          "LIST ROAD",
          "QUERY 3",
          "QUERY 4",
          "QUERY 6",
          "QUERY 7",
          "DEMOLISH 2",
          "LIST RES",
          "QUERY 2",
          "RANK 2",
          "QUIT",
         ], "listing per type, empty type, and query after removal")

    emit(entries, "09_func_rank_ties", "functional",
         ["INIT 9 9 40000 1000",
          "BUILD ROAD 4 4",
          "BUILD RES 4 5",
          "BUILD RES 4 3",
          "BUILD COM 3 4",
          "BUILD COM 5 4",
          "BUILD PARK 4 6",
          "BUILD IND 4 2",
          "RANK 10",
          "RANK 2 RES",
          "RANK 2 COM",
          "RANK 1 PARK",
          "RANK 0",
          "RANK 3 BAD",
          "QUIT",
         ], "equal values tie-broken by ascending id, K overrun and type filters")

    emit(entries, "10_func_undo_chain", "functional",
         ["INIT 8 8 40000 1000",
          "BUILD ROAD 0 0",
          "STATS",
          "BUILD RES 1 0",
          "STATS",
          "BUILD COM 2 0",
          "STEP 1",
          "STATS",
          "UNDO",
          "STATS",
          "UNDO",
          "STATS",
          "UNDO",
          "STATS",
          "UNDO",
          "UNDO",
          "STATS",
          "QUIT",
         ], "four-deep rollback chain ending in an empty-stack rejection")

    emit(entries, "11_func_cross_state", "functional",
         ["INIT 10 10 60000 1200",
          "BUILD ROAD 0 0",
          "BUILD ROAD 1 0",
          "BUILD RES 4 0",
          "QUERY 3",
          "DEMOLISH 1",
          "QUERY 3",
          "DEMOLISH 2",
          "QUERY 3",
          "BUILD ROAD 2 0",
          "QUERY 3",
          "STEP 2",
          "STATS",
          "QUIT",
         ], "road removal flips SERVED and population, rebuild restores it")


def boundary_cases(entries):
    emit(entries, "12_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
        "QUIT",
        "STATS",
    ], "blank and whitespace lines only, QUIT swallows trailing input")

    emit(entries, "13_edge_thresholds", "boundary", [
        "INIT 1 1 1000 0",
        "BUILD RES 0 0",
        "QUERY 1",
        "STEP 1",
        "BUILD RES 0 0",
        "BUILD RES 0 0 2",
        "INIT 3 3 5000 10000",
        "BUILD ROAD 0 0",
        "BUILD RES 1 0 5",
        "BUILD RES 2 0 6",
        "UPGRADE 2",
        "STEP 1",
        "INIT 3 3 1000 0",
        "BUILD RES 0 0 2",
        "STEP 2",
        "STATS",
        "QUIT",
    ], "exact-budget success, cost-exceeded failure, level 5 cap and tax extremes")

    emit(entries, "14_edge_zero_neg_extremes", "boundary", [
        "INIT 4 4 0 0",
        "BUILD RES 0 0",
        "BUILD ROAD 0 0",
        "BUILD PARK -1 0",
        "BUILD PARK 0 -1",
        "BUILD COM 4 0",
        "BUILD IND 0 4",
        "BUILD RES 2 2 999999999999",
        "BUILD RES +2 +2",
        "BUILD RES 0 1 007",
        "QUERY 7",
        "INIT 2 2 5000000 10000",
        "BUILD ROAD 0 0",
        "BUILD RES 1 0 5",
        "STEP 3",
        "STATS",
        "QUIT",
    ], "zero treasury, negative coordinates, overflow tokens and signed/zero-padded ints")

    emit(entries, "15_edge_single_and_ties", "boundary", [
        "INIT 1 1 10000 1000",
        "BUILD ROAD 0 0",
        "BUILD PARK 0 0",
        "STATS",
        "INIT 2 2 10000 1000",
        "BUILD RES 0 0",
        "BUILD RES 1 0",
        "BUILD RES 0 1",
        "BUILD RES 1 1",
        "RANK 4",
        "STATS",
        "QUIT",
    ], "single-cell city, full 2x2 tie block and deterministic rank order")


def control_cases(entries):
    emit(entries, "16_cf_early_exits", "control_flow", [
        "INIT 6 6 10000 1000",
        "BUILD RES 0 0",
        "BUILD COM 0 0 7",
        "BUILD IND 0 0 0",
        "BUILD ROAD 0 0",
        "UPGRADE 1 2",
        "DEMOLISH",
        "QUERY 9",
        "RANK -3",
        "STEP 0",
        "STEP 1",
        "BUILD RES 1 1",
        "LIST PARK",
        "UNDO",
        "QUIT",
        "BUILD RES 2 2",
        "STATS",
    ], "guard clauses and early returns, then QUIT discards trailing lines")

    emit(entries, "17_cf_loop_continue_break", "control_flow", [
        "INIT 10 10 30000 1500",
        "BUILD ROAD 0 0",
        "BUILD ROAD 1 0",
        "BUILD RES 2 0",
        "BUILD RES 2 1",
        "BUILD COM 2 2",
        "STEP 4",
        "LIST RES",
        "LIST COM",
        "LIST IND",
        "LIST PARK",
        "LIST ROAD",
        "RANK 3",
        "STEP 1000",
        "STATS",
        "STEP 1001",
        "STEP -1",
        "QUIT",
    ], "long loop with continue/break and the 1000-step boundary")


def error_cases(entries):
    emit(entries, "18_err_syntax_args", "error_handling", [
        "init 4 4 10000 1000",
        "INIT",
        "INIT 4 4",
        "INIT 4 4 10000",
        "INIT a b c d",
        "INIT 4 4 10000 1000",
        "BUILD",
        "BUILD RES",
        "BUILD RES 1",
        "BUILD RES 1 1 1 1",
        "BUILD res 1 1",
        "BUILD RES x y",
        "BUILD RES 1 1 z",
        "UPGRADE",
        "UPGRADE x",
        "DEMOLISH",
        "DEMOLISH x",
        "QUERY",
        "QUERY x",
        "LIST",
        "LIST nope",
        "RANK",
        "RANK x",
        "STATS 1",
        "UNDO 1",
        "BOGUS",
        "BOGUS 1 2",
        "STATS",
        "QUIT",
    ], "wrong arities, lowercase verbs, non-numeric ids and unknown commands")

    emit(entries, "19_err_domain_recovery", "error_handling", [
        "INIT 5 5 2000 1000",
        "BUILD RES 0 0",
        "BUILD COM 0 0",
        "BUILD ROAD 0 0 4",
        "BUILD RES 0 4 3",
        "UILD ROAD 1 1",
        "BUILD IND 0 0 9",
        "UPGRADE 1",
        "UPGRADE 2",
        "DEMOLISH 1",
        "DEMOLISH 1",
        "BUILD ROAD 2 2",
        "BUILD RES 3 3",
        "STEP 1",
        "QUERY 2",
        "RANK 2",
        "STATS",
        "QUIT",
    ], "domain rejections each followed by a valid recovery command")

    emit(entries, "20_err_state_and_undo", "error_handling", [
        "BUILD RES 0 0",
        "STEP 1",
        "STATS",
        "QUERY 1",
        "LIST RES",
        "RANK 1",
        "UNDO",
        "INIT 4 4 5000 500",
        "UNDO",
        "BUILD RES 1 1",
        "UNDO",
        "UNDO",
        "QUERY 1",
        "STATS",
        "QUIT",
    ], "pre-INIT state violations and undo without any recorded frame")


def stress_cases(entries):
    rng = random.Random(2026)
    kinds = ["RES", "COM", "IND", "PARK", "ROAD"]
    lines = ["INIT 40 40 5000000 2000"]
    lines = lines + road_row(20, 0) + road_row(20, 1)
    for step in range(560):
        pick = rng.randrange(100)
        if pick < 62:
            btype = kinds[rng.randrange(5)]
            x = rng.randrange(0, 40)
            y = rng.randrange(0, 40)
            level = 1 if btype == "ROAD" else rng.randrange(1, 6)
            lines.append("BUILD " + btype + " " + str(x) + " " + str(y) + " " + str(level))
        elif pick < 72:
            lines.append("UPGRADE " + str(rng.randrange(1, 120)))
        elif pick < 80:
            lines.append("DEMOLISH " + str(rng.randrange(1, 120)))
        elif pick < 86:
            lines.append("QUERY " + str(rng.randrange(1, 120)))
        elif pick < 90:
            lines.append("LIST " + kinds[rng.randrange(5)])
        elif pick < 93:
            lines.append("RANK " + str(rng.randrange(1, 12)))
        elif pick < 96:
            lines.append("STEP " + str(rng.randrange(1, 6)))
        elif pick < 99:
            lines.append("UNDO")
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("RANK 8")
    lines.append("QUIT")
    emit(entries, "21_stress_scale", "stress", lines,
         "600 deterministic operations over a 40x40 grid with periodic ticks")

    rng2 = random.Random(2026 + 7)
    lines = ["INIT 20 20 900000 3000"]
    lines = lines + road_row(8, 0)
    live = []
    for step in range(420):
        mode = rng2.randrange(100)
        if mode < 40 or len(live) < 3:
            btype = kinds[rng2.randrange(5)]
            x = rng2.randrange(0, 20)
            y = rng2.randrange(0, 20)
            level = 1 if btype == "ROAD" else rng2.randrange(1, 4)
            lines.append("BUILD " + btype + " " + str(x) + " " + str(y) + " " + str(level))
            live.append(step + 1)
        elif mode < 55:
            target = live[rng2.randrange(len(live))]
            lines.append("UPGRADE " + str(target))
        elif mode < 68:
            target = live[rng2.randrange(len(live))]
            lines.append("DEMOLISH " + str(target))
        elif mode < 78:
            lines.append("UNDO")
        elif mode < 84:
            lines.append("STEP 1")
        elif mode < 92:
            lines.append("QUERY " + str(live[rng2.randrange(len(live))]))
        elif mode < 97:
            lines.append("RANK " + str(rng2.randrange(1, 6)))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    emit(entries, "22_stress_adversarial_churn", "stress", lines,
         "interleaved add/upgrade/demolish/undo churn mixed with queries")


def main():
    entries = []
    smoke_cases(entries)
    functional_cases(entries)
    boundary_cases(entries)
    control_cases(entries)
    error_cases(entries)
    stress_cases(entries)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p029_city_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print("cases:", len(entries))
    for entry in entries:
        if entry["tag"] not in TAGS:
            print("bad tag", entry["id"])


if __name__ == "__main__":
    main()
