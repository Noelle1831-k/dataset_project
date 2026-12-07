#!/usr/bin/env python3
"""Generate the deterministic 20-case Model-B transport test corpus."""
import json
import random
from pathlib import Path

SEED = 7777
rng = random.Random(SEED)
ROOT = Path(__file__).resolve().parents[1]
CASE_DIR = ROOT / "tests" / "cases"
MODES = ("walk", "bike", "car", "bus", "train")
SPEEDS = {"walk": 5000, "bike": 15000, "car": 30000, "bus": 20000, "train": 60000}


def estimate(mode, distance, base, traffic, wait):
    """Mirror the protocol's exact integer estimate arithmetic."""
    speed = SPEEDS[mode]
    travel = (distance * 60 + speed - 1) // speed
    factor = traffic if mode in ("car", "bus") else 0
    adjusted = (travel * (10000 + factor) + 9999) // 10000
    return base + wait + adjusted


def trip_line(tid, mode, distance, base, traffic, wait):
    """Build a canonical REGISTER line."""
    return (f"REGISTER id={tid} mode={mode} distance_m={distance} "
            f"base_min={base} traffic_bps={traffic} wait_min={wait}")


def case(case_id, tag, description, lines):
    """Collect one case and its manifest metadata."""
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    }


def smoke_cases():
    """Two compact end-to-end smoke journeys."""
    one = [
        "",
        trip_line("TR001", "walk", 1200, 4, 0, 2),
        "START id=TR001",
        "COMPLETE id=TR001 actual_min=23",
        "FILTER sort=id",
        "REPORT",
        "",
        "EXIT",
    ]
    two = [
        trip_line("TR002A", "bike", 3600, 3, 0, 1),
        trip_line("TR002B", "car", 9000, 5, 2500, 4),
        "UPDATE id=TR002B wait_min=8",
        "START id=TR002A",
        "COMPLETE id=TR002A actual_min=20",
        "FILTER status=done sort=actual order=desc",
        "ROLLBACK steps=2",
        "FILTER sort=id",
        "REPORT",
        "QUIT",
    ]
    return [
        case("01_smoke_basic", "smoke", "Register, start, complete and filter one walk trip.", one),
        case("02_smoke_workflow", "smoke", "Two-trip workflow with update, query and rollback.", two),
    ]


