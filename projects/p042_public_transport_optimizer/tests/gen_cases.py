"""Deterministic case generator for the public transport optimizer (22 cases)."""

import json
import os
import random

TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(TESTS_DIR, "cases")
RNG = random.Random(2026)

CASES = []


def add(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines)
    if len(text) > 0:
        text += "\n"
    with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)


def stop(stop_id, zone):
    return "STOP_ADD %s %d" % (stop_id, zone)


def route(route_id, src, dst, minutes, fare, dist):
    return "ROUTE_ADD %s %s %s %d %d %d" % (route_id, src, dst, minutes, fare, dist)


def stress_scale():
    lines = []
    rng = random.Random(11)
    for index in range(60):
        stop_id = "S%02d" % index
        lines.append(stop(stop_id, rng.randint(1, 9)))
    edges = 0
    for index in range(180):
        src = "S%02d" % rng.randrange(60)
        dst = "S%02d" % rng.randrange(60)
        if src == dst:
            continue
        lines.append(route("L%03d" % edges, src, dst, rng.randint(1, 30),
                           rng.randrange(0, 250), rng.randrange(0, 40)))
        edges += 1
    route_ids = ["L%03d" % index for index in range(edges)]
    commands = 0
    while commands < 330:
        pick = rng.randrange(100)
        if pick < 40:
            src = "S%02d" % rng.randrange(60)
            lines.append("QUERY %s %d" % (src, rng.randint(0, 30)))
        elif pick < 70:
            lines.append("PLAN S%02d S%02d %s %d" % (
                rng.randrange(60), rng.randrange(60),
                rng.choice(["TIME", "FARE", "DIST"]), rng.randint(0, 4)))
        elif pick < 82:
            lines.append("RANK %d %s" % (rng.randint(1, 10),
                                         rng.choice(["OUT", "IN", "REACH"])))
        elif pick < 88:
            lines.append("STATS")
        elif pick < 96:
            lines.append("ROUTE_UPD %s %d %d %d" % (
                rng.choice(route_ids), rng.randint(1, 30),
                rng.randrange(0, 250), rng.randrange(0, 40)))
        else:
            lines.append("QUERY S%02d 0" % rng.randrange(60))
        commands += 1
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = []
    rng = random.Random(22)
    for index in range(40):
        lines.append(stop("C%02d" % index, rng.randint(1, 6)))
    known_routes = []
    counter = 0
    for index in range(90):
        src = "C%02d" % rng.randrange(40)
        dst = "C%02d" % rng.randrange(40)
        if src == dst:
            dst = "C%02d" % ((int(dst[1:]) + 1) % 40)
        route_id = "X%03d" % counter
        counter += 1
        lines.append(route(route_id, src, dst, rng.randint(1, 20),
                           rng.randrange(0, 150), rng.randrange(0, 20)))
        known_routes.append(route_id)
    op = 0
    while op < 600:
        pick = rng.randrange(100)
        src = "C%02d" % rng.randrange(40)
        dst = "C%02d" % rng.randrange(40)
        if pick < 28:
            route_id = "X%03d" % counter
            counter += 1
            if src == dst:
                dst = "C%02d" % ((int(dst[1:]) + 1) % 40)
            lines.append(route(route_id, src, dst, rng.randint(1, 20),
                               rng.randrange(0, 150), rng.randrange(0, 20)))
            known_routes.append(route_id)
        elif pick < 48:
            target = rng.choice(known_routes)
            lines.append("ROUTE_UPD %s %d %d %d" % (
                target, rng.randint(1, 20), rng.randrange(0, 150), rng.randrange(0, 20)))
        elif pick < 62:
            target = rng.choice(known_routes)
            lines.append("ROUTE_DEL " + target)
            if target in known_routes:
                known_routes.remove(target)
        elif pick < 74:
            lines.append("UNDO")
        elif pick < 86:
            lines.append("QUERY %s %d" % (src, rng.randint(0, 20)))
        elif pick < 94:
            lines.append("PLAN %s %s %s %d" % (src, dst,
                        rng.choice(["TIME", "FARE", "DIST"]), rng.randint(0, 4)))
        else:
            lines.append("STATS")
        op += 1
    lines.append("RANK 5 REACH")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("QUIT")
    return lines


