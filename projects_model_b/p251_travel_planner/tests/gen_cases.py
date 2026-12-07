"""Deterministic case generator for the travel planner protocol suite."""
import io
import json
import os
import random
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
PROJECT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(PROJECT, "py", "src"))
import main as engine_main  # noqa: E402

CASES = []
MODES = ("car", "rail", "bus", "air")
STATIONS = ("AAA", "BBB", "CCC", "DDD", "EEE", "FFF", "GGG", "HHH")


def render(lines):
    """Run the Python reference engine over a command list and capture text."""
    buffer = io.StringIO()
    saved = sys.stdout
    sys.stdout = buffer
    try:
        engine_main.run(iter(lines))
    finally:
        sys.stdout = saved
    return buffer.getvalue()


def add(cid, tag, description, lines):
    CASES.append({"id": cid, "tag": tag, "desc": description, "lines": lines})


def route(rid, origin, dest, mode, distance, budget, priority=None):
    text = "ROUTE id=%s from=%s to=%s mode=%s distance=%d budget=%d" % (
        rid, origin, dest, mode, distance, budget)
    if priority is not None:
        text += " priority=%d" % priority
    return text


def build_smoke():
    add("01_smoke_basic", "smoke",
        "Minimal registration, listing and report round trip",
        [route("SM1", "AAA", "BBB", "rail", 120, 9000),
         "REPORT", "FILTER", "LEADERBOARD n=5", "EXIT"])
    add("02_smoke_workflow", "smoke",
        "End-to-end plan, update, remove and rollback workflow",
        [route("W1", "AAA", "BBB", "bus", 60, 3000, 30),
         route("W2", "AAA", "BBB", "car", 60, 3000, 70),
         "PLAN from=AAA to=BBB", "UPDATE id=W1 distance=180",
         "LEADERBOARD n=2", "REMOVE id=W2", "REPORT",
         "ROLLBACK steps=2", "REPORT", "EXIT"])


def build_functional():
    lines = []
    for index, mode in enumerate(MODES):
        lines.append(route("M%d" % index, "AAA", "BBB", mode,
                           100 + index * 37, 4000 + index * 900, 40 + index * 5))
    lines.append("PLAN from=AAA to=BBB n=4")
    lines.append("FILTER from=AAA max_cost=9000")
    lines.append("REPORT")
    add("03_func_route_matrix", "functional",
        "Every transport mode priced, timed and scored", lines)

    lines = [route("P1", "AAA", "BBB", "rail", 90, 0),
             route("P2", "AAA", "BBB", "car", 90, 0),
             route("P3", "AAA", "BBB", "bus", 70, 0),
             route("P4", "AAA", "CCC", "air", 90, 0),
             "PLAN from=AAA to=BBB n=3", "PLAN from=AAA to=CCC",
             "PLAN from=BBB to=AAA", "PLAN from=AAA to=BBB n=1"]
    add("04_func_plan_optimal", "functional",
        "Optimal pair selection, ranking and n cap", lines)

    lines = [route("F1", "AAA", "BBB", "rail", 40, 3000),
             route("F2", "AAA", "BBB", "bus", 60, 3000),
             route("F3", "BBB", "CCC", "car", 80, 3000),
             route("F4", "BBB", "CCC", "air", 200, 3000),
             "FILTER from=AAA", "FILTER to=CCC", "FILTER mode=car",
             "FILTER max_cost=2500", "FILTER min_score=500 max_time=200",
             "FILTER from=AAA to=BBB mode=bus"]
    add("05_func_filter_ranges", "functional",
        "Conjunctive filter predicates across fields", lines)

    lines = [route("U1", "AAA", "BBB", "bus", 60, 2000, 20),
             "UPDATE id=U1 from=CCC", "UPDATE id=U1 to=DDD",
             "UPDATE id=U1 mode=rail", "UPDATE id=U1 distance=95",
             "UPDATE id=U1 budget=1000", "UPDATE id=U1 priority=100",
             "UPDATE id=U1 distance=95", "REPORT", "REMOVE id=U1",
             "REPORT"]
    add("06_func_update_recompute", "functional",
        "Field merge and derived recomputation", lines)

    lines = [route("D1", "AAA", "BBB", "rail", 10, 0),
             route("D2", "AAA", "BBB", "bus", 10, 0),
             "REMOVE id=D2", "PLAN from=AAA to=BBB", "LEADERBOARD",
             "REMOVE id=D1", "PLAN from=AAA to=BBB", "FILTER"]
    add("07_func_remove_and_empty", "functional",
        "Removal drives plan and filter to empty", lines)

    lines = [route("L1", "AAA", "BBB", "air", 10, 0, 0),
             route("L2", "AAA", "BBB", "rail", 10, 0, 0),
             route("L3", "AAA", "BBB", "car", 10, 0, 0),
             route("L4", "AAA", "BBB", "bus", 10, 0, 0),
             "LEADERBOARD n=4", "LEADERBOARD n=2 mode=car",
             "LEADERBOARD from=AAA to=BBB n=3"]
    add("08_func_leaderboard_ties", "functional",
        "Equal scores resolved by cost, time, then id", lines)

    lines = [route("S1", "AAA", "BBB", "rail", 40, 5000),
             route("S2", "AAA", "CCC", "bus", 55, 5000),
             route("S3", "BBB", "CCC", "car", 95, 5000),
             route("S4", "CCC", "DDD", "air", 300, 5000),
             "REPORT", route("S5", "DDD", "EEE", "rail", 100, 5000),
             "REPORT"]
    add("09_func_report_stats", "functional",
        "Median, p90 and mode rollups over even/odd counts", lines)

    lines = [route("R1", "AAA", "BBB", "rail", 40, 0),
             route("R2", "AAA", "CCC", "bus", 50, 0),
             "UPDATE id=R1 distance=200", "UPDATE id=R2 budget=500",
             "ROLLBACK steps=1", "REPORT", "ROLLBACK steps=2",
             "PLAN from=AAA to=CCC", "ROLLBACK steps=99"]
    add("10_func_rollback_chain", "functional",
        "Multi-step rollback replay and clamping", lines)

    lines = []
    for budget in (1, 500, 2000, 20000):
        for priority in (0, 50, 100):
            lines.append(route("B%dP%d" % (budget, priority), "AAA", "BBB",
                               "rail", 120, budget, priority))
    lines.append("LEADERBOARD n=12")
    lines.append("FILTER min_score=500")
    add("21_func_score_sweep", "functional",
        "Budget and preference sweeps across the scoring model", lines)