def functional_cases():
    """Eight functional cases spanning every command and state transition."""
    modes = []
    samples = (("TR030W", "walk", 2400, 10, 0, 2),
               ("TR030B", "bike", 5000, 6, 0, 1),
               ("TR030C", "car", 18000, 8, 3200, 5),
               ("TR030U", "bus", 12000, 3, 1500, 7),
               ("TR030T", "train", 42000, 12, 0, 4))
    for row in samples:
        modes.append(trip_line(*row))
    modes.extend(["FILTER sort=estimate order=desc limit=3", "REPORT", "EXIT"])
    c03 = case("03_func_modes", "functional", "Register all five travel modes and rank estimates.", modes)

    c04 = [
        trip_line("TR104", "walk", 900, 2, 0, 1),
        "UPDATE id=TR104 mode=car",
        "UPDATE id=TR104 distance_m=24000",
        "FILTER limit=1",
        "UPDATE id=TR104 traffic_bps=5000 base_min=6 wait_min=2",
        "FILTER sort=estimate order=desc",
        "ROLLBACK steps=2",
        "REPORT",
        "EXIT",
    ]
    c04 = case("04_func_update_reestimate", "functional", "Chained updates recompute estimates and roll back.", c04)

    c05 = []
    for tid, mode, dist, actual in (("TR050A", "walk", 1000, None),
                                    ("TR050B", "car", 6000, None),
                                    ("TR050C", "bus", 3000, None)):
        base, traffic, wait = 3, 2000 if mode != "walk" else 0, 2
        c05.append(trip_line(tid, mode, dist, base, traffic, wait))
        c05.append(f"START id={tid}")
        if actual is not None:
            c05.append(f"COMPLETE id={tid} actual_min={actual}")
    e1 = estimate("walk", 1000, 3, 0, 2)
    e2 = estimate("car", 6000, 3, 2000, 2)
    e3 = estimate("bus", 3000, 3, 2000, 2)
    c05.extend([f"COMPLETE id=TR050A actual_min={e1}",
                f"COMPLETE id=TR050B actual_min={e2 + 7}",
                f"COMPLETE id=TR050C actual_min={e3 + 1}",
                "FILTER status=done sort=actual order=desc",
                "REPORT",
                "EXIT"])
    c05 = case("05_func_lifecycle_alerts", "functional", "Exact, late and one-minute-late completion alerts.", c05)

    c06 = [
        trip_line("TR060A", "walk", 800, 2, 0, 1),
        trip_line("TR060B", "bike", 4000, 4, 0, 3),
        trip_line("TR060C", "car", 15000, 6, 1000, 5),
        "START id=TR060A",
        "COMPLETE id=TR060A actual_min=15",
        "REMOVE id=TR060B",
        "REMOVE id=TR060A",
        "FILTER sort=id",
        "REPORT",
        "ROLLBACK steps=2",
        "FILTER sort=id",
        "REPORT",
        "EXIT",
    ]
    c06 = case("06_func_remove_restore", "functional", "Removal is reversible through journal replay.", c06)

    c07 = []
    rows = (("TR070A", "car", 1000), ("TR070B", "car", 7000), ("TR070C", "car", 3000),
            ("TR070D", "bus", 5000), ("TR070E", "walk", 5000), ("TR070F", "bike", 9000))
    for tid, mode, dist in rows:
        c07.append(trip_line(tid, mode, dist, 2, 1000 if mode in ("car", "bus") else 0, 1))
    c07.extend(["START id=TR070A", "START id=TR070B", "START id=TR070F",
                "COMPLETE id=TR070A actual_min=8", "COMPLETE id=TR070B actual_min=30",
                "FILTER mode=car sort=distance order=desc",
                "FILTER mode=car status=planned sort=estimate asc limit=2",
                "FILTER min_distance_m=5000 max_distance_m=9000 sort=distance",
                "FILTER status=done sort=actual order=desc limit=1",
                "REPORT", "EXIT"])
    c07 = case("07_func_filter_matrix", "functional", "Predicate combinations across mode, status and distance.", c07)

    c08 = [
        trip_line("TR080A", "walk", 1000, 2, 0, 1),
        trip_line("TR080B", "bike", 5000, 4, 0, 2),
        "UPDATE id=TR080A distance_m=1500",
        "START id=TR080A",
        "COMPLETE id=TR080A actual_min=25",
        "REMOVE id=TR080B",
        "ROLLBACK steps=3",
        "FILTER sort=id",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "FILTER sort=id",
        "EXIT",
    ]
    c08 = case("08_func_rollback_chain", "functional", "Nested rollback chains restore lifecycle and deletion states.", c08)

    c09 = []
    for tid, mode, dist, base, traffic, wait in (
            ("TR090A", "walk", 1000, 2, 0, 1),
            ("TR090B", "car", 8000, 3, 1500, 4),
            ("TR090C", "train", 33000, 8, 0, 6),
            ("TR090D", "bus", 14000, 5, 2200, 3)):
        c09.append(trip_line(tid, mode, dist, base, traffic, wait))
    c09.extend(["START id=TR090A", "START id=TR090B", "START id=TR090C",
                "COMPLETE id=TR090A actual_min=19",
                "COMPLETE id=TR090B actual_min=36",
                "REPORT", "REMOVE id=TR090B", "REPORT", "EXIT"])
    c09 = case("09_func_report_rollup", "functional", "Report totals and averages after completion and removal.", c09)

    c10 = [
        trip_line("TR110D", "car", 6000, 4, 0, 2),
        trip_line("TR110C", "car", 6000, 4, 0, 2),
        trip_line("TR110A", "car", 6000, 4, 0, 2),
        trip_line("TR110B", "car", 6000, 4, 0, 2),
        "FILTER sort=estimate order=desc limit=3",
        "START id=TR110A", "START id=TR110B",
        "COMPLETE id=TR110A actual_min=20",
        "COMPLETE id=TR110B actual_min=20",
        "FILTER sort=actual order=desc limit=3",
        "REPORT", "EXIT",
    ]
    c10 = case("10_func_sort_ties", "functional", "Primary ties break by ascending identifier in both orders.", c10)
    return [c03, c04, c05, c06, c07, c08, c09, c10]


