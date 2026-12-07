"""Deterministic generator for the p251 travel-planner semantic suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)


def leg(lid, src, dst, mode="BUS", dist=100, cost=1000, mins=60, traffic=0):
    return "ADD %s %s %s %s %d %d %d %d" % (
        lid, src, dst, mode, dist, cost, mins, traffic
    )


def emit(cases, cid, tag, desc, lines):
    text = "\n".join(lines) + "\n"
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def build_shape_cases(cases):
    emit(cases, "01_smoke_basic", "smoke", "add two legs, plan, stats", [
        leg("L1", "A", "B", "BUS", 100, 500, 60, 0),
        leg("L2", "B", "C", "TRAIN", 200, 1500, 120, 500),
        "PLAN A C 5000 FAST",
        "STATS",
        "QUIT",
    ])
    emit(cases, "02_smoke_workflow", "smoke", "crud, list, rank, undo", [
        leg("L1", "A", "B", "WALK", 8, 0, 45, 0),
        leg("L2", "B", "C", "FLY", 400, 9000, 70, 1000),
        "LIST MODE WALK",
        "PLAN A C 20000 BAL",
        "RANK A C 20000 BAL 5",
        "UPD L1 COST 250",
        "UNDO",
        "STATS",
    ])
    emit(cases, "03_func_add_update_list", "functional", "every updatable field and filtered listing", [
        leg("L01", "A", "B", "BUS", 120, 800, 90, 500),
        "UPD L01 DIST 150",
        "UPD L01 MODE TRAIN",
        "LIST MODE TRAIN",
        "UPD L01 TRAFFIC 10000",
        "LIST FROM A",
        "UPD L01 COST 0",
        "LIST TO B",
        "STATS",
    ])
    emit(cases, "04_func_direct_plan", "functional", "direct legs under three preferences", [
        leg("D1", "A", "Z", "FLY", 900, 9000, 60, 0),
        leg("D2", "A", "Z", "BUS", 900, 2000, 600, 0),
        "PLAN A Z 100000 FAST",
        "PLAN A Z 100000 CHEAP",
        "PLAN A Z 100000 BAL",
        "RANK A Z 100000 BAL 5",
        "PLAN A Z 5000 BAL",
        "PLAN A Z 100 BAL",
        "STATS",
    ])
    emit(cases, "05_func_transfer_plan", "functional", "one-transfer itineraries across hubs", [
        leg("H1", "A", "H", "BUS", 120, 700, 80, 0),
        leg("H2", "A", "H2", "TRAIN", 120, 900, 70, 0),
        leg("H3", "H", "Z", "BUS", 80, 600, 50, 0),
        leg("H4", "H2", "Z", "WALK", 20, 0, 200, 0),
        "PLAN A Z 100000 FAST",
        "PLAN A Z 100000 CHEAP",
        "PLAN A Z 100000 BAL",
        "RANK A Z 100000 BAL 5",
        "LIST FROM A",
    ])
    emit(cases, "06_func_rank_ties", "functional", "parallel equal legs exercise stable tie order", [
        leg("P1", "A", "Z", "BUS", 200, 3000, 100, 0),
        leg("P2", "A", "Z", "BUS", 200, 3000, 100, 0),
        leg("P3", "A", "Z", "BUS", 200, 3000, 100, 0),
        leg("P4", "A", "Z", "TRAIN", 200, 3000, 100, 0),
        "RANK A Z 100000 FAST 3",
        "RANK A Z 100000 BAL 10",
        "RANK A Z 100000 CHEAP 2",
    ])
    emit(cases, "07_func_budget_filter", "functional", "budget cuts candidates at both hops", [
        leg("B1", "A", "H", "BUS", 100, 400, 60, 0),
        leg("B2", "H", "Z", "BUS", 100, 500, 60, 0),
        leg("B3", "A", "Z", "TRAIN", 250, 1500, 90, 0),
        "PLAN A Z 800 FAST",
        "PLAN A Z 900 CHEAP",
        "PLAN A Z 1500 BAL",
        "PLAN A Z 1499 BAL",
        "RANK A Z 100000 CHEAP 4",
    ])
    emit(cases, "08_func_undo_chain", "functional", "nested update and delete rollbacks", [
        leg("U1", "A", "B", "BUS", 40, 300, 30, 0),
        "UPD U1 MINS 45",
        "UPD U1 MINS 50",
        "UPD U1 COST 275",
        "UNDO",
        "UNDO",
        "UNDO",
        "UPD U1 DIST 60",
        "UNDO",
        "LIST",
        "STATS",
    ])
    emit(cases, "09_func_delete_restore", "functional", "delete then plan then restore", [
        leg("G1", "A", "B", "WALK", 3, 0, 25, 0),
        leg("G2", "B", "C", "BUS", 30, 250, 40, 0),
        leg("G3", "A", "C", "TRAIN", 35, 900, 35, 0),
        "PLAN A C 5000 FAST",
        "DEL G3",
        "PLAN A C 5000 FAST",
        "DEL G2",
        "PLAN A C 5000 FAST",
        "UNDO",
        "PLAN A C 5000 FAST",
        "UNDO",
        "LIST",
    ])
    emit(cases, "10_func_stats_median", "functional", "odd and even cost medians plus mode counts", [
        leg("S1", "A", "B", "WALK", 5, 500, 40, 0),
        leg("S2", "B", "C", "BUS", 50, 1500, 60, 250),
        leg("S3", "C", "D", "FLY", 400, 2500, 80, 1000),
        "STATS",
        leg("S4", "D", "E", "WALK", 4, 100, 20, 0),
        "STATS",
        "LIST MODE BUS",
    ])
    emit(cases, "11_edge_empty", "boundary", "blank and whitespace-only input", [
        "",
        "   ",
        "QUIT",
    ])
    emit(cases, "12_edge_thresholds", "boundary", "min and max values plus just-outside rejects", [
        leg("T1", "A", "B", "WALK", 1, 0, 1, 0),
        leg("T2", "A", "C", "BUS", 100000, 60000000, 1000000, 10000),
        leg("T3", "C", "D", "TRAIN", 99999, 30000000, 999999, 9999),
        "UPD T1 DIST 100001",
        "UPD T1 TRAFFIC 10001",
        "UPD T2 MINS 0",
        "UPD T3 COST -1",
        "PLAN A C 100000000 FAST",
        "RANK A C 100000000 BAL 3",
        "PLAN A D 100000000 CHEAP",
        "PLAN A D 100000000000 CHEAP",
        "STATS",
    ])
    emit(cases, "13_edge_zero_neg_extremes", "boundary", "zero cost and max traffic", [
        leg("Z1", "A", "B", "WALK", 1, 0, 1, 10000),
        leg("Z2", "B", "C", "BUS", 100000, 0, 1000000, 0),
        "UPD Z1 DIST 0",
        "UPD Z1 COST -5",
        "ADD Z3 A B FLY 1 0 1 -1",
        "PLAN A B 0 FAST",
        "RANK A B 0 CHEAP 3",
        "PLAN A C 0 CHEAP",
        "STATS",
    ])
    emit(cases, "14_edge_single_and_ties", "boundary", "single leg, updates and identical twins", [
        leg("S1", "A", "B", "BUS", 10, 100, 10, 0),
        "PLAN A B 1000 FAST",
        "RANK A B 1000 BAL 5",
        "UPD S1 MINS 20",
        "LIST",
        "PLAN A B 1000 CHEAP",
        "UNDO",
        "STATS",
        leg("S2", "A", "B", "BUS", 10, 100, 10, 0),
        "RANK A B 1000 FAST 2",
    ])
    emit(cases, "15_cf_early_exits", "control_flow", "guard clauses before any work", [
        "STATS",
        "PLAN X Y 1000 FAST",
        "FOO BAR",
        "PLAN A",
        "ADD A B",
        "LIST FROM",
        "UPD",
        "DEL",
        "ADD Q1 A B BUS 10 10 10 0",
        "PLAN A B 1000 FAST",
        "STATS",
    ])
    emit(cases, "16_cf_loop_continue_break", "control_flow", "filter continues and QUIT break", [
        leg("C1", "A", "B", "WALK", 5, 0, 30, 0),
        leg("C2", "A", "B", "BUS", 5, 200, 20, 1000),
        leg("C3", "B", "C", "FLY", 100, 5000, 30, 0),
        leg("C4", "A", "C", "TRAIN", 150, 3000, 90, 2000),
        "LIST MODE WALK",
        "LIST MODE FLY",
        "LIST FROM A",
        "PLAN A C 4000 FAST",
        "PLAN A C 6000 CHEAP",
        "RANK A C 6000 BAL 5",
        "QUIT",
        "STATS",
    ])
    emit(cases, "17_err_syntax_args", "error_handling", "arity, token and domain syntax errors", [
        leg("E1", "A", "B", "BUS", 10, 100, 10, 0),
        "ADD E1 A B",
        "ADD E2 A B PLANE 10 100 10 0",
        "ADD E3 A B BUS 10x 100 10 0",
        "ADD E4 A-B B BUS 10 100 10 0",
        "ADD E5 A B BUS 10 100 10 0 extra",
        "UPD E1 SPEED 20",
        "UPD E1 DIST 0",
        "LIST MODE bus",
        "PLAN A B fast 100",
        "PLAN A B 100",
        "RANK A B 100 FAST 0",
        "DEL",
        "STATS",
    ])
    emit(cases, "18_err_domain_recovery", "error_handling", "duplicate, missing, no-route then recovery", [
        leg("X1", "A", "B", "BUS", 100, 1000, 60, 0),
        leg("X1", "A", "B", "BUS", 100, 1000, 60, 0),
        "UPD NOPE DIST 5",
        "DEL NOPE",
        leg("X2", "B", "C", "TRAIN", 100, 2000, 90, 0),
        "PLAN A C 100 FAST",
        "UNDO",
        "PLAN A C 5000 FAST",
        "UNDO",
        "UNDO",
        leg("R1", "A", "C", "BUS", 10, 500, 30, 0),
        "PLAN A C 1000 BAL",
        "STATS",
    ])


def stress_scale():
    lines = []
    nodes = ["N%d" % i for i in range(20)]
    modes = ["WALK", "BUS", "TRAIN", "FLY"]
    ids = []
    for i in range(220):
        lid = "R%03d" % i
        src = RNG.choice(nodes)
        dst = RNG.choice(nodes)
        while dst == src:
            dst = RNG.choice(nodes)
        lines.append(leg(
            lid, src, dst, RNG.choice(modes),
            RNG.randint(1, 900), RNG.randint(0, 9000), RNG.randint(1, 900),
            RNG.choice([0, 250, 500, 1000, 2500, 10000]),
        ))
        ids.append(lid)
    fields = ["MODE", "DIST", "COST", "MINS", "TRAFFIC"]
    for i in range(150):
        lid = RNG.choice(ids)
        field = RNG.choice(fields)
        if i % 37 == 0:
            value = "999999999999"
        elif field == "MODE":
            value = RNG.choice(modes)
        elif field == "DIST":
            value = RNG.randint(1, 100000)
        elif field == "COST":
            value = RNG.randint(0, 1000000)
        elif field == "MINS":
            value = RNG.randint(1, 100000)
        else:
            value = RNG.randint(0, 10000)
        lines.append("UPD %s %s %s" % (lid, field, value))
    for i in range(40):
        lines.append("DEL " + RNG.choice(ids))
    for i in range(40):
        lines.append("UNDO")
    budgets = [0, 250, 2000, 5000, 25000, 100000000]
    prefs = ["FAST", "CHEAP", "BAL"]
    for i in range(60):
        src = RNG.choice(nodes)
        dst = RNG.choice(nodes)
        while dst == src:
            dst = RNG.choice(nodes)
        lines.append("PLAN %s %s %d %s" % (src, dst, RNG.choice(budgets), RNG.choice(prefs)))
    for i in range(20):
        src = RNG.choice(nodes)
        dst = RNG.choice(nodes)
        while dst == src:
            dst = RNG.choice(nodes)
        lines.append("RANK %s %s %d %s %d" % (
            src, dst, RNG.choice(budgets), RNG.choice(prefs), RNG.randint(1, 10)))
    for i in range(20):
        lines.append("LIST FROM " + RNG.choice(nodes))
    for i in range(20):
        lines.append("STATS")
    return lines


def stress_churn():
    lines = []
    nodes = ["K%d" % i for i in range(12)]
    modes = ["WALK", "BUS", "TRAIN", "FLY"]
    ids = []
    for i in range(80):
        lid = "C%03d" % i
        src = RNG.choice(nodes)
        dst = RNG.choice(nodes)
        while dst == src:
            dst = RNG.choice(nodes)
        lines.append(leg(
            lid, src, dst, RNG.choice(modes),
            RNG.randint(1, 500), RNG.randint(0, 5000), RNG.randint(1, 400),
            RNG.choice([0, 500, 1000, 10000]),
        ))
        ids.append(lid)
    fields = ["MODE", "DIST", "COST", "MINS", "TRAFFIC"]
    for i in range(60):
        lid = RNG.choice(ids)
        field = RNG.choice(fields)
        if field == "MODE":
            value = RNG.choice(modes)
        elif field == "DIST":
            value = RNG.randint(1, 5000)
        elif field == "COST":
            value = RNG.randint(0, 50000)
        elif field == "MINS":
            value = RNG.randint(1, 5000)
        else:
            value = RNG.randint(0, 10000)
        lines.append("UPD %s %s %s" % (lid, field, value))
    for i in range(50):
        lines.append("DEL " + RNG.choice(ids))
    for i in range(60):
        lines.append("UNDO")
    for i in range(50):
        src = RNG.choice(nodes)
        dst = RNG.choice(nodes)
        while dst == src:
            dst = RNG.choice(nodes)
        lines.append("PLAN %s %s %d %s" % (
            src, dst, RNG.choice([0, 1000, 4000, 100000]), RNG.choice(["FAST", "CHEAP", "BAL"])))
    for i in range(30):
        src = RNG.choice(nodes)
        dst = RNG.choice(nodes)
        while dst == src:
            dst = RNG.choice(nodes)
        lines.append("RANK %s %s 100000 BAL %d" % (src, dst, RNG.randint(1, 10)))
    for i in range(30):
        lines.append("LIST TO " + RNG.choice(nodes))
    for i in range(30):
        lines.append("STATS")
    for i in range(30):
        lines.append(leg(RNG.choice(ids), "K0", "K1", "BUS", 10, 100, 10, 0))
    return lines


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    cases = []
    build_shape_cases(cases)
    scale = stress_scale()
    emit(cases, "19_stress_scale", "stress", "scale sweep of %d commands" % len(scale), scale)
    churn = stress_churn()
    emit(cases, "20_stress_adversarial_churn", "stress",
         "interleaved churn of %d commands" % len(churn), churn)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p251_travel_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
