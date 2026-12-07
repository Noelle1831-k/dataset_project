"""Deterministic generator for the transportation planner conformance corpus."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
MANIFEST = []


def add_case(cid, tag, desc, lines):
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    MANIFEST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def case_smoke_one():
    return [
        "ADD R1 BUS A B 12 40 600",
        "ADD R2 WALK B C 3 30 0",
        "ADD R3 TRAIN A C 25 15 1200",
        "RANK ALL 2",
        "STATS ALL",
        "HIST",
        "QUIT",
    ]


def case_smoke_two():
    return [
        "ADD E1 CAR A B 8 20 300",
        "ADD E2 BUS B C 5 25 150",
        "ADD E3 TRAIN A C 40 18 900",
        "PLAN A C 100 2000",
        "UNDO",
        "STATS BUS",
        "PLAN A C 40 2000",
    ]


def case_plan_cheapest():
    return [
        "ADD D1 BUS A D 1 10 900",
        "ADD H1 WALK A B 1 5 100",
        "ADD H2 WALK B C 1 5 100",
        "ADD H3 WALK C D 1 5 100",
        "PLAN A D 100 2000",
        "PLAN A D 12 2000",
        "PLAN A D 9 2000",
        "ADD H4 CAR B D 2 8 50",
        "PLAN A D 100 2000",
        "PLAN A D 100 120",
        "PLAN A D 13 120",
    ]


def case_plan_constraints():
    return [
        "ADD K1 BUS P Q 5 10 200",
        "ADD K2 BUS Q R 5 10 300",
        "ADD K3 TRAIN P R 30 12 500",
        "ADD K4 WALK R S 2 8 0",
        "PLAN P S 30 500",
        "PLAN P S 20 500",
        "PLAN P S 19 500",
        "PLAN P S 30 499",
        "PLAN P P 10 10",
        "PLAN P S 30 1000",
        "PLAN P S 0 0",
    ]


def case_rank_tiebreak():
    return [
        "ADD B1 BUS X Y 10 20 300",
        "ADD B2 BUS X Y 5 10 100",
        "ADD B3 WALK X Y 20 40 100",
        "ADD B4 WALK X Y 2 7 40",
        "RANK BUS 5",
        "RANK WALK 5",
        "RANK ALL 2",
        "RANK TRAIN 5",
        "RANK ALL 0",
        "STATS WALK",
    ]


def case_stats_even():
    return [
        "ADD C1 BUS A B 10 10 100",
        "ADD C2 CAR B C 20 20 200",
        "ADD C3 TRAIN C D 30 30 300",
        "ADD C4 WALK D E 40 40 1000",
        "STATS ALL",
        "STATS TRAIN",
        "DEL C4",
        "STATS ALL",
        "UNDO",
        "STATS ALL",
        "RANK ALL 9",
    ]


def case_undo_chain():
    return [
        "ADD U1 BUS A B 4 9 120",
        "ADD U2 WALK B C 2 20 0",
        "UPD U1 6 9 90",
        "DEL U2",
        "HIST",
        "UNDO",
        "UNDO",
        "UNDO",
        "HIST",
        "UNDO",
        "STATS ALL",
        "PLAN A C 40 500",
    ]


def case_cache_invalidation():
    return [
        "ADD V1 BUS A B 10 30 400",
        "ADD V2 TRAIN B C 20 40 300",
        "ADD V3 CAR A C 50 90 1100",
        "PLAN A C 100 2000",
        "UPD V1 10 90 400",
        "PLAN A C 100 2000",
        "UPD V1 10 30 700",
        "PLAN A C 100 2000",
        "DEL V2",
        "PLAN A C 100 2000",
        "UNDO",
        "PLAN A C 100 2000",
        "STATS CAR",
    ]


def case_normalize():
    return [
        "add n1 bus aa bb 5 10 120",
        "ADD N2 train BB CC 7 12 300",
        "plan aa cc 100 900",
        "Plan AA CC 15 900",
        "rank all 3",
        "stats Bus",
        "hist",
    ]


def case_rank_window():
    return [
        "ADD W1 WALK L1 L2 1 60 0",
        "ADD W2 BUS L2 L3 10 30 200",
        "ADD W3 CAR L3 L4 30 25 900",
        "ADD W4 TRAIN L4 L5 100 50 4000",
        "RANK ALL 100",
        "RANK CAR 1",
        "RANK BUS 1",
        "RANK ALL 3",
        "STATS ALL",
    ]


def case_edge_empty():
    return ["", "   ", "\t\t", "\r", "   \t  "]


def case_edge_thresholds():
    return [
        "ADD MAX1 BUS N1 N2 100000 100000 1000000",
        "ADD MAX2 WALK N2 N3 100000 1 0",
        "ADD BIG1 BUS N3 N4 100001 1 1",
        "ADD BIG2 BUS N3 N4 1 100001 1",
        "ADD BIG3 BUS N3 N4 1 1 1000001",
        "PLAN N1 N3 100001 1000000",
        "PLAN N1 N3 100000 1000000",
        "PLAN N1 N3 100001 999999",
        "UPD MAX1 100000 100000 1000000",
        "UPD MAX1 0 5 5",
        "UPD MAX1 5 0 5",
        "UPD MAX1 5 5 -1",
        "RANK ALL 3",
        "STATS ALL",
    ]


def case_edge_zero_neg():
    return [
        "ADD Z1 WALK A B 1 1 0",
        "ADD Z2 BUS B C 2 3 -0",
        "ADD Z3 BUS C D -0 4 5",
        "ADD Z4 BUS D E 3 -1 5",
        "PLAN A C 0 0",
        "PLAN A C 1 0",
        "PLAN A C 4 0",
        "PLAN A C -1 5",
        "PLAN A C 5 -5",
        "UPD Z1 1 1 +0",
        "UPD Z1 -2 2 2",
        "STATS ALL",
        "RANK ALL 2",
    ]


def case_edge_single_ties():
    return [
        "ADD T1 BUS A B 5 10 250",
        "PLAN A B 10 250",
        "PLAN A B 9 250",
        "PLAN A B 10 249",
        "ADD T2 BUS A B 5 10 250",
        "ADD T3 CAR A B 5 10 250",
        "PLAN A B 10 250",
        "PLAN A B 20 500",
        "RANK ALL 5",
        "STATS ALL",
        "DEL T1",
        "PLAN A B 10 250",
        "STATS ALL",
    ]


def case_cf_early_exits():
    return [
        "",
        "ADD F1 BUS A B 3 7 40",
        "   ",
        "STATS ALL",
        "ADD F2 TRAIN B C 4 9 90",
        "QUIT",
        "ADD F3 BUS C D 5 5 50",
        "THIS SHOULD NOT EXECUTE",
        "PLAN A C 100 500",
    ]


def case_cf_loop():
    lines = []
    for i in range(12):
        lines.append("ADD L%02d WALK S%d S%d 1 3 %d" % (i, i, i + 1, i))
        if i % 3 == 1:
            lines.append("ADD L%02d BUS S%d S%d bad 3 1" % (i, i, i + 1))
        if i % 4 == 2:
            lines.append("UPD L%02d 1 2 0" % i)
    lines.extend([
        "PLAN S0 S12 200 900",
        "RANK WALK 4",
        "STATS WALK",
        "DEL L03",
        "PLAN S0 S12 200 900",
        "UNDO",
        "PLAN S0 S12 200 900",
    ])
    return lines


def case_err_syntax():
    return [
        "ADD R1",
        "ADD R1 BUS A B 1 2",
        "ADD R1 BUS A B 1 x 3",
        "ADD R1 BUS A B 1 2 3 extra",
        "UPD R1 1 2",
        "DEL R1 R2",
        "PLAN A B 10",
        "PLAN A B 10 20 extra",
        "RANK ALL",
        "RANK ALL 2 3",
        "STATS",
        "STATS ALL BUS",
        "UNDO 2",
        "HIST now",
        "add ok1 bus a b 2 4 60",
        "STATS ALL",
    ]


def case_err_domain():
    return [
        "ADD R1 BUS A B 5 10 100",
        "ADD R1 CAR C D 1 2 3",
        "ADD R2 FLY A B 1 2 3",
        "ADD R3 BUS A A 1 2 3",
        "ADD R4 BUS A B -1 2 3",
        "UPD R9 1 2 3",
        "DEL R9",
        "PLAN A Z 100 1000",
        "FOO BAR",
        "RANK AIR 3",
        "STATS AIR",
        "UNDO",
        "ADD R5 TRAIN B C 4 6 200",
        "PLAN A C 100 1000",
        "STATS ALL",
        "UNDO",
        "HIST",
        "STATS ALL",
    ]


def case_stress_scale(rng):
    stops = ["S%02d" % i for i in range(40)]
    modes = ["BUS", "TRAIN", "CAR", "WALK"]
    lines = []
    for i in range(120):
        rid = "E%03d" % i
        left = i % 40
        right = (i * 7 + 13) % 40
        if left == right:
            right = (right + 1) % 40
        lines.append("ADD %s %s %s %s %d %d %d" % (
            rid, modes[i % 4], stops[left], stops[right],
            rng.randint(1, 500), rng.randint(2, 300), rng.randint(0, 4000)))
    for j in range(500):
        kind = j % 10
        if kind == 0:
            lines.append("PLAN %s %s %d %d" % (
                stops[rng.randrange(40)], stops[rng.randrange(40)],
                rng.choice([60, 200, 600]), rng.choice([0, 500, 3000])))
        elif kind == 1:
            lines.append("RANK %s 5" % modes[rng.randrange(4)])
        elif kind == 2:
            lines.append("STATS ALL")
        elif kind == 3:
            lines.append("UPD E%03d %d %d %d" % (
                rng.randrange(120), rng.randint(1, 400), rng.randint(1, 250),
                rng.randint(0, 3000)))
        elif kind == 4:
            lines.append("DEL E%03d" % rng.randrange(120))
        elif kind == 5:
            lines.append("UNDO")
        elif kind == 6:
            lines.append("ADD X%03d %s %s %s %d %d %d" % (
                j, modes[j % 4], stops[rng.randrange(40)], stops[rng.randrange(40)],
                rng.randint(1, 100), rng.randint(1, 100), rng.randint(0, 900)))
        elif kind == 7:
            lines.append("HIST")
        elif kind == 8:
            lines.append("PLAN %s %s 1000 9000" % (
                stops[rng.randrange(40)], stops[rng.randrange(40)]))
        else:
            lines.append("RANK ALL 3")
    return lines


def case_stress_churn(rng):
    modes = ["BUS", "TRAIN", "CAR", "WALK"]
    nodes = ["M%02d" % i for i in range(16)]
    lines = []
    for i in range(24):
        left = i % 16
        right = (i * 5 + 3) % 16
        if left == right:
            right = (right + 1) % 16
        lines.append("ADD K%02d %s %s %s %d %d %d" % (
            i, modes[i % 4], nodes[left], nodes[right],
            rng.randint(1, 90), rng.randint(2, 80), rng.randint(0, 700)))
    for j in range(400):
        kind = j % 8
        target = "K%02d" % rng.randrange(32)
        if kind == 0:
            lines.append("ADD K%02d %s %s %s %d %d %d" % (
                j % 32, modes[j % 4], nodes[rng.randrange(16)], nodes[rng.randrange(16)],
                rng.randint(1, 60), rng.randint(2, 60), rng.randint(0, 500)))
        elif kind == 1:
            lines.append("UPD %s %d %d %d" % (
                target, rng.randint(1, 60), rng.randint(1, 60), rng.randint(0, 500)))
        elif kind == 2:
            lines.append("DEL " + target)
        elif kind == 3:
            lines.append("UNDO")
        elif kind == 4:
            lines.append("PLAN %s %s %d %d" % (
                nodes[rng.randrange(16)], nodes[rng.randrange(16)],
                rng.choice([30, 120]), rng.choice([300, 1200])))
        elif kind == 5:
            lines.append("RANK %s 4" % modes[rng.randrange(4)])
        elif kind == 6:
            lines.append("STATS " + rng.choice(["ALL", "BUS", "WALK"]))
        else:
            lines.append("HIST")
    return lines


def main():
    rng = random.Random(2026)
    add_case("01_smoke_basic", "smoke", "basic add, rank, stats and history",
             case_smoke_one())
    add_case("02_smoke_workflow", "smoke", "plan then undo then stats workflow",
             case_smoke_two())
    add_case("03_func_plan_cheapest", "functional", "cheapest multi-hop itinerary search",
             case_plan_cheapest())
    add_case("04_func_plan_constraints", "functional", "duration and budget pruning edges",
             case_plan_constraints())
    add_case("05_func_rank_tiebreak", "functional", "rank score and tie-break ordering",
             case_rank_tiebreak())
    add_case("06_func_stats_even", "functional", "aggregate stats with even median and outliers",
             case_stats_even())
    add_case("07_func_undo_chain", "functional", "chained undo of add, update and delete",
             case_undo_chain())
    add_case("08_func_cache_invalidation", "functional", "adjacency refresh after mutations",
             case_cache_invalidation())
    add_case("09_func_normalize", "functional", "case-insensitive commands, nodes and modes",
             case_normalize())
    add_case("10_func_rank_window", "functional", "rank window sizes and mode filters",
             case_rank_window())
    add_case("11_edge_empty", "boundary", "blank and whitespace-only input",
             case_edge_empty())
    add_case("12_edge_thresholds", "boundary", "exact inclusive limits and one-past ranges",
             case_edge_thresholds())
    add_case("13_edge_zero_neg_extremes", "boundary", "zero costs and negative arguments",
             case_edge_zero_neg())
    add_case("14_edge_single_and_ties", "boundary", "single route and exact duplicate metrics",
             case_edge_single_ties())
    add_case("15_cf_early_exits", "control_flow", "quit terminates stream and blank lines skip",
             case_cf_early_exits())
    add_case("16_cf_loop_continue_break", "control_flow", "invalid injections inside add loops",
             case_cf_loop())
    add_case("17_err_syntax_args", "error_handling", "arity and numeric syntax failures then recovery",
             case_err_syntax())
    add_case("18_err_domain_recovery", "error_handling", "duplicate, mode, range and missing-id recovery",
             case_err_domain())
    add_case("19_stress_scale", "stress", "620 command scale run with graph search",
             case_stress_scale(rng))
    add_case("20_stress_adversarial_churn", "stress", "interleaved mutation, undo and query churn",
             case_stress_churn(rng))
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump({
            "schema_version": "2.0",
            "task_id": "p437_transportation_planner",
            "default_timeout_ms": 2000,
            "float_tol": None,
            "cases": MANIFEST,
        }, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(MANIFEST))


if __name__ == "__main__":
    main()
