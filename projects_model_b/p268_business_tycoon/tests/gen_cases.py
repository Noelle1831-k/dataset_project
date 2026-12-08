#!/usr/bin/env python3
"""Deterministic case generator for the Business Tycoon protocol."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(7777)
TASK_ID = "p268_business_tycoon"
ENTRIES = []


def add_case(case_id, tag, description, lines):
    """Write one .in file and register its manifest entry."""
    if isinstance(lines, str):
        lines = lines.strip("\n").splitlines()
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    path = CASE_DIR / (case_id + ".in")
    path.write_text("\n".join(lines).rstrip("\n") + "\n", encoding="utf-8")
    ENTRIES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add_case(
    "01_smoke_basic",
    "smoke",
    "Initialise, hire one engineer, step one turn, and report.",
    """INIT capital=10000
HIRE id=e1 role=ENG skill=60 salary=200
STEP demand=100 price=20 marketing=250
REPORT top=2
QUIT""",
)

add_case(
    "02_smoke_workflow",
    "smoke",
    "Full hire-update-step-report-rollback workflow.",
    """INIT capital=20000
HIRE id=e1 role=ENG skill=55 salary=300
HIRE id=e2 role=OPS skill=70 salary=250
HIRE id=e3 role=SALES skill=80 salary=400
UPDATE id=e2 salary=275
STEP demand=180 price=35 marketing=500
REPORT sort=salary role=SALES
ROLLBACK steps=1
REPORT top=3
EXIT""",
)

add_case(
    "03_func_hiring",
    "functional",
    "Hire every role, reject a duplicate id, and update a new hire.",
    """INIT capital=15000
HIRE id=alpha role=ENG skill=25 salary=100
HIRE id=beta role=SALES skill=50 salary=200
HIRE id=gamma role=OPS skill=75 salary=300
HIRE id=alpha role=ENG skill=99 salary=900
REPORT sort=id
UPDATE id=gamma skill=80
REPORT top=1 sort=skill
""",
)

add_case(
    "04_func_update_remove",
    "functional",
    "Exercise skill-only, salary-only, and combined edit branches.",
    """INIT capital=8000
HIRE id=a role=ENG skill=10 salary=100
HIRE id=b role=OPS skill=20 salary=200
UPDATE id=a skill=40
UPDATE id=b salary=350
UPDATE id=a salary=450 skill=55
REMOVE id=b
REPORT sort=id
UPDATE id=b salary=500
REMOVE id=b
""",
)

add_case(
    "05_func_step_economy",
    "functional",
    "Run several turns with changing demand, price, and marketing.",
    """INIT capital=30000
HIRE id=eng1 role=ENG skill=40 salary=220
HIRE id=ops1 role=OPS skill=60 salary=280
HIRE id=sales1 role=SALES skill=30 salary=180
STEP demand=80 price=15 marketing=100
STEP demand=300 price=50 marketing=450
STEP demand=900 price=90 marketing=900
STEP demand=0 price=0 marketing=0
REPORT sort=salary top=2
""",
)

add_case(
    "06_func_rollback_chain",
    "functional",
    "Rollback one and then two more mutations, checking restored staff.",
    """INIT capital=12000
HIRE id=r1 role=ENG skill=50 salary=200
HIRE id=r2 role=SALES skill=60 salary=250
UPDATE id=r1 salary=400
STEP demand=200 price=25 marketing=300
ROLLBACK steps=1
REPORT
ROLLBACK steps=2
REPORT sort=id
ROLLBACK steps=1
""",
)

add_case(
    "07_func_report_sort",
    "functional",
    "Verify skill, salary, and id ranking with deliberate ties.",
    """INIT capital=5000
HIRE id=z1 role=ENG skill=70 salary=300
HIRE id=a2 role=ENG skill=70 salary=300
HIRE id=m3 role=SALES skill=70 salary=500
HIRE id=b4 role=OPS skill=40 salary=500
REPORT sort=skill top=2
REPORT sort=salary top=3
REPORT sort=id top=20
""",
)

add_case(
    "08_func_role_filter",
    "functional",
    "Filter each role, recover from a bad role token, and filter empty scope.",
    """INIT capital=7000
HIRE id=e1 role=ENG skill=64 salary=240
HIRE id=e2 role=ENG skill=44 salary=200
HIRE id=s1 role=SALES skill=88 salary=320
HIRE id=o1 role=OPS skill=72 salary=280
REPORT role=ENG sort=skill
REPORT role=SALES top=1
REPORT role=ROLE
REPORT role=OPS sort=salary
REMOVE id=s1
REPORT role=SALES
""",
)

add_case(
    "09_func_cross_state",
    "functional",
    "Cross-command state changes across steps, edits, add, and rollback.",
    """INIT capital=25000
