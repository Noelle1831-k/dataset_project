"""Generate the deterministic 20-case maintenance protocol suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
RNG = random.Random(7777)
CASES = []


def add_case(case_id, tag, description, lines):
    """Register one case and normalize its input to newline-terminated text."""
    text = "\n".join(lines) + "\n"
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "_text": text,
        }
    )


add_case(
    "01_smoke_basic",
    "smoke",
    "Register one vehicle and inspect its initial due point.",
    [
        "REGISTER id=v01 make=Toyota year=2020 mileage=12000 interval=5000",
        "DUE id=v01",
        "EXIT",
    ],
)

add_case(
    "02_smoke_workflow",
    "smoke",
    "Registration, service, history, report, and clean quit.",
    [
        "REGISTER id=s01 make=Volvo year=2019 mileage=24000 interval=6000",
        "SERVICE id=s01 type=oil km=25500 cost=90",
        "DUE",
        "HISTORY id=s01",
        "REPORT",
        "QUIT",
    ],
)

add_case(
    "03_func_register_service",
    "functional",
    "Register a fleet and log every supported service category.",
    [
        "REGISTER id=v01 make=Toyota year=2020 mileage=12000 interval=5000",
        "REGISTER id=v02 make=Volvo year=2018 mileage=30000 interval=7000",
        "REGISTER id=v03 make=Ford year=2022 mileage=8000 interval=6000",
        "SERVICE id=v01 type=oil km=14500 cost=80",
        "SERVICE id=v02 type=brake km=31200 cost=450",
        "SERVICE id=v01 type=tire km=16000 cost=120",
        "SERVICE id=v03 type=inspection km=9000 cost=40",
        "REPORT",
        "REPORT type=oil",
        "DUE",
        "HISTORY id=v01",
        "EXIT",
    ],
)

add_case(
    "04_func_due_alerts",
    "functional",
    "Exercise OK, SOON, and OVERDUE transitions across late services.",
    [
        "REGISTER id=alert make=Honda year=2021 mileage=10000 interval=4000",
        "SERVICE id=alert type=oil km=17000 cost=70",
        "DUE id=alert",
        "SERVICE id=alert type=tire km=20999 cost=30",
        "DUE id=alert",
        "SERVICE id=alert type=brake km=26000 cost=200",
        "DUE id=alert",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "05_func_due_ordering",
    "functional",
    "Fleet due ordering uses remaining mileage then lexical id.",
    [
        "REGISTER id=vB make=Bmw year=2020 mileage=0 interval=3000",
        "REGISTER id=vA make=Audi year=2020 mileage=0 interval=5000",
        "REGISTER id=vC make=Cadillac year=2020 mileage=0 interval=3000",
        "SERVICE id=vA type=oil km=4500 cost=60",
        "SERVICE id=vB type=oil km=2500 cost=50",
        "DUE",
        "REPORT limit=2",
        "EXIT",
    ],
)

add_case(
    "06_func_history_order",
    "functional",
    "Newest service record is emitted first with a closing total.",
    [
        "REGISTER id=h1 make=Subaru year=2017 mileage=40000 interval=5000",
        "SERVICE id=h1 type=oil km=41000 cost=65",
        "SERVICE id=h1 type=tire km=43500 cost=110",
        "SERVICE id=h1 type=brake km=44800 cost=300",
        "SERVICE id=h1 type=inspection km=45100 cost=25",
        "HISTORY id=h1",
        "DUE id=h1",
        "EXIT",
    ],
)

add_case(
    "07_func_report_filters",
    "functional",
    "Year window, service filter, statistics, and top-K limit.",
    [
        "REGISTER id=a make=Oldsmobile year=2015 mileage=10000 interval=5000",
        "REGISTER id=b make=Toyota year=2018 mileage=20000 interval=6000",
        "REGISTER id=c make=Mazda year=2020 mileage=15000 interval=4000",
        "REGISTER id=d make=Tesla year=2022 mileage=5000 interval=3000",
        "SERVICE id=a type=oil km=12000 cost=100",
        "SERVICE id=a type=oil km=14000 cost=60",
        "SERVICE id=a type=brake km=17000 cost=200",
        "SERVICE id=b type=oil km=23000 cost=150",
        "SERVICE id=c type=oil km=18000 cost=70",
        "SERVICE id=c type=oil km=20000 cost=90",
        "SERVICE id=d type=tire km=8000 cost=300",
        "REPORT year_min=2018 year_max=2020 type=oil limit=2",
        "REPORT year_min=2015 year_max=2022 limit=3",
        "EXIT",
    ],
)

add_case(
    "08_func_report_rank_ties",
    "functional",
    "Equal service counts and costs are broken by lexical vehicle id.",
    [
        "REGISTER id=v20 make=A year=2020 mileage=10000 interval=5000",
        "REGISTER id=v10 make=B year=2020 mileage=10000 interval=5000",
        "REGISTER id=v30 make=C year=2020 mileage=10000 interval=5000",
        "SERVICE id=v20 type=oil km=11000 cost=100",
        "SERVICE id=v20 type=oil km=12000 cost=100",
        "SERVICE id=v10 type=oil km=11000 cost=80",
        "SERVICE id=v10 type=oil km=12000 cost=120",
        "SERVICE id=v30 type=oil km=11000 cost=150",
        "SERVICE id=v30 type=oil km=12000 cost=0",
        "REPORT type=oil limit=3",
        "EXIT",
    ],
)

add_case(
    "09_func_rollback_chain",
    "functional",
    "Single and multi-step rollbacks restore prior snapshots.",
    [
        "REGISTER id=r1 make=Fiat year=2019 mileage=10000 interval=4000",
        "SERVICE id=r1 type=oil km=17000 cost=100",
        "SERVICE id=r1 type=tire km=20000 cost=50",
        "ROLLBACK steps=1",
        "DUE id=r1",
        "REPORT",
        "SERVICE id=r1 type=brake km=23000 cost=75",
        "ROLLBACK steps=2",
        "DUE",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "10_func_cross_command_state",
    "functional",
    "A rollback must be visible to history and subsequent mutation.",
    [
        "REGISTER id=xa make=Kia year=2019 mileage=20000 interval=6000",
        "REGISTER id=xb make=Hyundai year=2021 mileage=10000 interval=5000",
        "SERVICE id=xa type=oil km=23000 cost=80",
        "SERVICE id=xb type=brake km=12000 cost=300",
        "REPORT year_min=2020",
        "ROLLBACK steps=1",
        "HISTORY id=xb",
        "SERVICE id=xb type=tire km=14000 cost=120",
        "DUE id=xb",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "11_edge_empty",
    "boundary",
    "Empty fleet queries and blank-line handling produce zero summaries.",
    [
        "",
        "DUE",
        "",
        "REPORT",
        "",
        "   ",
        "",
    ],
)

add_case(
    "12_edge_thresholds",
    "boundary",
    "Exact quarter-interval SOON boundary and zero-remaining OVERDUE.",
    [
        "REGISTER id=t1 make=Threshold year=2020 mileage=10000 interval=4000",
        "SERVICE id=t1 type=oil km=17000 cost=10",
        "DUE id=t1",
        "SERVICE id=t1 type=oil km=20999 cost=11",
        "DUE id=t1",
        "SERVICE id=t1 type=oil km=26000 cost=12",
        "DUE id=t1",
        "EXIT",
    ],
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Valid zero, maximum, and deeply negative remaining values.",
    [
        "REGISTER id=low make=A year=1980 mileage=0 interval=1000",
        "REGISTER id=high make=Z year=2100 mileage=10000000 interval=100000",
        "SERVICE id=low type=tire km=0 cost=0",
        "SERVICE id=low type=brake km=9999999 cost=1000000",
        "SERVICE id=high type=inspection km=10000000 cost=0",
        "REPORT limit=2",
        "DUE",
        "EXIT",
    ],
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    "Single-vehicle aggregates and equal-due tie ordering.",
    [
        "REGISTER id=solo make=Solo year=2020 mileage=5000 interval=5000",
        "DUE id=solo",
        "HISTORY id=solo",
        "REPORT limit=5",
        "REGISTER id=aa make=AA year=2020 mileage=5000 interval=5000",
        "REGISTER id=bb make=BB year=2020 mileage=5000 interval=5000",
        "SERVICE id=aa type=oil km=6000 cost=20",
        "DUE",
        "EXIT",
    ],
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    "EXIT stops immediately and ignores malformed trailing commands.",
    [
        "",
        "REGISTER id=e1 make=Early year=2020 mileage=0 interval=5000",
        "DUE id=e1",
        "EXIT",
        "SERVICE id=e1 type=oil km=1000 cost=10",
        "THIS_IS_NOT_A_COMMAND",
    ],
)

control_lines = [""]
for index in range(6):
    control_lines.append(
        f"REGISTER id=c{index} make=Loop{index} year={2018 + index} "
        f"mileage={index * 1000} interval={3000 + index * 500}"
    )
for index in range(12):
    control_lines.append(
        f"SERVICE id=c{index % 6} type={('oil', 'tire', 'brake')[index % 3]} "
        f"km={(index + 2) * 1000} cost={10 + index}"
    )
control_lines.extend(["", "DUE", "REPORT limit=4", "HISTORY id=c0", "", "ROLLBACK steps=2", "DUE", "QUIT", "BOGUS"])
add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Blank-line continue, alternating branches, looped mutations, and quit.",
    control_lines,
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    "Malformed tokens, duplicate keys, extra args, and later recovery.",
    [
        "register id=v1 make=A year=2020 mileage=0 interval=1000",
        "REGISTER id",
        "REGISTER id=v1 id=v1 make=A year=2020 mileage=0 interval=1000",
        "REGISTER id=v2 make=A year=2020 mileage=0 interval=1000 extra=1",
        "DUE id",
        "DUE foo=bar",
        "ROLLBACK steps=1",
        "EXIT extra=1",
        "REGISTER id=v3 make=Recover year=2021 mileage=1000 interval=2000",
        "DUE id=v3",
        "EXIT",
    ],
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    "Domain conflicts followed by valid commands in the same session.",
    [
        "REGISTER id=d1 make=Domain year=2020 mileage=5000 interval=3000",
        "REGISTER id=d1 make=Domain year=2020 mileage=5000 interval=3000",
        "SERVICE id=missing type=oil km=1 cost=1",
        "HISTORY id=missing",
        "SERVICE id=d1 type=oil km=9000 cost=40",
        "SERVICE id=d1 type=brake km=7000 cost=20",
        "SERVICE id=d1 type=spark km=9500 cost=10",
        "REGISTER id=d2 make=Bad year=1960 mileage=0 interval=3000",
        "REGISTER id=bad! make=Bad year=2020 mileage=0 interval=3000",
        "REPORT year_min=2025 year_max=2010",
        "REPORT type=spark",
        "ROLLBACK steps=99",
        "DUE id=missing",
        "SERVICE id=d1 type=tire km=9500 cost=0",
        "REPORT",
        "EXIT",
    ],
)

scale_lines = []
scale_ids = []
scale_mileage = {}
for index in range(45):
    vehicle_id = f"s{index:02d}"
    mileage = RNG.randint(0, 5000)
    interval = RNG.choice([2000, 3000, 4000, 5000, 6000, 8000])
    scale_ids.append(vehicle_id)
    scale_mileage[vehicle_id] = mileage
    scale_lines.append(
        f"REGISTER id={vehicle_id} make=Make{index:02d} year={1985 + index % 40} "
        f"mileage={mileage} interval={interval}"
    )
for step in range(430):
    vehicle_id = RNG.choice(scale_ids)
    scale_mileage[vehicle_id] += RNG.randint(80, 900)
    kind = RNG.choice(["oil", "tire", "brake", "inspection"])
    scale_lines.append(
        f"SERVICE id={vehicle_id} type={kind} km={scale_mileage[vehicle_id]} "
        f"cost={RNG.randint(0, 400)}"
    )
    if step % 15 == 0:
        scale_lines.append("DUE")
    if step % 20 == 0:
        scale_lines.append("REPORT limit=5")
    if step % 25 == 0:
        scale_lines.append(f"HISTORY id={vehicle_id}")
    if step % 30 == 0:
        scale_lines.append(f"DUE id={vehicle_id}")
scale_lines.extend(["REPORT limit=10", "DUE", "EXIT"])
add_case(
    "19_stress_scale",
    "stress",
    "Hundreds of deterministic services across a 45-vehicle fleet.",
    scale_lines,
)

churn_lines = []
base_ids = [f"b{index:02d}" for index in range(10)]
for index, vehicle_id in enumerate(base_ids):
    churn_lines.append(
        f"REGISTER id={vehicle_id} make=Churn{index} year={2015 + index} "
        f"mileage={10000 + index * 1000} interval={4000 + index * 200}"
    )
clock = 60000
for step in range(300):
    vehicle_id = RNG.choice(base_ids)
    clock += RNG.randint(50, 250)
    kind = RNG.choice(["oil", "tire", "brake", "inspection"])
    churn_lines.append(
        f"SERVICE id={vehicle_id} type={kind} km={clock} cost={RNG.randint(0, 300)}"
    )
    if step % 9 == 0:
        churn_lines.append("DUE")
    if step % 13 == 0:
        churn_lines.append("REPORT limit=4")
    if step % 11 == 0:
        churn_lines.append(f"HISTORY id={vehicle_id}")
    if step % 7 == 0:
        churn_lines.append(f"ROLLBACK steps={RNG.choice([1, 2])}")
    if step % 17 == 0:
        churn_lines.append(f"DUE id={vehicle_id}")
    if step % 21 == 0:
        temp_id = f"x{step:03d}"
        churn_lines.append(
            f"REGISTER id={temp_id} make=Temp year=2020 mileage={clock} interval=3000"
        )
        clock += 300
        churn_lines.append(
            f"SERVICE id={temp_id} type=oil km={clock} cost=15"
        )
        churn_lines.append("ROLLBACK steps=2")
churn_lines.extend(["REPORT limit=10", "DUE", "EXIT"])
add_case(
    "20_stress_adversarial_churn",
    "stress",
    "Interleaved create, service, rollback, and query cycles.",
    churn_lines,
)

for case in CASES:
    count = len([line for line in case["_text"].splitlines() if line.strip()])
    if case["tag"] == "stress":
        assert 500 <= count <= 800, (case["id"], count)

os.makedirs(CASES_DIR, exist_ok=True)
for case in CASES:
    with open(os.path.join(CASES_DIR, f"{case['id']}.in"), "w", encoding="utf-8") as handle:
        handle.write(case["_text"])

manifest_cases = []
for case in CASES:
    clean = {key: value for key, value in case.items() if not key.startswith("_")}
    manifest_cases.append(clean)
manifest = {
    "schema_version": "2.0",
    "task_id": "p408_vehicle_maintenance_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print(f"generated {len(CASES)} cases")