def build_edges():
    add("11_edge_empty", "boundary",
        "Blank lines, empty catalogue queries and no history",
        ["", "   ", "REPORT", "FILTER", "LEADERBOARD", "PLAN from=AAA to=BBB",
         "ROLLBACK", "EXIT"])

    lines = [route("T0", "AAA", "BBB", "rail", 100, 0),
             route("T1", "AAA", "BBB", "rail", 100, 5650),
             route("T2", "AAA", "BBB", "rail", 100, 5649),
             route("T3", "AAA", "BBB", "rail", 100, 5651),
             "REPORT", "FILTER max_cost=5650", "FILTER max_cost=5649",
             "FILTER min_score=600"]
    add("12_edge_thresholds", "boundary",
        "Exact equality versus strict inequality on cost limits", lines)

    lines = [route("Z1", "AAA", "BBB", "car", 0, 0),
             "UPDATE id=Z1 distance=-1",
             "UPDATE id=Z1 budget=-5",
             "UPDATE id=Z1 priority=-1",
             "ROUTE id=Z2 from=AAA to=BBB mode=rail distance=20000 budget=10000000 priority=100",
             "ROUTE id=Z3 from=AAA to=AAA mode=bus distance=10 budget=10",
             "REPORT", "LEADERBOARD n=2"]
    add("13_edge_zero_neg_extremes", "boundary",
        "Zero distance, maximum bounds and negative rejection", lines)

    lines = [route("E1", "AAA", "BBB", "bus", 5, 0),
             "LEADERBOARD n=1", "PLAN from=AAA to=BBB n=1",
             route("E2", "AAA", "BBB", "bus", 5, 9999999),
             route("E3", "AAA", "BBB", "bus", 5, 9999998),
             "LEADERBOARD n=2", "FILTER min_score=0"]
    add("14_edge_single_and_ties", "boundary",
        "Single route tie-breaks and near-identical twins", lines)

    lines = [route("N1", "AAA", "BBB", "air", 20, 0),
             route("N2", "AAA", "BBB", "air", 30, 0),
             "LEADERBOARD n=1", "LEADERBOARD n=100",
             "LEADERBOARD n=0", "LEADERBOARD n=101",
             "FILTER n=2", "PLAN from=AAA to=BBB n=0"]
    add("22_edge_n_bounds", "boundary",
        "Leaderboard and plan top-K boundaries", lines)


def build_control():
    lines = [route("X1", "AAA", "BBB", "car", 30, 1000),
             "REPORT", "EXIT", route("X2", "AAA", "BBB", "air", 30, 1000),
             "REPORT"]
    add("15_cf_early_exits", "control_flow",
        "EXIT terminates the loop before later commands", lines)

    lines = []
    for index in range(6):
        if index % 2 == 0:
            lines.append(route("C%d" % index, "AAA", "BBB",
                               MODES[index % 4], 20 + index * 5, 0))
        else:
            lines.append("UPDATE id=C%d distance=%d" % (index - 1, 30 + index))
            lines.append("REPORT")
    lines.append("ROLLBACK steps=1")
    lines.append("LEADERBOARD n=3")
    lines.append("QUIT")
    lines.append("REPORT")
    add("16_cf_loop_continue_break", "control_flow",
        "Alternating guards plus QUIT short-circuit", lines)


