"""Deterministic semantic-preservation case generator (20 cases)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
CASE_LIST = []


def add_case(cid, tag, description, text):
    os.makedirs(CASES, exist_ok=True)
    rel_in = "cases/%s.in" % cid
    rel_out = "cases/%s.out" % cid
    with open(os.path.join(ROOT, rel_in), "w", encoding="utf-8") as handle:
        handle.write(text)
    CASE_LIST.append({
        "id": cid,
        "tag": tag,
        "in_file": rel_in,
        "out_file": rel_out,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Register, inspect empty history, rank, quit.",
"""ADD A 5000 1200
ADD B 3000 0
DUE 10000
HIST A
RANK 5
QUIT
""")

add_case("02_smoke_workflow", "smoke", "One complete maintenance workflow with rollback.",
"""ADD VAN 4000 800
SERVICE VAN 4500 12000 OIL
DRIVE VAN 700
DUE 1000
HIST VAN
RANK 3
UNDO
DUE 1000
QUIT
""")

add_case("03_func_service_cycle", "functional", "Three service types and scheduling cycle.",
"""ADD VAN-1 5000 1000
SERVICE VAN-1 1000 12000 OIL
SERVICE VAN-1 6000 3000 TIRE
SERVICE VAN-1 9000 4500 BRAKE
DUE 5000
HIST VAN-1
RANK 2
""")

add_case("04_func_drive_alerts", "functional", "SOON and DUE thresholds while driving.",
"""ADD T1 1000 0
DUE 1000
DRIVE T1 500
DUE 499
DUE 500
DRIVE T1 500
DUE 0
SERVICE T1 1000 0 OIL
DRIVE T1 1499
DUE 0
HIST T1
""")

add_case("05_func_history_median", "functional", "Even median and equal-mileage event order.",
"""ADD H 1000 0
SERVICE H 100 101 OIL
SERVICE H 200 400 BRAKE
SERVICE H 200 99 TIRE
SERVICE H 300 300 INSPECT
HIST H
RANK 4
""")

add_case("06_func_due_sort_ties", "functional", "Due rows sorted by remaining distance then id.",
"""ADD D2 1000 100
ADD D1 1000 100
ADD D3 1000 0
DUE 900
DRIVE D1 1000
DRIVE D2 500
DUE 500
DUE 1000
""")

add_case("07_func_rank_tiebreaks", "functional", "Cost, service-count, then id ranking ties.",
"""ADD C 1000 0
ADD A 1000 0
ADD B 1000 0
SERVICE A 100 100 OIL
SERVICE A 200 400 OIL
SERVICE B 100 500 TIRE
SERVICE C 100 500 TIRE
RANK 2
RANK 10
""")

add_case("08_func_undo_chain", "functional", "Roll back drive, service, then add in LIFO order.",
"""ADD S 2000 100
SERVICE S 300 900 OIL
DRIVE S 400
UNDO
DUE 2000
UNDO
HIST S
UNDO
RANK 3
UNDO
""")

add_case("09_func_cross_state", "functional", "Undo followed by new commands keeps consistent state.",
"""ADD X 2500 50
SERVICE X 100 1000 OIL
UNDO
SERVICE X 200 2000 TIRE
SERVICE X 300 3000 BRAKE
UNDO
UNDO
HIST X
SERVICE X 400 700 INSPECT
DUE 2100
RANK 1
""")

add_case("10_func_all_types", "functional", "All four service type codes with rollback.",
"""ADD W 1000 0
SERVICE W 100 10 OIL
SERVICE W 200 20 TIRE
SERVICE W 300 30 BRAKE
SERVICE W 400 40 INSPECT
HIST W
UNDO
HIST W
RANK 2
""")

add_case("11_edge_empty", "boundary", "Blank and whitespace-only input exits cleanly.",
"""   
	

  
QUIT
""")

add_case("12_edge_thresholds", "boundary", "Boundary values, exact caps, and strict comparisons.",
"""ADD E 1 0
SERVICE E 0 0 OIL
DUE 1
DUE 0
ADD CAP 1000000 0
DRIVE CAP 2000000000
DUE 0
DRIVE CAP 1
RANK 1000
""")

add_case("13_edge_zero_neg_extremes", "boundary", "Overdue negatives, zero cost, and large top-k.",
"""ADD Z 1 6
DUE 0
SERVICE Z 6 0 OIL
HIST Z
ADD ZERO 1 0
SERVICE ZERO 0 0 TIRE
DUE 2
RANK 1000
""")

add_case("14_edge_single_and_ties", "boundary", "Single vehicle, equal costs, and exact median.",
"""ADD ONE 100 0
SERVICE ONE 100 5 OIL
SERVICE ONE 200 5 TIRE
SERVICE ONE 300 5 BRAKE
HIST ONE
RANK 1
RANK 1000
""")

add_case("15_cf_early_exits", "control_flow", "Guard clauses, malformed quit, and early termination.",
"""BOGUS
ADD A 1000 0
QUIT NOW
HIST MISSING
ADD B 1000 0
QUIT
ADD IGNORED 1 0
""")

add_case("16_cf_loop_continue_break", "control_flow", "Blank-line continue, errors, and a clean quit.",
"""   
add A 1 0
ADD A 10 0
SERVICE A 2 1 OIL
add B
ADD B 20 1
DRIVE A 8
DUE 0
QUIT
RANK 1
""")

add_case("17_err_syntax_args", "error_handling", "Wrong arity, identifiers, integers, ranges, and type.",
"""ADD
ADD A 1000
ADD bad! 10 0
ADD A x 0
ADD A 0 0
ADD A 5 -1
SERVICE A 1 1 WASH
DRIVE A -1
DUE -1
RANK 0
HIST
UNDO extra
QUIT 1
ADD GOOD 10 0
QUIT
""")

add_case("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.",
"""ADD R 1000 1000
ADD R 1000 1000
SERVICE X 1000 100 OIL
SERVICE R 999 100 OIL
DRIVE X 10
DRIVE R 2000000000
SERVICE R 1000 100 OIL
UNDO
UNDO
HIST R
SERVICE R 1500 50 BRAKE
DRIVE R 2500
DUE 0
UNDO
DUE 0
""")


def stress_scale():
    rng = random.Random(2026)
    lines = []
    ids = ["V%02d" % i for i in range(1, 13)]
    for vid in ids:
        lines.append("ADD %s %d %d" % (vid, rng.randint(500, 8000),
                                        rng.randint(0, 5000)))
    odometers = {vid: 0 for vid in ids}
    for _ in range(600):
        op = rng.randrange(100)
        vid = ids[rng.randrange(len(ids))]
        if op < 25:
            interval = rng.randint(500, 10000)
            odo = rng.randint(0, 50000)
            lines.append("ADD %s %d %d" % (vid, interval, odo))
            if vid not in odometers:
                odometers[vid] = odo
        elif op < 55:
            mileage = odometers.get(vid, 0) + rng.randint(0, 7000)
            if mileage > 2000000000:
                mileage = 2000000000
            cost = rng.randint(0, 500000)
            stype = rng.choice(["OIL", "TIRE", "BRAKE", "INSPECT"])
            lines.append("SERVICE %s %d %d %s" % (vid, mileage, cost, stype))
            odometers[vid] = mileage
        elif op < 72:
            miles = rng.randint(1, 5000)
            lines.append("DRIVE %s %d" % (vid, miles))
            odometers[vid] = odometers.get(vid, 0) + miles
        elif op < 82:
            lines.append("DUE %d" % rng.randint(0, 30000))
        elif op < 91:
            lines.append("HIST %s" % vid)
        elif op < 97:
            lines.append("RANK %d" % rng.randint(1, 8))
        else:
            lines.append("UNDO")
    return "\n".join(lines) + "\nQUIT\n"


def stress_churn():
    rng = random.Random(2026)
    lines = []
    ids = ["C%d" % i for i in range(1, 9)]
    for vid in ids:
        lines.append("ADD %s 2000 0" % vid)
    for i in range(450):
        vid = ids[rng.randrange(len(ids))]
        stage = i % 9
        if stage == 0:
            lines.append("SERVICE %s %d %d OIL" % (vid, 100 + i,
                                                    (i % 7) * 100))
        elif stage == 1:
            lines.append("UNDO")
        elif stage == 2:
            lines.append("DRIVE %s %d" % (vid, 50 + i))
        elif stage == 3:
            lines.append("DUE %d" % (i % 5000))
        elif stage == 4:
            lines.append("RANK %d" % (1 + i % 6))
        elif stage == 5:
            lines.append("HIST %s" % vid)
        elif stage == 6:
            lines.append("UNDO")
        elif stage == 7:
            lines.append("ADD N%d 1500 %d" % (i, i * 10))
        else:
            lines.append("SERVICE N%d %d %d TIRE" % (max(0, i - 1),
                                                       i * 10, i))
    return "\n".join(lines) + "\nQUIT\n"


add_case("19_stress_scale", "stress", "612 deterministic commands over a twelve-vehicle fleet.",
        stress_scale())
add_case("20_stress_adversarial_churn", "stress", "Interleaved add/service/drive/undo/query churn.",
        stress_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p408_vehicle_maintenance_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASE_LIST,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
print("generated %d cases" % len(CASE_LIST))
