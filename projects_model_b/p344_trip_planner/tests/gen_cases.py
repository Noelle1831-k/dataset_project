#!/usr/bin/env python3
"""Generate deterministic Model-B test inputs and the case manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MODES = ["CAR", "BUS", "TRAIN", "BIKE", "WALK", "FERRY"]


def register(rid, origin, dest, km, minutes, cost, mode, transfers):
    return f"REGISTER {rid} {origin} {dest} {km} {minutes} {cost} {mode} {transfers}"


def func_lifecycle():
    return [
        register("R1", "HUB", "PORT", 40, 35, 2200, "BUS", 1),
        register("R2", "HUB", "PORT", 32, 28, 4100, "CAR", 0),
        register("R3", "PORT", "HUB", 30, 40, 1500, "BIKE", 0),
        "FILTER origin=HUB destination=PORT sort=time limit=2",
        "UPDATE R2 cost=1800 transfers=1",
        "FILTER max_cost=2000 sort=score",
        "REMOVE R3",
        "REPORT",
    ]


def func_sorting():
    return [
        register("T1", "A", "B", 50, 40, 2000, "BUS", 1),
        register("T2", "A", "B", 50, 40, 2000, "TRAIN", 2),
        register("T3", "A", "B", 50, 40, 2000, "BUS", 0),
        "FILTER sort=score limit=3",
        "FILTER sort=id limit=3",
        "FILTER sort=distance limit=3",
        "FILTER sort=cost limit=3",
    ]


def func_filter_ranges():
    return [
        register("F1", "X", "Y", 12, 15, 700, "WALK", 0),
        register("F2", "X", "Z", 120, 95, 9000, "FERRY", 2),
        register("F3", "Q", "Y", 45, 50, 3000, "TRAIN", 3),
        "FILTER max_time=50 max_cost=3000",
        "FILTER max_time=15 min_distance=10",
        "FILTER mode=FERRY",
        "FILTER origin=X sort=distance limit=1",
        "FILTER destination=Y max_cost=999",
    ]


def func_plan():
    return [
        register("P1", "S", "D", 20, 10, 5000, "CAR", 0),
        register("P2", "S", "D", 18, 12, 100, "BIKE", 0),
        register("P3", "S", "D", 100, 22, 300, "TRAIN", 0),
        register("P4", "S", "D", 10, 8, 7000, "CAR", 1),
        "PLAN S D 5000 12",
        "PLAN S D 5000 12 1",
        "PLAN S D 5000 12 10",
        "PLAN S D 0 99",
        "PLAN S E 9000 99",
    ]


def func_rollback_chain():
    return [
        register("B1", "N", "M", 10, 10, 100, "WALK", 0),
        register("B2", "N", "M", 20, 20, 200, "BUS", 1),
        "UPDATE B1 cost=999",
        "REMOVE B2",
        "REPORT",
        "ROLLBACK 2",
        "FILTER sort=id",
        "ROLLBACK 2",
        "REPORT",
    ]


def func_atomic_update():
    return [
        register("A1", "L", "R", 60, 45, 4000, "CAR", 2),
        "UPDATE A1 cost=3500 transfers=1",
        "FILTER sort=id",
        "UPDATE A1 cost=12 mode=BOAT",
        "UPDATE A1 duration=0",
        "FILTER sort=id",
        "UPDATE A1 cost=3500 duration=0",
        "UPDATE A1 cost=1 cost=2",
        "REPORT",
    ]


def func_modes():
    return [
        register("M1", "U", "V", 1, 1, 0, "BIKE", 0),
        register("M2", "U", "V", 1, 1, 0, "WALK", 0),
        register("M3", "U", "V", 1, 1, 0, "CAR", 0),
        register("M4", "U", "V", 100000, 100000, 10000000, "FERRY", 20),
        register("M5", "U", "V", 100000, 100000, 10000000, "TRAIN", 20),
        "FILTER sort=score",
        "REPORT",
    ]


def func_cross_state():
    return [
        register("C1", "ELM", "OAK", 70, 55, 6000, "CAR", 1),
        register("C2", "ELM", "OAK", 65, 60, 2800, "BUS", 0),
        "PLAN ELM OAK 6000 60",
        "UPDATE C2 mode=FERRY transfers=3",
        "FILTER origin=ELM sort=score",
        "PLAN ELM OAK 6000 60",
        "REMOVE C1",
        "ROLLBACK 2",
        "REPORT",
    ]


def edge_empty():
    return ["REPORT", "FILTER", "FILTER max_cost=0 sort=id", "PLAN A B 0 1", "ROLLBACK 1"]


def edge_thresholds():
    return [
        register("E0", "A", "B", 100000, 1, 0, "CAR", 20),
        register("E1", "A", "B", 1, 100000, 10000000, "WALK", 0),
        "FILTER max_cost=0 max_time=1 min_distance=100000",
        "FILTER max_cost=1",
        "FILTER max_time=99999",
        "PLAN A B 0 1",
        "PLAN A B 0 2",
        "UPDATE E0 transfers=21",
        "UPDATE E0 transfers=20 cost=10000000",
    ]


def edge_extremes():
    return [
        "UPDATE NO cost=1",
        "UPDATE NOPE cost=-1",
        "REGISTER N1 A B 0 1 0 CAR 0",
        "REGISTER N2 A B 1 0 0 CAR 0",
        "REGISTER N3 A B 1 1 -1 CAR 0",
        "REGISTER N4 A B 1 1 0 CAR 21",
        register("Z1", "A", "B", 100000, 100000, 10000000, "FERRY", 20),
        "FILTER sort=score",
        "REPORT",
    ]


def edge_ties():
    return [
        register("S3", "A", "B", 9, 9, 900, "BUS", 0),
        register("S1", "A", "B", 9, 9, 900, "BUS", 0),
        register("S2", "A", "B", 9, 9, 900, "BUS", 0),
        register("S4", "A", "C", 7, 7, 700, "WALK", 0),
        "FILTER origin=A sort=score limit=10",
        "FILTER sort=id limit=2",
        "PLAN A B 900 9 10",
        "REPORT",
    ]


def control_exits():
    return [
        register("X1", "A", "B", 5, 5, 100, "BIKE", 0),
        "FILTER limit=1",
        "EXIT",
        register("BAD", "A", "B", 1, 1, 1, "CAR", 0),
        "REPORT",
    ]


def control_loops():
    return [
        "",
        register("L1", "A", "B", 1, 1, 0, "BIKE", 0),
        "",
        register("L2", "A", "B", 2, 2, 10, "WALK", 0),
        "FILTER sort=cost limit=1",
        "FILTER sort=time limit=1",
        "FILTER max_cost=0",
        "FILTER min_distance=2",
        "REPORT",
        "QUIT",
        "REMOVE L1",
    ]


def err_syntax():
    return [
        "BOGUS",
        "REGISTER",
        "REGISTER O1 A B 1 1 1 BOAT 0",
        "REGISTER O2 A B one 1 1 CAR 0",
        "REGISTER O3 A B 1 1 1 CAR zero",
        "FILTER nope=1",
        "FILTER limit=0",
        "FILTER sort=banana",
        "PLAN A B 10",
        "REGISTER OK1 A B 1 1 1 CAR 0",
        "FILTER sort=id",
        "REPORT",
    ]


def err_domain():
    return [
        register("D1", "A", "B", 10, 10, 100, "CAR", 0),
        register("D1", "A", "B", 20, 20, 200, "BUS", 0),
        "UPDATE D2 cost=1",
        "REMOVE D2",
        "ROLLBACK 99",
        "UPDATE D1 mode=PLANE",
        "UPDATE D1 transfers=-1",
        "FILTER sort=id",
        "ROLLBACK 1",
        "REMOVE D1",
        "ROLLBACK 1",
        "REPORT",
        "ROLLBACK 0",
    ]


def stress_scale():
    lines = []
    for i in range(160):
        rid = f"K{i:03d}"
        origin = f"O{i % 12}"
        dest = f"D{(i + 3) % 12}"
        km = 5 + (i * 37) % 995
        minutes = 3 + (i * 19) % 180
        cost = (i * 71) % 12000
        lines.append(register(rid, origin, dest, km, minutes, cost,
                              MODES[i % len(MODES)], i % 4))
    for i in range(160):
        rid = f"K{i:03d}"
        minutes = 2 + (i * 11) % 210
        cost = (i * 53) % 15000
        lines.append(f"UPDATE {rid} duration={minutes} cost={cost}")
    for i in range(120):
        origin = f"O{i % 12}"
        dest = f"D{(i + 3) % 12}"
        lines.append(f"PLAN {origin} {dest} {(i * 101) % 15000} "
                     f"{5 + (i * 13) % 220} {1 + i % 4}")
    for i in range(150):
        mode = MODES[i % len(MODES)]
        lines.append(f"FILTER mode={mode} max_cost={(i * 97) % 16000} "
                     f"sort={('score', 'time', 'cost', 'id')[i % 4]} limit={1 + i % 8}")
    for i in range(30):
        lines.append(f"REMOVE K{(i * 7) % 160:03d}")
    for i in range(30):
        lines.append(f"ROLLBACK {1 + i % 4}")
    lines.extend(["REPORT", "REPORT", "FILTER sort=id limit=10"])
    return lines


def stress_churn():
    lines = []
    for i in range(18):
        lines.append(register(f"C{i:02d}", "HUB", "CITY", 10 + i, 5 + i,
                              100 + i * 10, MODES[i % len(MODES)], i % 3))
    for cycle in range(46):
        rid = f"C{cycle % 18:02d}"
        if cycle % 4 == 0:
            lines.append(register(f"N{cycle:02d}", "HUB", "CITY", 30 + cycle,
                                  20 + cycle % 40, 500 + cycle,
                                  MODES[(cycle + 2) % len(MODES)], cycle % 3))
        if cycle % 4 == 1:
            lines.append(f"UPDATE {rid} cost={100 + cycle * 17} "
                         f"transfers={cycle % 4}")
        if cycle % 4 == 2:
            lines.append(f"REMOVE {rid}")
        if cycle % 4 == 3:
            lines.append(f"ROLLBACK {1 + cycle % 3}")
        lines.append(f"PLAN HUB CITY {500 + cycle * 20} {5 + cycle} 3")
        lines.append(f"FILTER origin=HUB sort={('score', 'cost')[cycle % 2]} limit=4")
        lines.append(f"REPORT")
    lines.extend(["FILTER sort=id limit=50", "REPORT"])
    return lines


SPECS = [
    ("01_smoke_basic", "smoke", "Single route registration, inspection, and report.",
     lambda: [register("S1", "A", "B", 10, 12, 500, "BUS", 0),
              "FILTER sort=id", "REPORT", "REMOVE S1", "REPORT"]),
    ("02_smoke_workflow", "smoke", "Create, update, rank, and remove in one session.",
     lambda: [register("W1", "A", "B", 20, 15, 1000, "TRAIN", 0),
              register("W2", "A", "B", 25, 18, 300, "BUS", 1),
              "UPDATE W1 cost=800", "PLAN A B 1000 20", "REMOVE W2", "REPORT"]),
    ("03_func_lifecycle", "functional", "CRUD lifecycle with cross-command state.", func_lifecycle),
    ("04_func_sorting_ties", "functional", "All four deterministic sort modes.", func_sorting),
    ("05_func_filter_ranges", "functional", "Combined predicate range filtering.", func_filter_ranges),
    ("06_func_plan_ranking", "functional", "Plan feasibility, scoring, and limits.", func_plan),
    ("07_func_rollback_chain", "functional", "Chained reverse replay of mutations.", func_rollback_chain),
    ("08_func_update_atomic", "functional", "Atomic update validation and recovery.", func_atomic_update),
    ("09_func_mode_costs", "functional", "Mode penalties and score clamping.", func_modes),
    ("10_func_cross_state", "functional", "Filters and plans react to updates.", func_cross_state),
    ("11_edge_empty", "boundary", "Empty registry and exhausted history paths.", edge_empty),
    ("12_edge_thresholds", "boundary", "Exact inclusive threshold sweeps.", edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and maximum bounds.", edge_extremes),
    ("14_edge_single_and_ties", "boundary", "Single-origin ties and even median.", edge_ties),
    ("15_cf_early_exits", "control_flow", "Early exit ignores trailing commands.", control_exits),
    ("16_cf_loop_continue", "control_flow", "Blank-line skipping and guarded loops.", control_loops),
    ("17_err_syntax_args", "error_handling", "Malformed syntax followed by recovery.", err_syntax),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid work.", err_domain),
    ("19_stress_scale", "stress", "600+ deterministic commands across a large registry.", stress_scale),
    ("20_stress_churn", "stress", "Adversarial create/update/remove/rollback churn.", stress_churn),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p344_trip_planner",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case_id, tag, description, builder in SPECS:
        text = "\n".join(builder()) + "\n"
        input_name = f"{case_id}.in"
        (CASES / input_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id, "tag": tag, "in_file": f"cases/{input_name}",
            "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