def build_errors():
    lines = ["ROUTE", "ROUTE id=A1 from=AAA", "ROUTE id=A1 id=A1",
             "ROUTE id=A1 from=AAA to=BBB mode=ship distance=10 budget=10",
             "ROUTE id=A1 from=AAA to=BBB mode=rail distance=ten budget=10",
             "ROUTE id=A1 from=AAA to=BBB mode=rail distance=10 budget=10 extra=1",
             "BOGUS id=A1", "route id=A1 from=AAA to=BBB mode=rail distance=1 budget=1",
             "ROUTE id=A1 from=AAA to=BBB mode=rail distance=10 budget=10=",
             "REPORT"]
    add("17_err_syntax_args", "error_handling",
        "Syntax, duplicate key, unknown command and type errors", lines)

    lines = [route("G1", "AAA", "BBB", "rail", 100, 0),
             route("G1", "AAA", "BBB", "bus", 100, 0),
             "UPDATE id=NOPE distance=1", "REMOVE id=NOPE",
             "PLAN to=BBB", "PLAN from=AAA",
             "UPDATE id=G1 mode=boat", "UPDATE id=G1 distance=20001",
             "UPDATE id=G1",
             "UPDATE id=G1 distance=140", "PLAN from=AAA to=BBB",
             "ROLLBACK", "REMOVE id=G1", "ROLLBACK steps=1", "REPORT"]
    add("18_err_domain_recovery", "error_handling",
        "Domain rejections followed by successful recovery", lines)


def build_stress():
    rng = random.Random(7777)
    lines = []
    active = []
    for index in range(200):
        rid = "S%03d" % index
        origin = STATIONS[index % 8]
        dest = STATIONS[(index * 3 + 5) % 8]
        if origin == dest:
            dest = STATIONS[(index * 3 + 6) % 8]
        lines.append(route(rid, origin, dest, MODES[index % 4],
                           rng.randint(0, 2000), rng.randint(0, 30000),
                           rng.randint(0, 100)))
        active.append(rid)
        if index % 9 == 4:
            lines.append("FILTER mode=%s max_cost=%d" % (MODES[index % 4],
                                                          rng.randint(1000, 9000)))
        if index % 17 == 8:
            lines.append("ROLLBACK steps=1")
    for index in range(200):
        rid = "S%03d" % index
        kind = index % 6
        if kind == 0:
            lines.append("UPDATE id=%s distance=%d" % (rid, rng.randint(0, 2000)))
        elif kind == 1:
            lines.append("LEADERBOARD n=%d" % rng.randint(1, 20))
        elif kind == 2:
            lines.append("PLAN from=%s to=%s" % (STATIONS[index % 8],
                                                  STATIONS[(index * 3 + 5) % 8]))
        elif kind == 3:
            lines.append("FILTER max_time=%d min_score=%d" % (
                rng.randint(50, 900), rng.randint(0, 700)))
        elif kind == 4:
            lines.append("REPORT")
        else:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 3))
    for index in range(0, 200, 13):
        lines.append("REMOVE id=S%03d" % index)
    lines.append("EXIT")
    add("19_stress_scale", "stress",
        "200 registrations plus 400 mixed queries and mutations", lines)

    rng = random.Random(31337)
    lines = []
    for cycle in range(60):
        for slot in range(2):
            rid = "H%02d%02d" % (cycle, slot)
            lines.append(route(rid, STATIONS[(cycle + slot) % 8],
                               STATIONS[(cycle + slot + 2) % 8],
                               MODES[(cycle + slot) % 4],
                               rng.randint(5, 800), rng.randint(0, 20000),
                               rng.randint(0, 100)))
            lines.append("PLAN from=%s to=%s n=2" % (
                STATIONS[(cycle + slot) % 8], STATIONS[(cycle + slot + 2) % 8]))
        lines.append("UPDATE id=H%02d00 budget=%d" % (cycle, rng.randint(0, 4000)))
        lines.append("LEADERBOARD n=5")
        if cycle % 3 == 0:
            lines.append("REMOVE id=H%02d01" % cycle)
        if cycle % 5 == 0:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 4))
        if cycle % 4 == 0:
            lines.append("REPORT")
    lines.append("EXIT")
    add("20_stress_adversarial_churn", "stress",
        "Interleaved create, update, remove, rollback and query churn", lines)


def write_cases():
    cases_dir = os.path.join(HERE, "cases")
    os.makedirs(cases_dir, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p251_travel_planner",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        in_path = os.path.join(cases_dir, in_name)
        out_path = os.path.join(cases_dir, out_name)
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        rendered = render(case["lines"])
        with open(out_path, "w", encoding="utf-8") as handle:
            handle.write(rendered)
        manifest["cases"].append({
            "id": case["id"], "tag": case["tag"],
            "in_file": "cases/" + in_name, "out_file": "cases/" + out_name,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": case["desc"]})
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))
    for case in manifest["cases"]:
        with open(os.path.join(cases_dir, case["id"] + ".out"), encoding="utf-8") as handle:
            body = handle.read()
        print("  %-34s %5d lines" % (case["id"], body.count("\n")))


if __name__ == "__main__":
    build_smoke()
    build_functional()
    build_edges()
    build_control()
    build_errors()
    build_stress()
    write_cases()