def boundary_cases():
    """Four exact-threshold, zero, extreme and tie cases."""
    c11 = ["", "", "REPORT", "FILTER", "ROLLBACK steps=3",
           "FILTER limit=1", "EXIT"]
    c11 = case("11_edge_empty", "boundary", "Empty-state report, filter and rollback guards.", c11)

    c12 = [
        trip_line("TR120", "walk", 0, 0, 0, 0),
        trip_line("TR121", "walk", 1, 0, 0, 0),
        trip_line("TR122", "car", 100, 0, 0, 0),
        trip_line("TR123", "car", 100, 0, 9999, 0),
        trip_line("TR124", "car", 100, 0, 10000, 0),
        "START id=TR120", "COMPLETE id=TR120 actual_min=0",
        "START id=TR121", "COMPLETE id=TR121 actual_min=1",
        "START id=TR122", "COMPLETE id=TR122 actual_min=1",
        "START id=TR123", "COMPLETE id=TR123 actual_min=2",
        "FILTER min_distance_m=0 max_distance_m=1 sort=distance",
        "FILTER min_distance_m=100 max_distance_m=100 sort=estimate order=desc limit=3",
        "FILTER sort=actual order=asc limit=1",
        "REPORT", "EXIT",
    ]
    c12 = case("12_edge_thresholds", "boundary", "Zero/one distance and 0/9999/10000 basis-point boundaries.", c12)

    c13 = [
        trip_line("TR130", "train", 0, 0, 10000, 0),
        trip_line("TR131", "train", 1000000, 1440, 10000, 1440),
        "REGISTER id=TR132 mode=walk distance_m=-1 base_min=0 traffic_bps=0 wait_min=0",
        "START id=TR130", "COMPLETE id=TR130 actual_min=0",
        "START id=TR131", "COMPLETE id=TR131 actual_min=-1",
        "COMPLETE id=TR131 actual_min=10000",
        "FILTER min_distance_m=-1",
        "FILTER min_distance_m=0 max_distance_m=0",
        "REPORT", "EXIT",
    ]
    c13 = case("13_edge_zero_neg_extremes", "boundary", "Zero and maximum fields, negative rejection and recovery.", c13)

    c14 = [
        "FILTER limit=1",
        trip_line("TR14C", "car", 6000, 4, 0, 2),
        trip_line("TR14A", "car", 6000, 4, 0, 2),
        trip_line("TR14B", "car", 6000, 4, 0, 2),
        trip_line("TR14S", "walk", 300, 1, 0, 0),
        "FILTER sort=estimate order=desc limit=2",
        "START id=TR14A", "START id=TR14B",
        "COMPLETE id=TR14A actual_min=20",
        "COMPLETE id=TR14B actual_min=20",
        "FILTER sort=actual order=desc limit=3",
        "REPORT", "EXIT",
    ]
    c14 = case("14_edge_single_and_ties", "boundary", "Single-row limit and ascending-id tie breaking.", c14)
    return [c11, c12, c13, c14]


