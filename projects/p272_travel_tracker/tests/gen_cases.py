"""Deterministic generator for the Travel Tracker semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")

CASES_SPEC = []


def emit(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_SPEC.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    emit("01_smoke_basic", "smoke", "Three inserts, canonical listing and a stats summary.", [
        "ADD t1 Kyoto 2024 7 90 250000",
        "ADD t2 Alps 2023 5 80 180000",
        "ADD t3 Lisbon 2025 4 70 120000",
        "LIST",
        "STATS",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "Insert, update, rank, plan and a single undo.", [
        "ADD a1 Rome 2027 6 88 300000",
        "ADD a2 Oslo 2022 3 60 90000",
        "UPDATE a1 days 9",
        "RANK 3",
        "PLAN 250000",
        "UNDO",
        "STATS",
        "QUIT",
    ])


def functional_cases():
    emit("03_func_add_dup", "functional", "Successful inserts followed by a duplicate id rejection.", [
        "ADD f1 Venice 2021 5 77 210000",
        "ADD f2 Vienna 2021 5 77 210000",
        "ADD f1 Prague 2020 2 50 40000",
        "LIST",
        "STATS",
    ])
    emit("04_func_update_fields", "functional", "Every mutable field is replaced and observed.", [
        "ADD u1 Bali 2022 10 65 480000",
        "UPDATE u1 dest Java",
        "UPDATE u1 year 2028",
        "UPDATE u1 days 14",
        "UPDATE u1 rating 95",
        "UPDATE u1 cost 510000",
        "LIST",
        "RANK 2",
        "PLAN 600000",
    ])
    emit("05_func_delete_lookup", "functional", "Deletion, absent lookup and arity recovery.", [
        "ADD d1 Lima 2019 8 72 330000",
        "ADD d2 Cairo 2019 4 68 150000",
        "DEL d2",
        "LIST",
        "DEL d2",
        "DEL",
        "DEL d1",
        "LIST",
        "STATS",
    ])
    emit("06_func_undo_chain", "functional", "A four-deep undo chain restores adds, update and delete.", [
        "ADD h1 Riga 2020 3 55 80000",
        "ADD h2 Troy 2021 4 66 95000",
        "UPDATE h1 rating 91",
        "DEL h2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
    ])
    emit("07_func_list_filters", "functional", "Year equality and rating threshold predicates.", [
        "ADD q1 Nara 2023 4 88 160000",
        "ADD q2 Yuma 2023 2 40 50000",
        "ADD q3 Doha 2024 7 96 640000",
        "ADD q4 Kobe 2022 9 88 220000",
        "LIST YEAR 2023",
        "LIST RATING 88",
        "LIST RATING 0",
        "LIST RATING 101",
        "LIST MONTH 3",
    ])
    emit("08_func_rank_ties", "functional", "Equal composite scores resolve by ascending id.", [
        "ADD r1 Zeta 2024 5 70 100000",
        "ADD r2 Alpha 2024 5 70 100000",
        "ADD r3 Beta 2024 5 70 100000",
        "ADD r4 Gamma 2024 10 90 100000",
        "ADD r5 Delta 2024 1 10 900000",
        "RANK 4",
        "RANK 10",
    ])
    emit("09_func_stats_median", "functional", "Odd and even medians, distinct years and best-id picks.", [
        "ADD s1 A 2020 1 10 10000",
        "ADD s2 B 2021 2 40 20000",
        "ADD s3 C 2021 3 70 30000",
        "ADD s4 D 2022 4 90 40000",
        "STATS",
        "DEL s4",
        "STATS",
        "DEL s1",
        "STATS",
    ])
    emit("10_func_plan_budget", "functional", "Greedy cheapest-first planning across mixed years.", [
        "ADD p1 Far 2030 6 80 300000",
        "ADD p2 Near 2026 3 60 120000",
        "ADD p3 Old 2018 9 95 500000",
        "ADD p4 Mid 2027 4 70 120000",
        "ADD p5 Edge 2025 2 50 10000",
        "PLAN 360000",
        "PLAN 120000",
        "PLAN 0",
        "PLAN 999999999",
    ])


def boundary_cases():
    emit("11_edge_empty", "boundary", "Whitespace-only input terminates cleanly with no output.", [
        "",
        "   ",
        "\t",
        "   ",
    ])
    emit("12_edge_thresholds", "boundary", "Exact inclusive bounds and one step outside each.", [
        "ADD b1 T 1900 1 0 0",
        "ADD b2 T2 2100 365 100 10000000",
        "ADD b3 T3 1899 1 0 0",
        "ADD b4 T4 2101 365 100 10000000",
        "ADD b5 T5 2000 0 0 0",
        "ADD b6 T6 2000 366 0 0",
        "ADD b7 T7 2000 1 0 10000001",
        "LIST",
        "STATS",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Negative and signed-zero tokens under strict validation.", [
        "ADD z1 T 2020 -0 -5 -1000000",
        "ADD z2 T 2020 0 -1 999999",
        "ADD z3 T -2020 1 0 0",
        "ADD z4 T 2020 +5 +80 999999",
        "ADD z5 T 2020 5 101 0",
        "UPDATE z4 days -3",
        "UPDATE z4 days 0",
        "UPDATE z4 rating 100",
        "LIST",
        "STATS",
    ])
    emit("14_edge_single_and_ties", "boundary", "Single record plus rank and plan tie-breaks.", [
        "ADD e1 Solo 2029 7 62 5",
        "STATS",
        "RANK 1",
        "PLAN 5",
        "ADD e0 Solo 2029 7 62 5",
        "RANK 2",
        "PLAN 5",
        "LIST",
    ])


def control_flow_cases():
    emit("15_cf_early_exits", "control_flow", "Guard clauses reject commands before touching state.", [
        "ADD c1 Gdansk 2021 4 70 150000",
        "ADD c1 DUP 2021 4 70 150000",
        "UPDATE missing days 3",
        "UPDATE c1 color red",
        "RANK 0",
        "RANK 1001",
        "PLAN -1",
        "LIST YEAR 1700",
        "LIST RATING -2",
        "DEL c1",
        "ADD c2 Ghent 2024 2 55 70000",
        "STATS",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Predicate scans, repeated undo drain and restart.", [
        "ADD l1 A 2020 1 10 1000",
        "ADD l2 B 2020 2 20 2000",
        "ADD l3 C 2020 3 30 3000",
        "ADD l4 D 2020 4 40 4000",
        "ADD l5 E 2020 5 50 5000",
        "ADD l6 F 2020 6 60 6000",
        "LIST RATING 30",
        "LIST RATING 55",
        "RANK 4",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "ADD l7 G 2021 7 70 7000",
        "LIST",
    ])


def error_cases():
    emit("17_err_syntax_args", "error_handling", "Verb, arity, type, field and range errors stay printable.", [
        "FLY Tokyo",
        "ADD only_id",
        "ADD e1 T 2020 1 50 0 extra",
        "ADD e2 T 2020 x 50 0",
        "ADD e3 T 2020 1 5a 0",
        "UPDATE e1",
        "UPDATE e1 unknown 4",
        "RANK",
        "RANK two",
        "STATS extra",
        "LIST YEAR",
        "LIST YEAR two",
        "UNDO x",
        "STATS",
    ])
    emit("18_err_domain_recovery", "error_handling", "Out-of-domain writes leave prior state intact.", [
        "ADD g1 Porto 2021 5 80 200000",
        "ADD g2 Porto 2500 5 80 200000",
        "ADD g2 Porto 2021 5 101 200000",
        "ADD g3 %% 2021 5 80 200000",
        "UPDATE g1 year 1800",
        "UPDATE g1 dest $$$",
        "UPDATE g1 cost 99999999",
        "UPDATE g1 rating 100",
        "RANK 1",
        "STATS",
        "LIST",
    ])


def stress_cases():
    rng = random.Random(2026)
    lines = []
    counter = 0
    live = []
    for step in range(600):
        pick = rng.randint(0, 99)
        if pick < 50 or len(live) < 6:
            cid = "s%03d" % counter
            counter += 1
            year = rng.randint(2014, 2033)
            days = rng.randint(1, 40)
            rating = rng.randint(0, 100)
            cost = rng.randint(0, 900000)
            lines.append("ADD %s d%03d %d %d %d %d" % (cid, counter, year, days, rating, cost))
            live.append(cid)
        elif pick < 66:
            idx = rng.randrange(len(live))
            cid = live[idx]
            field = rng.choice(["dest", "year", "days", "rating", "cost"])
            if field == "dest":
                token = "d%03d" % rng.randint(1, 400)
            elif field == "year":
                token = "%d" % rng.randint(2010, 2035)
            elif field == "days":
                token = "%d" % rng.randint(1, 365)
            elif field == "rating":
                token = "%d" % rng.randint(0, 100)
            else:
                token = "%d" % rng.randint(0, 1000000)
            lines.append("UPDATE %s %s %s" % (cid, field, token))
        elif pick < 78:
            idx = rng.randrange(len(live))
            cid = live.pop(idx)
            lines.append("DEL %s" % cid)
        elif pick < 86:
            lines.append("UNDO")
        elif pick < 93:
            lines.append("LIST")
        elif pick < 97:
            lines.append("RANK 5")
        else:
            lines.append("STATS")
    lines.append("PLAN 750000")
    lines.append("STATS")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", "Six hundred deterministic mixed commands with live invariant checks.", lines)

    churn = []
    churn.append("ADD k0 Base 2024 10 50 100000")
    for cycle in range(1, 121):
        cid = "k%d" % cycle
        year = 2020 + (cycle % 14)
        cost = (cycle * 733) % 900000
        churn.append("ADD %s d%d %d %d %d %d" % (cid, cycle, year, (cycle % 20) + 1, (cycle * 7) % 101, cost))
        if cycle % 3 == 0:
            victim = "k%d" % (cycle - 2)
            churn.append("DEL %s" % victim)
            churn.append("UNDO")
        if cycle % 4 == 1:
            churn.append("UPDATE k0 rating %d" % ((cycle * 11) % 101))
        if cycle % 5 == 0:
            churn.append("UNDO")
            churn.append("LIST RATING 75")
        if cycle % 7 == 0:
            churn.append("RANK 6")
            churn.append("PLAN %d" % (200000 + cycle * 5000))
        if cycle % 11 == 0:
            churn.append("STATS")
    churn.append("UNDO")
    churn.append("LIST")
    churn.append("STATS")
    churn.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", "Add/delete/undo churn with interleaved queries every cycle.", churn)


def extra_cases():
    emit("21_func_cross_state", "functional", "Updates ripple into rank, stats and planning consistently.", [
        "ADD x1 Andorra 2025 2 40 90000",
        "ADD x2 Bergamo 2026 5 66 140000",
        "ADD x3 Cadiz 2026 8 84 260000",
        "ADD x4 Delft 2027 3 55 110000",
        "UPDATE x2 cost 145000",
        "UPDATE x3 rating 96",
        "UPDATE x4 year 2025",
        "RANK 3",
        "STATS",
        "PLAN 400000",
        "UNDO",
        "UNDO",
        "STATS",
        "LIST YEAR 2026",
    ])
    emit("22_func_rank_tiebreak", "functional", "Different cost/days mixtures collapse to equal scores.", [
        "ADD y1 a 2026 10 50 200000",
        "ADD y2 bb 2026 1 50 218000",
        "ADD y3 ccc 2026 20 50 180000",
        "ADD y4 dddd 2026 5 50 210000",
        "ADD y5 eeeee 2026 2 50 216000",
        "RANK 3",
        "RANK 5",
        "PLAN 500000",
    ])


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    extra_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p272_travel_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_SPEC,
    }
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_SPEC))


if __name__ == "__main__":
    main()