HIRE id=x1 role=OPS skill=35 salary=210
STEP demand=120 price=40 marketing=200
UPDATE id=x1 skill=90 salary=500
STEP demand=300 price=55 marketing=600
HIRE id=x2 role=SALES skill=65 salary=330
ROLLBACK steps=2
REPORT top=4
HIRE id=x3 role=ENG skill=95 salary=610
STEP demand=450 price=45 marketing=1000
REPORT sort=salary
""",
)

add_case(
    "10_func_alerts",
    "functional",
    "Trigger NO_STAFF, LOW_CAPITAL, and CAPACITY_LIMIT branches.",
    """INIT capital=0
STEP demand=100 price=10 marketing=0
HIRE id=big role=ENG skill=100 salary=1000
STEP demand=10 price=1 marketing=0
HIRE id=big2 role=OPS skill=100 salary=0
HIRE id=big3 role=SALES skill=100 salary=0
STEP demand=100000 price=30 marketing=1000000
REPORT
""",
)

add_case(
    "11_edge_empty",
    "boundary",
    "Empty report, blank lines, and an immediate clean exit.",
    """INIT capital=0
REPORT
REPORT role=ENG

REPORT top=1 sort=id
QUIT""",
)

add_case(
    "12_edge_thresholds",
    "boundary",
    "Sweep price 50/51, zero demand, and min/max staff values.",
    """INIT capital=1000
HIRE id=min role=ENG skill=0 salary=0
HIRE id=max role=OPS skill=100 salary=100000
STEP demand=0 price=50 marketing=0
STEP demand=1000 price=50 marketing=25
STEP demand=1000 price=51 marketing=25
STEP demand=1000 price=10000 marketing=1000000
REPORT top=20 sort=skill
""",
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Reject negatives and overflows, then use legal zero and maximum values.",
    """INIT capital=-1
INIT capital=1000000001
INIT capital=0
HIRE id=zero role=ENG skill=-5 salary=0
HIRE id=zero2 role=OPS skill=101 salary=100001
HIRE id=zero3 role=ENG skill=0 salary=0
STEP demand=-1 price=0 marketing=0
STEP demand=0 price=-1 marketing=0
STEP demand=0 price=0 marketing=-1
STEP demand=0 price=0 marketing=0
REPORT top=0
REPORT top=20
""",
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    "One employee followed by equal skill and salary keys.",
    """INIT capital=500
HIRE id=solo role=SALES skill=50 salary=250
REPORT top=1
HIRE id=t1 role=ENG skill=50 salary=250
HIRE id=t2 role=ENG skill=50 salary=250
HIRE id=t0 role=ENG skill=50 salary=250
REPORT sort=skill top=2
REPORT sort=salary top=20
REPORT sort=id role=ENG top=3
""",
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    "Invalid EXIT arguments continue, then QUIT short-circuits later input.",
    """INIT capital=900
HIRE id=q1 role=ENG skill=30 salary=100
EXIT now
REPORT
QUIT
STEP demand=100 price=10 marketing=0
REPORT""",
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Alternating errors and valid commands keep the loop alive.",
    """REPORT
INIT capital=1000

HIRE id=l1 role=ENG skill=10 salary=100
UNKNOWN thing
HIRE id=l1 role=OPS skill=20 salary=200
UPDATE id=l1 skill=notanint
UPDATE id=l1 skill=33
STEP demand=10 price=5 marketing=0
REMOVE id=missing
REMOVE id=l1
STEP demand=0 price=0 marketing=0
REPORT
EXIT""",
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    "Malformed fields, duplicates, unknown keys, and type failures.",
    """INIT capital=1000 extra=1
INIT CAPITAL=1000
INIT capital=1000 capital=2000
HIRE id=e1 role=ENG skill=50
HIRE id=e1 role=ENG skill=abc salary=200
HIRE id=e1 role=ENG skill=50 salary=200 junk=1
HIRE id=e1 role=ENG skill=50 salary=200
UPDATE id=e1
UPDATE id=e1 skill=50 skill=60
STEP demand=10 price=20
UNKNOWN
""",
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    "Domain errors followed by valid recovery commands.",
    """HIRE id=early role=ENG skill=1 salary=1