def control_cases():
    """Two guard-clause and early-exit oriented cases."""
    c15 = ["", "REPORT", "FILTER sort=id limit=2", "",
           "QUIT",
           trip_line("TR150", "walk", 500, 1, 0, 0),
           "REPORT"]
    c15 = case("15_cf_early_exits", "control_flow", "Blank lines, empty query and QUIT short-circuit trailing input.", c15)

    c16 = [
        trip_line("TR160A", "walk", 100, 1, 0, 0),
        trip_line("TR160B", "car", 5000, 2, 1000, 1),
        trip_line("TR160C", "bike", 2000, 1, 0, 0),
        trip_line("TR160D", "bus", 8000, 3, 1500, 2),
        trip_line("TR160E", "train", 30000, 4, 0, 3),
        trip_line("TR160F", "walk", 12000, 5, 0, 4),
        "START id=TR160A", "START id=TR160B",
        "COMPLETE id=TR160A actual_min=2",
        "COMPLETE id=TR160B actual_min=16",
        "FILTER limit=0",
        "FILTER sort=id limit=1",
        "FILTER min_distance_m=900 max_distance_m=100",
        "FILTER mode=boat",
        "REPORT extra=1",
        "FILTER status=done sort=actual order=asc limit=2",
        "REPORT",
        "START id=TR160E",
        "START id=TR160E",
        "COMPLETE id=TR160E actual_min=40",
        "FILTER status=active",
        "ROLLBACK steps=1",
        "REPORT",
        "REMOVE id=TR160F",
        "FILTER sort=id order=desc limit=3",
        "ROLLBACK steps=2",
        "REPORT", "EXIT",
    ]
    c16 = case("16_cf_loop_continue_break", "control_flow", "Rejected guards followed by valid alternating queries.", c16)
    return [c15, c16]


def error_cases():
    """Two malformed-input suites followed by valid recovery traffic."""
    c17 = [
        "BOGUS flag=1",
        "REGISTER id=TR170",
        "REGISTER id=TR170 id=TR170",
        "REGISTER id=TR170 mode=walk distance_m=abc base_min=1 traffic_bps=0 wait_min=0",
        "REGISTER id=TR171 mode=boat distance_m=100 base_min=1 traffic_bps=0 wait_min=0",
        "REGISTER id=TR172 mode=walk distance_m=100 base_min=1 traffic_bps=0 wait_min=0 colour=red",
        trip_line("TR171", "walk", 100, 1, 0, 0),
        "FILTER limit=101",
        "FILTER sort=colour",
        "ROLLBACK",
        trip_line("TR170", "bike", 2500, 2, 0, 1),
        "FILTER sort=id",
        "REPORT", "EXIT",
    ]
    c17 = case("17_err_syntax_args", "error_handling", "Unknown command, malformed tokens, missing/duplicate and typed arguments.", c17)

    c18 = [
        trip_line("TR180", "car", 6000, 4, 0, 2),
        "UPDATE id=TR181 distance_m=500",
        "START id=TR181",
        "COMPLETE id=TR180 actual_min=30",
        "START id=TR180",
        "START id=TR180",
        "COMPLETE id=TR180 actual_min=oops",
        "COMPLETE id=TR180 actual_min=25",
        "START id=TR180",
        "UPDATE id=TR180 distance_m=9000",
        "REMOVE id=TR181",
        "REMOVE id=TR180",
        "ROLLBACK steps=3",
        "UPDATE id=TR180 wait_min=7",
        "FILTER sort=id",
        "REPORT",
        "REGISTER id=TR180 mode=walk distance_m=1 base_min=0 traffic_bps=0 wait_min=0",
        "ROLLBACK steps=0",
        "REPORT extra=1",
        "EXIT",
    ]
    c18 = case("18_err_domain_recovery", "error_handling", "Lifecycle conflicts, missing ids and rollback recovery without exit.", c18)
    return [c17, c18]


