"""Deterministic case generator for p224_travel_companion (Model-B)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p224_travel_companion"
RNG = random.Random(7777)

NAMES = ["Ada", "Bo", "Cy", "Dee", "Eli", "Fay", "Gus", "Hana", "Ivo", "Jun"]
ROUTES = ["R1", "R2", "R7", "ALPHA", "BETA", "COAST"]


def payload(lines):
    """Join command lines into a single stdin document."""
    body = "\n".join(lines)
    if not body.endswith("\n"):
        body += "\n"
    return body


def trip_line(tid, name, route, dist, mins, budget):
    """Canonical REGISTER line."""
    return "REGISTER id=%d name=%s route=%s dist=%d mins=%d budget=%d" % (
        tid, name, route, dist, mins, budget,
    )


def random_dist():
    """Deterministic distance sample."""
    return RNG.choice([1, 5, 12, 40, 80, 120, 200, 310, 500])


def random_mins():
    """Deterministic duration sample."""
    return RNG.choice([0, 5, 15, 30, 45, 90, 150, 240])


def random_budget():
    """Deterministic budget sample."""
    return RNG.choice([0, 250, 900, 1200, 3000, 4500, 9900, 20000])


def case_smoke_basic():
    """Two registers, one report, one inspect and a leaderboard."""
    return [
        trip_line(1, "Ada", "R1", 120, 90, 4500),
        trip_line(2, "Bo", "R2", 300, 240, 9900),
        "REPORT",
        "INSPECT id=1",
        "LEADERBOARD",
        "EXIT",
    ]


def case_smoke_workflow():
    """Register, update, filter, rank, rollback and re-inspect."""
    return [
        trip_line(10, "Cy", "ALPHA", 40, 30, 1200),
        "UPDATE id=10 mins=25 budget=1000",
        "FILTER route=ALPHA",
        "LEADERBOARD k=2",
        "ROLLBACK steps=1",
        "INSPECT id=10",
        "REPORT",
        "EXIT",
    ]


def case_func_register_update():
    """Every updatable scalar field is exercised once."""
    lines = [
        trip_line(3, "Dee", "BETA", 60, 40, 1500),
        trip_line(4, "Eli", "BETA", 60, 40, 1500),
        trip_line(5, "Fay", "COAST", 200, 100, 4000),
        "UPDATE id=3 dist=90",
        "UPDATE id=3 mins=55",
        "UPDATE id=3 budget=2100",
        "UPDATE id=4 route=R7",
        "UPDATE id=5 status=PAUSED",
        "UPDATE id=5 status=ACTIVE",
        "FILTER order=desc",
        "REPORT",
        "EXIT",
    ]
    return lines


def case_func_remove_rollback():
    """Removal followed by an inverse replay restores the record."""
    return [
        trip_line(1, "Ada", "R1", 30, 20, 700),
        trip_line(2, "Bo", "R1", 60, 35, 900),
        trip_line(3, "Cy", "R2", 90, 50, 1100),
        "REMOVE id=2",
        "FILTER",
        "ROLLBACK",
        "FILTER",
        "INSPECT id=2",
        "REPORT",
        "EXIT",
    ]


def case_func_filter_predicates():
    """Optional predicates combine with route, status and score bounds."""
    lines = [
        trip_line(7, "Ada", "ALPHA", 55, 30, 2000),
        trip_line(8, "Bo", "ALPHA", 55, 45, 2000),
        trip_line(9, "Cy", "BETA", 55, 30, 2000),
        trip_line(11, "Dee", "BETA", 210, 60, 800),
        trip_line(12, "Eli", "COAST", 5, 90, 15000),
        "FILTER route=ALPHA",
        "FILTER min=600",
        "FILTER max=999",
        "FILTER status=ACTIVE order=desc",
        "FILTER route=COAST min=0 max=10000",
        "FILTER route=ZETA",
        "EXIT",
    ]
    return lines


def case_func_leaderboard_ties():
    """Identical scores fall back to distance then ascending id."""
    return [
        trip_line(20, "Ada", "R1", 100, 30, 1000),
        trip_line(21, "Bo", "R1", 100, 30, 1000),
        trip_line(22, "Cy", "R2", 100, 30, 1000),
        trip_line(23, "Dee", "R2", 200, 60, 1000),
        trip_line(24, "Eli", "R7", 50, 30, 6000),
        "LEADERBOARD k=5",
        "LEADERBOARD k=3 route=R1",
        "LEADERBOARD k=2 route=R1 status=ACTIVE",
        "LEADERBOARD k=0",
        "LEADERBOARD k=9",
        "EXIT",
    ]


def case_func_report_stats():
    """Report rollup across odd and even score cardinalities."""
    lines = [
        trip_line(31, "Ada", "R1", 40, 20, 900),
        trip_line(32, "Bo", "R1", 80, 40, 900),
        trip_line(33, "Cy", "R2", 160, 60, 900),
        trip_line(34, "Dee", "R2", 320, 80, 900),
        trip_line(35, "Eli", "R7", 640, 100, 900),
        "UPDATE id=35 status=CLOSED",
        "REPORT",
        "EXIT",
    ]
    return lines


def case_func_inspect_depth():
    """Journal depth grows with every accepted mutation."""
    return [
        trip_line(40, "Ada", "R1", 10, 10, 100),
        "INSPECT id=40",
        "UPDATE id=40 dist=20",
        "INSPECT id=40",
        "REGISTER id=41 name=Bo route=R2 dist=30 mins=20 budget=200",
        "INSPECT id=41",
        "REMOVE id=41",
        "INSPECT id=40",
        "EXIT",
    ]


def case_func_rollback_chain():
    """Long inverse replay plus an over-deep rollback request."""
    return [
        trip_line(50, "Ada", "R1", 10, 5, 100),
        "UPDATE id=50 dist=20",
        "UPDATE id=50 dist=30",
        "UPDATE id=50 mins=15",
        trip_line(51, "Bo", "R2", 40, 25, 400),
        "REMOVE id=50",
        "ROLLBACK steps=3",
        "INSPECT id=50",
        "ROLLBACK steps=50",
        "FILTER",
        "REPORT",
        "EXIT",
    ]


def case_func_status_lifecycle():
    """Closed records reject further mutation and removal."""
    lines = [
        trip_line(60, "Ada", "ALPHA", 70, 40, 1800),
        "UPDATE id=60 status=PAUSED",
        "UPDATE id=60 status=ACTIVE",
        "UPDATE id=60 status=CLOSED",
        "UPDATE id=60 dist=99",
        "REMOVE id=60",
        "UPDATE id=60 status=ACTIVE",
        "FILTER status=CLOSED",
        "REPORT",
        "EXIT",
    ]
    return lines


def case_edge_empty():
    """Empty registry keeps every aggregate at zero."""
    return [
        "REPORT",
        "FILTER",
        "LEADERBOARD",
        "ROLLBACK steps=0",
        "ROLLBACK steps=4",
        "INSPECT id=1",
        "EXIT",
    ]


def case_edge_thresholds():
    """Exact equality sweeps on score bounds and rank cut-offs."""
    lines = [
        trip_line(70, "Ada", "R1", 100, 100, 1000),
        trip_line(71, "Bo", "R1", 10, 100, 1000),
        trip_line(72, "Cy", "R1", 1000, 100, 1000),
        trip_line(73, "Dee", "R1", 100, 100, 0),
        "FILTER min=0 max=0",
        "FILTER min=10000 max=10000",
        "FILTER min=1 max=1",
        "FILTER min=4999 max=5001",
        "FILTER min=6001 max=4999",
        "LEADERBOARD k=1",
        "LEADERBOARD k=4",
        "EXIT",
    ]
    return lines


def case_edge_zero_neg_extremes():
    """Zero budgets, zero durations and out-of-range numbers."""
    return [
        "REGISTER id=1 name=Ada route=R1 dist=1 mins=0 budget=0",
        "REGISTER id=2 name=Bo route=R1 dist=1000000000 mins=1000000000 budget=0",
        "REGISTER id=3 name=Cy route=R1 dist=0 mins=10 budget=100",
        "REGISTER id=0 name=Dee route=R1 dist=10 mins=10 budget=10",
        "REGISTER id=4 name=Eli route=R1 dist=10 mins=-1 budget=10",
        "REGISTER id=5 name=Fay route=R1 dist=10 mins=10 budget=-5",
        "REGISTER id=6 name=Gus route=R1 dist=10 mins=10 budget=1000000000001",
        "REPORT",
        "FILTER",
        "EXIT",
    ]


def case_edge_single_and_ties():
    """A one-record registry plus a three-way tie."""
    return [
        "LEADERBOARD",
        "REPORT",
        "REGISTER id=80 name=Ada route=R1 dist=25 mins=25 budget=250",
        "REPORT",
        "LEADERBOARD k=1",
        trip_line(81, "Bo", "R1", 25, 25, 250),
        trip_line(82, "Cy", "R1", 25, 25, 250),
        "LEADERBOARD k=3",
        "FILTER order=desc",
        "EXIT",
    ]


def case_cf_early_exits():
    """Blank lines are ignored and EXIT swallows trailing garbage."""
    return [
        "",
        trip_line(90, "Ada", "R1", 30, 20, 300),
        "",
        "REPORT",
        "EXIT",
        "REGISTER id=91 name=Bo route=R2 dist=40 mins=30 budget=400",
        "REPORT",
    ]


def case_cf_loop_continue_break():
    """Dense churn forces continued and broken guard paths."""
    lines = []
    for index in range(1, 31):
        lines.append(trip_line(index, NAMES[index % 5], ROUTES[index % 3],
                              random_dist(), random_mins(), random_budget()))
    for index in range(1, 31, 3):
        lines.append("UPDATE id=%d mins=%d" % (index, random_mins()))
        lines.append("INSPECT id=%d" % index)
    for index in range(2, 31, 5):
        lines.append("REMOVE id=%d" % index)
    lines.append("ROllback steps=4")
    lines.append("FILTER min=100 max=9000 order=desc")
    lines.append("LEADERBOARD k=6")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_err_syntax_args():
    """Malformed tokens followed by a valid recovery block."""
    return [
        "REGISTER",
        "REGISTER id=abc name=Ada route=R1 dist=1 mins=1 budget=1",
        "REGISTER id=1 name=Ada route=R1 dist=1 mins=1 budget=1 extra",
        "REGISTER id=1 id=2 name=Ada route=R1 dist=1 mins=1 budget=1",
        "REGISTER id=1 name=Ada route=R1 dist=1 mins=1",
        "UPDATE id=1",
        "UPDATE id=1 status=BOGUS",
        "BADCMD id=1",
        trip_line(1, "Ada", "R1", 30, 20, 300),
        "UPDATE id=1 mins=25",
        "REPORT",
        "EXIT",
    ]


def case_err_domain_recovery():
    """Domain rejections each followed by a working recovery command."""
    return [
        "REGISTER id=1 name=Ada route=R1 dist=30 mins=20 budget=300",
        "REGISTER id=1 name=Bo route=R2 dist=40 mins=30 budget=400",
        "REGISTER id=2 name=Bo route=R2 dist=0 mins=30 budget=400",
        "REGISTER id=2 name=Bo route=R2 dist=40 mins=30 budget=400",
        "UPDATE id=99 dist=10",
        "UPDATE id=2 dist=0",
        trip_line(3, "Cy", "R2", 50, 40, 500),
        "UPDATE id=3 status=CLOSED",
        "REMOVE id=3",
        "UPDATE id=3 mins=99",
        "UPDate id=2 budget=900",
        "ROLLBACK steps=2",
        "FILTER",
        "EXIT",
    ]


def case_stress_scale():
    """Six hundred interleaved commands across the full command table."""
    rng = random.Random(4242)
    lines = []
    for step in range(600):
        pick = rng.randint(0, 99)
        tid = rng.randint(1, 90)
        if pick < 34:
            lines.append(trip_line(
                tid, NAMES[rng.randint(0, 9)], ROUTES[rng.randint(0, 5)],
                rng.choice([1, 7, 25, 60, 120, 240, 480]),
                rng.choice([0, 10, 25, 45, 90, 180]),
                rng.choice([0, 300, 900, 2400, 7200, 15000]),
            ))
        elif pick < 52:
            key = rng.choice(["dist", "mins", "budget"])
            lines.append("UPDATE id=%d %s=%d" % (tid, key, rng.choice([1, 15, 40, 110, 900])))
        elif pick < 62:
            lines.append("REMOVE id=%d" % tid)
        elif pick < 70:
            lines.append("ROLLBACK steps=%d" % rng.randint(0, 3))
        elif pick < 82:
            lo = rng.choice([0, 300, 1200, 5000])
            lines.append("FILTER min=%d max=%d order=%s" % (
                lo, lo + rng.choice([200, 1500, 4000]), rng.choice(["asc", "desc"])))
        elif pick < 90:
            lines.append("LEADERBOARD k=%d route=%s" % (
                rng.randint(0, 6), ROUTES[rng.randint(0, 5)]))
        elif pick < 96:
            lines.append("INSPECT id=%d" % tid)
        else:
            lines.append("REPORT")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_stress_adversarial_churn():
    """Create/update/remove/rollback cycles over a small id window."""
    rng = random.Random(90210)
    lines = []
    for cycle in range(24):
        for slot in range(3):
            tid = cycle * 2 + slot + 1
            lines.append(trip_line(
                tid, NAMES[(cycle + slot) % 10], ROUTES[(cycle + slot) % 6],
                rng.choice([1, 18, 55, 150, 400]),
                rng.choice([0, 12, 36, 88, 210]),
                rng.choice([0, 450, 1800, 6400]),
            ))
        lines.append("UPDATE id=%d status=PAUSED" % (cycle * 2 + 1))
        lines.append("UPDATE id=%d status=ACTIVE" % (cycle * 2 + 1))
        lines.append("REMOVE id=%d" % (cycle * 2 + 2))
        lines.append("FILTER route=%s order=desc" % ROUTES[cycle % 6])
        lines.append("ROLLBACK steps=%d" % rng.randint(1, 4))
        lines.append("LEADERBOARD k=%d" % rng.randint(0, 5))
        lines.append("REPORT")
    for extra in range(1, 9):
        lines.append("INSPECT id=%d" % extra)
    lines.append("EXIT")
    return lines


def case_cf_mixed_guards():
    """QUIT terminates while alias casing and guards stay consistent."""
    return [
        trip_line(100, "Ada", "R1", 44, 22, 440),
        "filter ORDER=DESC",
        "LeaderBoard K=2",
        "Inspect ID=100",
        "REMOVE id=999",
        "REPORT",
        "Quit",
        "REGISTER id=101 name=Bo route=R1 dist=11 mins=11 budget=110",
    ]


def define_cases():
    """Ordered case table: id, tag, builder, description."""
    return [
        ("01_smoke_basic", "smoke", case_smoke_basic, "two registers, report, inspect, leaderboard"),
        ("02_smoke_workflow", "smoke", case_smoke_workflow, "register/update/filter/rank/rollback workflow"),
        ("03_func_register_update", "functional", case_func_register_update, "every updatable field mutated"),
        ("04_func_remove_rollback", "functional", case_func_remove_rollback, "remove then inverse replay"),
        ("05_func_filter_predicates", "functional", case_func_filter_predicates, "predicate combinations and empty route"),
        ("06_func_leaderboard_ties", "functional", case_func_leaderboard_ties, "score/dist/id tie-break ladder"),
        ("07_func_report_stats", "functional", case_func_report_stats, "odd/even percentile rollups"),
        ("08_func_inspect_depth", "functional", case_func_inspect_depth, "journal depth growth and inspection"),
        ("09_func_rollback_chain", "functional", case_func_rollback_chain, "long chain plus over-deep rollback"),
        ("10_func_status_lifecycle", "functional", case_func_status_lifecycle, "PAUSED/ACTIVE/CLOSED transitions"),
        ("11_edge_empty", "boundary", case_edge_empty, "empty registry aggregates"),
        ("12_edge_thresholds", "boundary", case_edge_thresholds, "exact bound equality sweeps"),
        ("13_edge_zero_neg_extremes", "boundary", case_edge_zero_neg_extremes, "zero and negative extremes"),
        ("14_edge_single_and_ties", "boundary", case_edge_single_and_ties, "single record and three-way tie"),
        ("15_cf_early_exits", "control_flow", case_cf_early_exits, "blank lines and early EXIT"),
        ("16_cf_loop_continue_break", "control_flow", case_cf_loop_continue_break, "dense churn guard paths"),
        ("17_err_syntax_args", "error_handling", case_err_syntax_args, "bad syntax and recovery"),
        ("18_err_domain_recovery", "error_handling", case_err_domain_recovery, "domain rejections and recovery"),
        ("19_stress_scale", "stress", case_stress_scale, "600 deterministic commands"),
        ("20_stress_adversarial_churn", "stress", case_stress_adversarial_churn, "create/update/remove/rollback cycles"),
        ("21_cf_mixed_guards", "control_flow", case_cf_mixed_guards, "QUIT path and mixed casing"),
    ]


def main():
    """Write every .in file plus the manifest."""
    os.makedirs(CASES, exist_ok=True)
    table = define_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for name, tag, builder, desc in table:
        body = payload(builder())
        in_path = os.path.join(CASES, name + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": name,
            "tag": tag,
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    out_path = os.path.join(HERE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