INIT capital=1000
HIRE id=e1 role=ENG skill=50 salary=200
HIRE id=e1 role=OPS skill=60 salary=300
UPDATE id=none skill=10
REMOVE id=none
ROLLBACK steps=1
ROLLBACK steps=999
HIRE id=e2 role=OPS skill=60 salary=300
STEP demand=100 price=20 marketing=100
ROLLBACK steps=2
REPORT
HIRE id=e3 role=SALES skill=70 salary=400
""",
)

stress_one = ["INIT capital=500000"]
for index in range(24):
    role = RNG.choice(["ENG", "OPS", "SALES"])
    stress_one.append(
        "HIRE id=s{} role={} skill={} salary={}".format(
            index, role, RNG.randint(0, 100), RNG.randint(0, 9000)
        )
    )
for _ in range(8):
    stress_one.append(
        "STEP demand={} price={} marketing={}".format(
            RNG.randint(0, 5000), RNG.randint(1, 120), RNG.randint(0, 5000)
        )
    )
for _ in range(410):
    sort_key = RNG.choice(["skill", "salary", "id"])
    top = RNG.randint(1, 20)
    if RNG.random() < 0.3:
        role = RNG.choice(["ENG", "OPS", "SALES"])
        stress_one.append("REPORT role={} sort={} top={}".format(role, sort_key, top))
    else:
        stress_one.append("REPORT sort={} top={}".format(sort_key, top))
for _ in range(16):
    identifier = "s" + str(RNG.randint(0, 23))
    stress_one.append(
        "UPDATE id={} skill={} salary={}".format(
            identifier, RNG.randint(0, 100), RNG.randint(0, 9000)
        )
    )
for _ in range(8):
    stress_one.append(
        "STEP demand={} price={} marketing={}".format(
            RNG.randint(0, 5000), RNG.randint(1, 120), RNG.randint(0, 5000)
        )
    )
for index in range(12):
    stress_one.append("REMOVE id=s{}".format(index))
for index in range(12):
    stress_one.append(
        "HIRE id=n{} role={} skill={} salary={}".format(
            index, RNG.choice(["ENG", "OPS", "SALES"]), RNG.randint(0, 100), RNG.randint(0, 9000)
        )
    )
for _ in range(12):
    stress_one.append(
        "STEP demand={} price={} marketing={}".format(
            RNG.randint(0, 5000), RNG.randint(1, 120), RNG.randint(0, 5000)
        )
    )
stress_one.extend(["REPORT sort=skill top=20", "QUIT"])
assert 500 <= len(stress_one) <= 800
add_case(
    "19_stress_scale",
    "stress",
    "A deterministic 505-command scale run with scores, reports, and turnover.",
    stress_one,
)

stress_two = ["INIT capital=400000"]
for index in range(20):
    stress_two.append(
        "HIRE id=base{} role={} skill={} salary={}".format(
            index, RNG.choice(["ENG", "OPS", "SALES"]), RNG.randint(10, 90), RNG.randint(100, 5000)
        )
    )
live_ids = ["base" + str(index) for index in range(20)]
for cycle in range(120):
    new_id = "c" + str(cycle)
    stress_two.append(
        "HIRE id={} role={} skill={} salary={}".format(
            new_id, RNG.choice(["ENG", "OPS", "SALES"]), RNG.randint(0, 100), RNG.randint(0, 8000)
        )
    )
    live_ids.append(new_id)
    chosen = RNG.choice(live_ids)
    stress_two.append(
        "UPDATE id={} skill={} salary={}".format(
            chosen, RNG.randint(0, 100), RNG.randint(0, 8000)
        )
    )
    stress_two.append("REPORT role={} sort={} top=3".format(
        RNG.choice(["ENG", "OPS", "SALES"]), RNG.choice(["skill", "salary", "id"])
    ))
    if cycle % 3 == 0:
        stress_two.append("ROLLBACK steps=1")
    else:
        stress_two.append(
            "STEP demand={} price={} marketing={}".format(
                RNG.randint(0, 3000), RNG.randint(0, 120), RNG.randint(0, 3000)
            )
        )
for _ in range(80):
    stress_two.append("REPORT sort=salary top=5")
for _ in range(19):
    stress_two.append(
        "STEP demand={} price={} marketing={}".format(
            RNG.randint(0, 4000), RNG.randint(0, 120), RNG.randint(0, 4000)
        )
    )
stress_two.extend(["REPORT top=20", "QUIT"])
assert 500 <= len(stress_two) <= 800
add_case(
    "20_stress_adversarial_churn",
    "stress",
    "Interleaved hire/edit/remove/rollback/query cycles under churn.",
    stress_two,
)

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
assert len(ENTRIES) == 20
assert {entry["tag"] for entry in ENTRIES} == {
    "smoke", "functional", "boundary", "control_flow", "error_handling", "stress"
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(ENTRIES), "cases")