def build_all():
    add("01_smoke_basic", "smoke", "Create three stops and two routes, query and plan.",
        [stop("CENTRAL", 1), stop("MARKET", 1), stop("PARK", 2),
         route("L1", "CENTRAL", "MARKET", 8, 150, 3),
         route("L2", "MARKET", "PARK", 6, 120, 2),
         "QUERY CENTRAL 10", "PLAN CENTRAL PARK TIME 4", "STATS"])

    add("02_smoke_workflow", "smoke", "Full add/update/delete/undo workflow with stats.",
        [stop("A", 1), stop("B", 2), stop("C", 3),
         route("X", "A", "B", 12, 200, 4), route("Y", "B", "C", 9, 180, 3),
         route("Z", "A", "C", 25, 300, 7), "PLAN A C FARE 3",
         "ROUTE_UPD Z 20 280 6", "PLAN A C TIME 3", "ROUTE_DEL X",
         "QUERY A 30", "UNDO", "UNDO", "STATS"])

    add("03_func_stop_crud", "functional", "Stop creation, duplicates, bad zones and undo.",
        [stop("S1", 1), stop("S1", 1), stop("S2", 100), "STOP_ADD s3 2",
         stop("S3", 2), "STATS", "UNDO", "STATS", stop("S4", 99),
         stop("S5", 0), "STATS"])

    add("04_func_route_crud", "functional", "Route add/update/delete with undo restore.",
        [stop("A", 1), stop("B", 1), stop("C", 3),
         route("R1", "A", "B", 10, 100, 2), route("R2", "B", "C", 10, 100, 2),
         route("R1", "C", "A", 5, 50, 1), "ROUTE_UPD R1 12 90 3",
         "QUERY A 20", "ROUTE_DEL R2", "PLAN A C TIME 4", "UNDO",
         "PLAN A C TIME 4", "UNDO", "QUERY A 20", "ROUTE_UPD R9 5 5 5",
         "ROUTE_DEL R9"])

    time_lines = [stop("A", 1), stop("B", 1), stop("C", 2), stop("D", 2),
                  route("T1", "A", "B", 6, 300, 2), route("T2", "B", "D", 8, 300, 2),
                  route("T3", "A", "C", 9, 100, 3), route("T4", "C", "D", 7, 100, 3),
                  route("T5", "A", "D", 20, 50, 9),
                  "PLAN A D TIME 3", "PLAN A D TIME 1", "PLAN A D TIME 2"]
    add("05_func_plan_time", "functional", "TIME criterion selects the fastest journey.", time_lines)

    fare_lines = [stop("A", 1), stop("B", 1), stop("C", 2), stop("D", 2),
                  route("F1", "A", "B", 6, 300, 2), route("F2", "B", "D", 8, 300, 2),
                  route("F3", "A", "C", 9, 100, 3), route("F4", "C", "D", 7, 100, 3),
                  route("F5", "A", "D", 20, 50, 9),
                  "PLAN A D FARE 3", "PLAN A D FARE 1"]
    add("06_func_plan_fare", "functional", "FARE criterion prefers the cheap direct edge.", fare_lines)

    dist_lines = [stop("A", 1), stop("B", 3), stop("C", 4), stop("D", 5),
                  route("D1", "A", "B", 10, 100, 10), route("D2", "B", "D", 10, 100, 10),
                  route("D3", "A", "C", 2, 100, 1), route("D4", "C", "D", 2, 100, 1),
                  route("D5", "A", "D", 30, 500, 4),
                  "PLAN A D DIST 3", "PLAN A D DIST 1"]
    add("07_func_plan_dist", "functional", "DIST criterion minimises total distance.", dist_lines)

    tie_lines = [stop("A", 1), stop("B", 1), stop("C", 1), stop("D", 1),
                 route("M2", "A", "C", 5, 100, 1), route("M1", "A", "B", 5, 100, 1),
                 route("N2", "B", "D", 5, 100, 1), route("N1", "C", "D", 5, 100, 1),
                 "PLAN A D TIME 2", "PLAN A D FARE 2",
                 route("Z1", "A", "D", 10, 200, 2), "PLAN A D TIME 2",
                 "PLAN A D TIME 1"]
    add("08_func_tiebreak", "functional", "Equal vectors break by route-id path then fewer hops.", tie_lines)

    query_lines = [stop("A", 1), stop("B", 1), stop("C", 1), stop("D", 1),
                   route("QD", "A", "D", 7, 500, 5), route("QB", "A", "B", 3, 200, 1),
                   route("QC", "A", "C", 3, 150, 1), route("QA", "A", "D", 7, 500, 5),
                   route("QZ", "A", "C", 3, 150, 1),
                   "QUERY A 7", "QUERY A 2", "QUERY A 0", "QUERY B 100"]
    add("09_func_query_filter", "functional", "Departure filtering and (minutes,fare,id) sorting.", query_lines)

    rank_lines = [stop("A", 1), stop("B", 2), stop("C", 3), stop("D", 1),
                  stop("E", 2), stop("F", 3),
                  route("R1", "A", "B", 5, 100, 1), route("R2", "A", "C", 5, 100, 1),
                  route("R3", "A", "D", 5, 100, 1), route("R4", "B", "C", 5, 100, 1),
                  route("R5", "B", "D", 5, 100, 1), route("R6", "C", "D", 5, 100, 1),
                  route("R7", "D", "E", 5, 100, 1),
                  "RANK 3 OUT", "RANK 10 IN", "RANK 2 REACH", "RANK 4 REACH",
                  "RANK 2 OUT"]
    add("10_func_rank_metrics", "functional", "OUT/IN/REACH ranking with ties and top-k.", rank_lines)

    add("11_func_undo_chain", "functional", "Seven inverse operations then history exhaustion.",
        [stop("A", 1), stop("B", 1), stop("C", 1),
         route("R1", "A", "B", 4, 100, 1), route("R2", "B", "C", 4, 100, 1),
         "ROUTE_UPD R2 6 150 2", "ROUTE_DEL R1", "STATS", "UNDO",
         "QUERY A 10", "UNDO", "QUERY B 10", "UNDO", "UNDO", "UNDO",
         "STATS", "UNDO", "UNDO", "STATS"])

    add("12_edge_empty", "boundary", "Whitespace, blank and comment lines only, then QUIT.",
        "\n   \n\t\n# only a comment\n   # indented comment\n\nQUIT\n")

    add("13_edge_thresholds", "boundary", "Exact inclusive bounds for zone, time, fare, hops.",
        [stop("Z1", 1), stop("Z99", 99), stop("ZBAD", 0), stop("ZHI", 100),
         route("R1", "Z1", "Z99", 100000, 100000, 100000),
         route("R2", "Z99", "Z1", 1, 0, 0),
         "QUERY Z1 100000", "QUERY Z1 0", "QUERY Z99 1",
         "PLAN Z1 Z99 TIME 12", "PLAN Z1 Z99 TIME 13",
         "PLAN Z99 Z1 FARE 1", "RANK 1 OUT", "STATS"])

    add("14_edge_zero_neg_extremes", "boundary", "Negative, oversized, zero and leading-zero integers.",
        [stop("A", 1), stop("B", 2), "STOP_ADD C -0",
         route("R1", "A", "B", -5, 100, 1), route("R2", "A", "B", 5, -100, 1),
         route("R3", "A", "B", 5, 100, -1), route("R4", "A", "B", 5, 100, 1),
         route("R5", "A", "B", 1234567890, 1, 1), route("R6", "A", "B", 0, 0, 0),
         "QUERY A 5", "STATS"])

    add("15_edge_single_and_ties", "boundary", "Single stop, zero-hop plan, empty ranks, id ties.",
        [stop("SOLO", 42), "PLAN SOLO SOLO TIME 0", "PLAN SOLO SOLO DIST 12",
         "RANK 5 OUT", "RANK 5 REACH", "QUERY SOLO 0", "STATS", stop("B", 42),
         route("T2", "SOLO", "B", 5, 0, 0), route("T1", "SOLO", "B", 5, 0, 0),
         "QUERY SOLO 5", "PLAN SOLO B FARE 2"])

    add("16_cf_early_exits", "control_flow", "Error guard then QUIT stops trailing commands.",
        [stop("A", 1), stop("A", 1), "QUERY A 999", "BOGUS 1 2", stop("B", 2),
         "PLAN A B TIME 1", "QUIT", stop("C", 3), "STATS"])

    cycle_lines = [stop("A", 1), stop("B", 1), stop("C", 1), stop("D", 1),
                   route("K1", "A", "B", 2, 50, 1), route("K2", "B", "C", 2, 50, 1),
                   route("K3", "C", "A", 2, 50, 1), route("K4", "C", "D", 9, 50, 1),
                   route("K5", "A", "D", 25, 400, 3),
                   "PLAN A D TIME 3", "PLAN A D TIME 12", "RANK 4 REACH",
                   "QUERY A 2", "QUERY A 25", "QUERY C 9"]
    add("17_cf_loop_continue_break", "control_flow", "Cycles, filtered continues and hop-bounded loops.",
        cycle_lines)

    add("18_cf_alternating", "control_flow", "Alternating success/error branches across state changes.",
        [stop("N1", 1), stop("N1", 1), stop("N2", 2), route("E1", "N1", "N2", 4, 10, 1),
         route("E1", "N1", "N2", 4, 10, 1), "ROUTE_UPD E1 5 20 2",
         "ROUTE_DEL E9", "PLAN N1 N9 TIME 2", "PLAN N1 N2 FARE 1",
         "UNDO", "QUERY N1 10", route("E2", "N2", "N1", 3, 15, 1),
         "RANK 1 IN", "STATS", "UNDO", "UNDO", "STATS"])

    add("19_err_syntax_args", "error_handling", "Malformed arity, ids, integers, metrics and commands.",
        ["STOP_ADD", "STOP_ADD", "STOP_ADD A", "STOP_ADD A 1 extra",
         "STOP_ADD a 1", "STOP_ADD A 1x", "STOP_ADD A -1", "STOP_ADD A 100",
         "ROUTE_ADD", "ROUTE_ADD R1 A B 5 5", "ROUTE_ADD R1 A B 5 5 5 extra",
         "ROUTE_ADD R1 A B abc 5 5", stop("A", 1), stop("B", 2),
         "PLAN A B TIME", "PLAN A B BOGUS 2", "PLAN A B time 2",
         "QUERY A", "QUERY A x", "RANK", "RANK 0 OUT", "RANK 3 XX",
         "STATS x", "UNDO x", "FOO"])

    add("20_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery traffic.",
        [stop("A", 1), stop("A", 2), stop("B", 2),
         route("R1", "A", "B", 7, 100, 2), route("R1", "B", "A", 7, 100, 2),
         route("R2", "A", "A", 5, 50, 1), route("R3", "A", "GHOST", 5, 50, 1),
         "PLAN A C TIME 2", "PLAN A B DIST 0", "PLAN A B TIME 1",
         "ROUTE_UPD R1 9 120 3", "QUERY A 10", "UNDO", "QUERY A 10",
         "ROUTE_DEL R1", "ROUTE_DEL R1", "UNDO", "UNDO",
         "PLAN A B TIME 1", "STATS"])

    add("21_stress_scale", "stress", "Sixty stops, 180 routes and 330 mixed queries/plans/ranks.",
        stress_scale())

    add("22_stress_adversarial_churn", "stress", "600 interleaved add/update/delete/undo/plan operations.",
        stress_churn())


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_all()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p042_public_transport_optimizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(TESTS_DIR, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
