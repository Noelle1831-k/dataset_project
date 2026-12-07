#!/usr/bin/env python3
"""Generate the deterministic TransportTracker semantic-preservation suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
rng = random.Random(2026)
MODES = ("bus", "train", "taxi")
manifest_cases = []


def add_case(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    manifest_cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "ADD B1 bus 10 40 100 200 150",
    "ADD T1 train R1 120 500 600 300",
    "ADD X1 taxi C1 4 20 30 900",
    "STATS",
    "RANK 100 200 * 3",
    "TRIP 100 200 500 600 * 999999",
    "QUIT",
], "Basic creation, statistics, spatial ranking, and trip lookup.")

add_case("02_smoke_workflow", "smoke", [
    "ADD A bus L1 50 100 200 400",
    "UPDATE A 60 150 250 300",
    "ADD B taxi L2 4 0 0 1000",
    "DEL B",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "QUIT",
], "Stateful workflow with update, delete, and reverse-order undo.")

add_case("03_func_crud", "functional", [
    "ADD a1 bus M1 30 10 10 120",
    "ADD a1 bus M1 30 10 10 120",
    "ADD t2 train R5 200 4000 5000 800",
    "UPDATE a1 45 20 30 150",
    "UPDATE missing 4 0 0 0",
    "DEL t2",
    "DEL t2",
    "STATS",
    "UNDO",
    "RANK 20 30 bus 4",
    "QUIT",
], "Create, duplicate rejection, update, delete, and undo restoration.")

add_case("04_func_rank_ties", "functional", [
    "ADD r1 bus N1 20 0 0 100",
    "ADD r2 train N2 50 4 0 104",
    "ADD r3 bus N3 12 0 0 100",
    "ADD r4 taxi N4 4 12 0 120",
    "RANK 0 0 * 4",
    "RANK 0 0 bus 3",
    "RANK 0 0 train 2",
    "RANK 0 0 taxi 2",
    "RANK 0 0 * 1",
    "QUIT",
], "Mode filters, score ties, ascending-id tie breaks, and limits.")

add_case("05_func_trip_budget", "functional", [
    "ADD near taxi T1 4 0 0 100",
    "ADD mid bus T2 40 50 0 300",
    "ADD far train T3 300 400 0 900",
    "TRIP 0 0 100 0 * 1000",
    "TRIP 0 0 100 0 taxi 1000",
    "TRIP 0 0 100 0 train 1000",
    "TRIP 0 0 100 0 * 500",
    "TRIP 0 0 100 0 * 0",
], "Trip costs, eta arithmetic, mode selection, and tight budgets.")

add_case("06_func_undo_chain", "functional", [
    "ADD u1 bus U1 10 0 0 10",
    "ADD u2 train U2 20 10 10 20",
    "UPDATE u1 30 5 5 50",
    "DEL u2",
    "UPDATE u2 40 2 2 40",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
], "Deep undo reversals, failed mutations, and final empty history.")

add_case("07_func_stats_aggregates", "functional", [
    "ADD p1 bus A1 10 0 0 0",
    "ADD p2 bus A1 20 0 0 50",
    "ADD p3 train B2 30 0 0 100",
    "ADD p4 taxi B2 40 0 0 150",
    "ADD p5 taxi C3 50 0 0 200",
    "STATS",
    "DEL p3",
    "STATS",
    "QUIT",
], "Counts, sums, floor mean, lower median, lines, and mode groups.")

add_case("08_func_cross_command", "functional", [
    "ADD c1 bus Z9 25 100 100 75",
    "ADD c2 taxi Z9 5 110 110 200",
    "ADD c3 train Y8 100 500 500 400",
    "UPDATE c1 35 120 120 90",
    "RANK 100 100 * 10",
    "TRIP 100 100 140 140 * 800",
    "DEL c2",
    "STATS",
    "UNDO",
    "RANK 105 105 taxi 2",
    "STATS",
], "Cross-command state sharing between rank, trip, stats, and undo.")

add_case("09_func_capacity_reuse", "functional", [
    *["ADD C{:03d} {} L{} {} {} {} {}".format(
        i, MODES[i % 3], i % 7, 1 + i % 400,
        (i * 127) % 10001, (i * 311) % 10001, (i * 97) % 50001
      ) for i in range(1, 201)],
    "ADD EXTRA bus L9 10 0 0 10",
    "DEL C001",
    "ADD C201 bus L9 10 0 0 200",
    "UNDO",
    "UNDO",
    "STATS",
    "RANK 5000 5000 * 2",
], "Capacity ceiling, delete-and-reuse, and inverse restoration.")

add_case("10_func_rank_sort", "functional", [
    *["ADD q{:02d} {} K{} {} {} {} {}".format(
        i, MODES[i % 3], i % 5, 10 + i,
        (i * 7) % 31, (i * 11) % 31, (i * 13) % 200
      ) for i in range(1, 16)],
    "RANK 15 15 * 50",
    "RANK 15 15 bus 4",
    "UPDATE q01 40 15 15 5",
    "UPDATE q02 40 15 15 5",
    "RANK 15 15 * 6",
    "RANK 15 15 * 1",
], "Multi-key ranking, full limit saturation, and post-update ties.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "\t  \t",
], "Whitespace-only input reaches EOF without output.")

add_case("12_edge_thresholds", "boundary", [
    "ADD e1 bus E1 1 0 0 0",
    "ADD e2 train E2 400 10000 10000 50000",
    "ADD e3 bus E3 401 0 0 0",
    "ADD e4 bus E4 1 10001 0 0",
    "ADD e5 bus E5 1 0 10001 0",
    "ADD e6 bus E6 1 0 0 50001",
    "RANK 0 0 * 1",
    "RANK 0 0 * 50",
    "RANK 0 0 * 0",
    "RANK 0 0 * 51",
    "TRIP 0 0 0 0 * 0",
    "TRIP 0 0 0 0 * 1",
    "STATS",
], "Exact coordinate, capacity, fare, rank-limit, and budget edges.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "ADD z1 bus Z1 1 0 0 0",
    "ADD z2 taxi Z2 2 1 1 30000",
    "STATS",
    "ADD bad bus BAD -1 0 5",
    "ADD bad bus BAD 1 -1 0 5",
    "ADD bad bus BAD 1 0 0 -5",
    "ADD bad bus BAD 1 0 0 99999999999",
    "UPDATE z1 0 0 0 0",
    "UPDATE z1 1 0 0 50001",
    "RANK -1 0 * 2",
    "TRIP 0 0 0 0 bus -1",
    "UNDO",
    "UNDO",
    "STATS",
], "Zero-valued records, negative tokens, overflow, and recovery.")

add_case("14_edge_single_ties", "boundary", [
    "ADD solo bus ONE 10 5 5 20",
    "STATS",
    "RANK 5 5 * 50",
    "RANK 5 5 * 1",
    "TRIP 5 5 5 5 * 1000",
    "ADD tieA bus TWO 10 5 5 20",
    "ADD tieB taxi TWO 10 5 5 20",
    "RANK 5 5 * 50",
    "TRIP 5 5 5 5 * 1000",
    "QUIT",
], "Single-record reports and fully tied score/fare/id ordering.")

add_case("15_cf_early_guards", "control_flow", [
    "QUIT extra",
    "ADD g1 bus G1 10 1 1 1",
    "ADD g2 plane G2 10 1 1 1",
    "ADD g3 bus G3 10 1 1 1",
    "UPDATE g1 10 2 2 2",
    "UPDATE nope 10 2 2 2",
    "DEL nope",
    "RANK 2 2 * 2",
    "TRIP 1 1 2 2 * 300",
    "STATS",
    "QUIT",
], "Guard-order validation, rejected commands, and continued execution.")

add_case("16_cf_loop_continue_break", "control_flow", [
    *["ADD m{:02d} {} M{} {} {} {} {}".format(
        i, MODES[i % 3], i % 4, 5 + i,
        (i * 100) % 1001, (i * 50) % 501, (i * 25) % 300
      ) for i in range(1, 26)],
    "RANK 500 250 bus 7",
    "RANK 500 250 train 7",
    "RANK 500 250 * 13",
    "TRIP 10 10 200 200 bus 700",
    "TRIP 10 10 200 200 train 900",
    "TRIP 10 10 200 200 * 250",
    "STATS",
    "UNDO",
    "RANK 500 250 * 3",
], "Filter continues, bounded top-k loops, and budget cutoffs.")

add_case("17_err_syntax_args", "error_handling", [
    "ADD",
    "ADD a bus",
    "ADD a bus L 10 0 0",
    "UPDATE",
    "UPDATE a 1 2",
    "DEL",
    "DEL a b",
    "RANK",
    "RANK 0 0 bus",
    "RANK 0 0 bus 2 extra",
    "TRIP",
    "TRIP 1 2 3 4 bus",
    "STATS extra",
    "UNDO extra",
    "BOGUS",
    "add x bus L 1 0 0 0",
    "ADD ok bus L 10 0 0 0",
    "STATS",
    "QUIT",
], "Wrong arities and unknown commands followed by valid recovery.")

add_case("18_err_domain_recovery", "error_handling", [
    "ADD bad! bus L 10 0 0 0",
    "ADD b2 plane L 10 0 0 0",
    "ADD b3 bus L! 10 0 0 0",
    "ADD b4 bus TOOLONGXX 10 0 0 0",
    "ADD b5 bus L 10x 0 0 0",
    "ADD b5 bus L 10 0 0 0",
    "ADD b5 bus L 10 0 0 0",
    "UPDATE absent 10 0 0 0",
    "RANK 0 0 plane 2",
    "TRIP 0 0 0 0 plane 10",
    "ADD good bus OK 12 3 4 25",
    "UPDATE good 20 5 6 40",
    "RANK 0 0 * 2",
    "DEL good",
    "UNDO",
    "STATS",
], "Malformed identifiers, modes, lines, numbers, duplicates, and missing ids.")

stress_adds = []
for i in range(1, 161):
    stress_adds.append("ADD S{:03d} {} L{} {} {} {} {}".format(
        i, MODES[i % 3], i % 11, 1 + (i * 17) % 400,
        (i * 231) % 10001, (i * 719) % 10001, (i * 349) % 50001))

scale_ops = []
live = ["S{:03d}".format(i) for i in range(1, 161)]
for step in range(480):
    pick = rng.randrange(100)
    if pick < 24:
        target = live[rng.randrange(len(live))]
        scale_ops.append("UPDATE {} {} {} {} {}".format(
            target, 1 + rng.randrange(400), rng.randrange(10001),
            rng.randrange(10001), rng.randrange(50001)))
    elif pick < 42:
        target = live[rng.randrange(len(live))]
        scale_ops.append("DEL " + target)
    elif pick < 62:
        scale_ops.append("UNDO")
    elif pick < 80:
        scale_ops.append("RANK {} {} {} {}".format(
            rng.randrange(10001), rng.randrange(10001),
            rng.choice(MODES + ("*",)), 1 + rng.randrange(8)))
    elif pick < 94:
        scale_ops.append("TRIP {} {} {} {} {} {}".format(
            rng.randrange(10001), rng.randrange(10001),
            rng.randrange(10001), rng.randrange(10001),
            rng.choice(MODES + ("*",)), rng.randrange(800001)))
    else:
        scale_ops.append("STATS")

add_case("19_stress_scale", "stress", stress_adds + scale_ops,
         "640 deterministic commands with dense updates, queries, and undo.")

churn = []
for i in range(1, 101):
    churn.append("ADD H{:03d} {} H{} {} {} {} {}".format(
        i, MODES[i % 3], i % 5, 1 + (i * 13) % 400,
        (i * 109) % 10001, (i * 211) % 10001, (i * 197) % 50001))
live = ["H{:03d}".format(i) for i in range(1, 101)]
next_id = 101
for step in range(500):
    pick = rng.randrange(100)
    if pick < 13:
        churn.append("ADD H{:03d} {} H{} {} {} {} {}".format(
            next_id, rng.choice(MODES), rng.randrange(5),
            1 + rng.randrange(400), rng.randrange(10001),
            rng.randrange(10001), rng.randrange(50001)))
        live.append("H{:03d}".format(next_id))
        next_id += 1
    elif pick < 43:
        target = live[rng.randrange(len(live))]
        churn.append("UPDATE {} {} {} {} {}".format(
            target, 1 + rng.randrange(400), rng.randrange(10001),
            rng.randrange(10001), rng.randrange(50001)))
    elif pick < 57:
        target = live[rng.randrange(len(live))]
        churn.append("DEL " + target)
    elif pick < 72:
        churn.append("UNDO")
    elif pick < 86:
        churn.append("RANK {} {} {} {}".format(
            rng.randrange(10001), rng.randrange(10001),
            rng.choice(MODES + ("*",)), 1 + rng.randrange(50)))
    elif pick < 98:
        churn.append("TRIP {} {} {} {} {} {}".format(
            rng.randrange(10001), rng.randrange(10001),
            rng.randrange(10001), rng.randrange(10001),
            rng.choice(MODES + ("*",)), rng.randrange(700001)))
    else:
        churn.append("STATS")

add_case("20_stress_adversarial_churn", "stress", churn,
         "600 commands interleaving growth, deletion, undo, rank, and trip.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p423_transporttracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with (ROOT / "tests" / "manifest.json").open("w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(manifest_cases), "cases")