def stress_cases():
    """Two large deterministic workloads for scale and churn coverage."""
    c19 = []
    specs = []
    for index in range(250):
        tid = f"S{index:03d}"
        mode = MODES[index % len(MODES)]
        distance = rng.randint(0, 12000)
        base = rng.randint(0, 30)
        traffic = rng.randint(0, 5000) if mode in ("car", "bus") else 0
        wait = rng.randint(0, 20)
        specs.append((tid, mode, distance, base, traffic, wait))
        c19.append(trip_line(tid, mode, distance, base, traffic, wait))
        if index % 32 == 31:
            c19.append("REPORT")
    for index in range(150):
        c19.append(f"START id=S{index:03d}")
    for index in range(120):
        tid, mode, distance, base, traffic, wait = specs[index]
        due = estimate(mode, distance, base, traffic, wait)
        actual = max(0, due + rng.choice((-2, -1, 0, 1, 4)))
        c19.append(f"COMPLETE id={tid} actual_min={actual}")
    for index in range(8):
        key = ("distance", "estimate", "actual", "id")[index % 4]
        limit = (3, 5, 8, 10)[index % 4]
        c19.append(f"FILTER sort={key} order={'desc' if index % 2 else 'asc'} limit={limit}")
    for index in range(150, 165):
        c19.append(f"UPDATE id=S{index:03d} wait_min={index % 19} traffic_bps={index * 17 % 5001}")
    for index in range(210, 215):
        c19.append(f"REMOVE id=S{index:03d}")
    c19.extend(["ROLLBACK steps=5", "ROLLBACK steps=3", "ROLLBACK steps=2", "REPORT", "EXIT"])
    c19 = case("19_stress_scale", "stress", "250 registrations, 150 starts, 120 completions and rollback batches.", c19)

    c20 = []
    pool = []
    for index in range(1, 41):
        tid = f"C{index:03d}"
        pool.append(tid)
        mode = MODES[index % len(MODES)]
        c20.append(trip_line(tid, mode, rng.randint(0, 9000), rng.randint(0, 20),
                             0 if mode not in ("car", "bus") else rng.randint(0, 4000),
                             rng.randint(0, 12)))
    next_id = 41
    for step in range(520):
        roll = rng.randint(1, 100)
        if roll <= 14:
            tid = f"C{next_id:03d}"
            next_id += 1
            pool.append(tid)
            mode = rng.choice(MODES)
            c20.append(trip_line(tid, mode, rng.randint(0, 10000), rng.randint(0, 24),
                                 0 if mode not in ("car", "bus") else rng.randint(0, 5000),
                                 rng.randint(0, 15)))
        elif roll <= 31:
            tid = rng.choice(pool)
            field = rng.choice(("mode", "distance_m", "base_min", "traffic_bps", "wait_min"))
            value = rng.choice(MODES) if field == "mode" else rng.randint(0, 10000 if field == "traffic_bps" else 1440)
            if field == "distance_m":
                value = rng.randint(0, 1000000)
            c20.append(f"UPDATE id={tid} {field}={value}")
        elif roll <= 47:
            c20.append(f"START id={rng.choice(pool)}")
        elif roll <= 61:
            c20.append(f"COMPLETE id={rng.choice(pool)} actual_min={rng.randint(0, 300)}")
        elif roll <= 73:
            c20.append(f"REMOVE id={rng.choice(pool)}")
        elif roll <= 82:
            c20.append(f"ROLLBACK steps={rng.randint(1, 4)}")
        elif roll <= 91:
            query = "FILTER"
            if rng.randint(0, 1):
                query += " mode=" + rng.choice(MODES)
            if rng.randint(0, 1):
                query += " status=" + ("planned", "active", "done")[rng.randint(0, 2)]
            query += " sort=" + ("distance", "estimate", "actual", "id")[rng.randint(0, 3)]
            query += " order=" + ("asc", "desc")[rng.randint(0, 1)]
            query += " limit=" + str(rng.randint(1, 6))
            c20.append(query)
        else:
            c20.append("REPORT")
    c20.extend(["REPORT", "EXIT"])
    c20 = case("20_stress_adversarial_churn", "stress", "Registrations, updates, removals and rollbacks interleaved for 560+ commands.", c20)
    return [c19, c20]


def write_corpus():
    """Write input files plus the exact manifest schema."""
    cases = smoke_cases() + functional_cases() + boundary_cases() + control_cases() + error_cases() + stress_cases()
    assert 20 <= len(cases) <= 24
    for tag in ("smoke", "functional", "boundary", "control_flow", "error_handling", "stress"):
        assert any(item["tag"] == tag for item in cases), tag
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    for stale in CASE_DIR.glob("*.out"):
        stale.unlink()
    manifest_cases = []
    for item in cases:
        data = "\n".join(item["lines"]) + "\n"
        source = CASE_DIR / (item["id"] + ".in")
        source.write_text(data, encoding="utf-8")
        assert 500 <= len(item["lines"]) <= 800 or item["tag"] != "stress"
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p311_transportation_time_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases in {CASE_DIR}")


if __name__ == "__main__":
    write_corpus()
