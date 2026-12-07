"""Generate deterministic retail simulator cases and the strict manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def emit(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    content = "\n".join(lines)
    if not content.endswith("\n"):
        content += "\n"
    (CASES / (case_id + ".in")).write_text(content, encoding="utf-8")
    cases.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/{}.in".format(case_id),
            "out_file": "cases/{}.out".format(case_id),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


cases = []

emit(
    "01_smoke_basic",
    "smoke",
    "Initialize, list two products and inspect a default filter.",
    [
        "INIT capital=250000 reputation=800",
        "OPEN sku=MILK price=350 cost=220 stock=40",
        "OPEN sku=BREAD price=500 cost=300 stock=25",
        "FILTER",
        "REPORT top=2",
        "QUIT",
    ],
)

emit(
    "02_smoke_workflow",
    "smoke",
    "Exercise all seven commands in one short session.",
    [
        "INIT capital=500000 reputation=1200",
        "OPEN sku=COLA price=250 cost=150 stock=80",
        "OPEN sku=CHIPS price=450 cost=300 stock=30",
        "UPDATE sku=COLA price=275 stock=90",
        "STEP ticks=2",
        "FILTER sort=margin limit=2",
        "REPORT top=2",
        "ROLLBACK steps=1",
        "REPORT top=1",
        "EXIT",
    ],
)

emit(
    "03_func_init_open",
    "functional",
    "Opening capital settlement, equity and initial product listing.",
    [
        "INIT capital=100000 reputation=500",
        "OPEN sku=A1 price=1200 cost=800 stock=20",
        "OPEN sku=B2 price=500 cost=400 stock=50",
        "OPEN sku=C3 price=100 cost=0 stock=5",
        "FILTER sort=sku",
        "REPORT top=3",
        "EXIT",
    ],
)

emit(
    "04_func_update_price",
    "functional",
    "Price-only and combined price/stock updates settle inventory.",
    [
        "INIT capital=300000 reputation=900",
        "OPEN sku=SHIRT price=2500 cost=1400 stock=30",
        "OPEN sku=CAP price=1200 cost=700 stock=15",
        "UPDATE sku=SHIRT price=1999",
        "UPDATE sku=SHIRT stock=40",
        "UPDATE sku=CAP price=999 stock=10",
        "FILTER sort=price",
        "REPORT top=2",
        "EXIT",
    ],
)

emit(
    "05_func_step_sales",
    "functional",
    "Demand, sales cap, revenue and reputation accumulation.",
    [
        "INIT capital=400000 reputation=3200",
        "OPEN sku=SOAP price=300 cost=180 stock=12",
        "OPEN sku=TOWEL price=900 cost=500 stock=8",
        "STEP ticks=1",
        "STEP ticks=4",
        "FILTER sort=sold limit=3",
        "REPORT top=2",
        "EXIT",
    ],
)

emit(
    "06_func_filter_sort",
    "functional",
    "Every filter predicate and each supported sort mode.",
    [
        "INIT capital=900000 reputation=1500",
        "OPEN sku=P1 price=100 cost=80 stock=1",
        "OPEN sku=P2 price=200 cost=100 stock=20",
        "OPEN sku=P3 price=300 cost=300 stock=30",
        "OPEN sku=P4 price=400 cost=100 stock=40",
        "STEP ticks=2",
        "FILTER min_price=200 max_price=400",
        "FILTER min_stock=2 max_stock=30 sort=stock limit=3",
        "FILTER sort=sold",
        "FILTER sort=margin",
        "FILTER sort=price limit=1",
        "EXIT",
    ],
)

emit(
    "07_func_report_kpi",
    "functional",
    "Report totals and KPI medians after asymmetric sales.",
    [
        "INIT capital=750000 reputation=2400",
        "OPEN sku=LOW price=100 cost=50 stock=10",
        "OPEN sku=MID price=300 cost=100 stock=10",
        "OPEN sku=HIGH price=900 cost=300 stock=10",
        "STEP ticks=3",
        "REPORT top=0",
        "REPORT top=3",
        "QUIT",
    ],
)

emit(
    "08_func_rollback_chain",
    "functional",
    "Successive rollbacks truncate the undo branch correctly.",
    [
        "INIT capital=600000 reputation=1000",
        "OPEN sku=R1 price=500 cost=300 stock=20",
        "STEP ticks=2",
        "OPEN sku=R2 price=700 cost=400 stock=10",
        "UPDATE sku=R1 price=450 stock=30",
        "REPORT top=2",
        "ROLLBACK steps=2",
        "REPORT top=2",
        "STEP ticks=1",
        "ROLLBACK",
        "FILTER sort=sku",
        "EXIT",
    ],
)

emit(
    "09_func_tiebreak_limit",
    "functional",
    "Stable SKU ties, limits and top product ordering.",
    [
        "INIT capital=300000 reputation=1000",
        "OPEN sku=B price=500 cost=300 stock=10",
        "OPEN sku=A price=500 cost=300 stock=10",
        "OPEN sku=C price=500 cost=300 stock=10",
        "UPDATE sku=A stock=12",
        "UPDATE sku=B stock=12",
        "STEP ticks=1",
        "FILTER sort=price limit=2",
        "FILTER sort=stock limit=2",
        "REPORT top=10",
        "EXIT",
    ],
)

emit(
    "10_func_cross_command",
    "functional",
    "Interleave updates, ticks, filters and reports.",
    [
        "INIT capital=1000000 reputation=4500",
        "OPEN sku=TV price=40000 cost=30000 stock=5",
        "OPEN sku=CABLE price=2000 cost=900 stock=25",
        "STEP ticks=2",
        "UPDATE sku=TV price=38000 stock=7",
        "FILTER min_stock=5 sort=margin",
        "STEP ticks=1",
        "REPORT top=2",
        "ROLLBACK steps=2",
        "STEP ticks=1",
        "FILTER sort=sold",
        "REPORT top=1",
        "EXIT",
    ],
)

emit(
    "11_edge_empty",
    "boundary",
    "Empty registry reports, zero-result filters and top zero.",
    [
        "INIT capital=0 reputation=0",
        "FILTER",
        "REPORT",
        "FILTER min_price=1",
        "REPORT top=0",
        "EXIT",
    ],
)

emit(
    "12_edge_thresholds",
    "boundary",
    "Exact inclusive filter and field boundary sweeps.",
    [
        "INIT capital=0 reputation=0",
        "OPEN sku=ZERO price=1 cost=0 stock=0",
        "FILTER min_price=1 max_price=1",
        "UPDATE sku=ZERO stock=1",
        "FILTER min_stock=1 max_stock=1",
        "FILTER min_stock=2",
        "STEP ticks=1",
        "FILTER min_stock=0 max_stock=0",
        "REPORT top=0",
        "FILTER limit=1",
        "EXIT",
    ],
)

emit(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero valid values, rejection of negatives and maximum capital.",
    [
        "INIT capital=0 reputation=0",
        "INIT capital=-1 reputation=0",
        "INIT capital=0 reputation=10001",
        "INIT capital=1000000000000000 reputation=10000",
        "OPEN sku=MAX price=1000000 cost=1000000 stock=100000",
        "OPEN sku=FREE price=1 cost=0 stock=100000",
        "STEP ticks=1",
        "REPORT top=1",
        "UPDATE sku=FREE stock=0",
        "FILTER sort=stock",
        "EXIT",
    ],
)

emit(
    "14_edge_single_and_ties",
    "boundary",
    "Single-product statistics and equal-key tie breaking.",
    [
        "INIT capital=12345 reputation=1",
        "OPEN sku=ONE price=1 cost=0 stock=1",
        "FILTER",
        "REPORT",
        "STEP ticks=1",
        "REPORT top=1",
        "OPEN sku=T2 price=300 cost=100 stock=9",
        "OPEN sku=T1 price=300 cost=100 stock=9",
        "FILTER sort=price",
        "FILTER sort=margin",
        "EXIT",
    ],
)

emit(
    "15_cf_early_exits",
    "control_flow",
    "Blank lines are skipped and EXIT short-circuits later commands.",
    [
        "",
        "INIT capital=1000 reputation=10",
        "OPEN sku=E1 price=100 cost=50 stock=1",
        "",
        "EXIT",
        "INIT capital=999999 reputation=9999",
        "OPEN sku=LATE price=999 cost=1 stock=99",
        "STEP ticks=99",
    ],
)

emit(
    "16_cf_loop_continue_break",
    "control_flow",
    "Repeated scans with zero results, limits and an explicit QUIT.",
    [
        "INIT capital=10000 reputation=100",
        "OPEN sku=L1 price=100 cost=90 stock=1",
        "OPEN sku=L2 price=200 cost=180 stock=2",
        "FILTER min_price=10000",
        "FILTER min_price=10000",
        "STEP ticks=1",
        "FILTER min_stock=10",
        "FILTER limit=1",
        "REPORT top=1",
        "QUIT",
        "STEP ticks=10",
    ],
)

emit(
    "17_err_syntax_args",
    "error_handling",
    "Syntax, type, range and missing-key failures before recovery.",
    [
        "INIT capital=100000 reputation=500 extra=1",
        "INIT capital=100000",
        "OPEN sku=A1 price=100 cost=50 stock=5",
        "OPEN sku=A1 price=100 cost=50 stock=5",
        "OPEN sku=A1 price=abc cost=50 stock=5",
        "OPEN sku=A1 price=0 cost=50 stock=5",
        "OPEN sku=A1 price=100 cost=50 stock=5",
        "UPDATE sku=A1",
        "UPDATE sku=A1 price=200 unknown=1",
        "STEP ticks=-1",
        "ROLLBACK steps=0",
        "ROLLBACK steps=9",
        "FILTER sort=unknown",
        "FILTER min_price=10 max_price=5",
        "FILTER limit=0",
        "FILTER bad_key=1",
        "REPORT top=11",
        "REPORT",
        "EXIT",
    ],
)

emit(
    "18_err_domain_recovery",
    "error_handling",
    "Pre-init guards, missing IDs, capital failure and clean recovery.",
    [
        "FILTER",
        "OPEN sku=X price=100 cost=50 stock=5",
        "STEP ticks=1",
        "REPORT",
        "NOPE key=1",
        "INIT capital=1000 reputation=100",
        "OPEN sku=X price=100 cost=50 stock=5",
        "OPEN sku=X price=100 cost=50 stock=5",
        "OPEN sku=Y price=100 cost=50 stock=100",
        "UPDATE sku=Z price=100",
        "UPDATE sku=X stock=100",
        "STEP ticks=2",
        "ROLLBACK steps=3",
        "ROLLBACK",
        "FILTER sort=sku",
        "REPORT top=1",
        "EXIT",
    ],
)

stress = [
    "INIT capital=999999999 reputation=5000",
    "OPEN sku=OUT price=0 cost=0 stock=0",
]
for index in range(36):
    sku = "S{:02d}".format(index)
    price = 200 + (index * 137) % 1800
    cost = max(1, price * (45 + index % 20) // 100)
    stock = 15 + (index * 11) % 70
    stress.append(
        "OPEN sku={} price={} cost={} stock={}".format(sku, price, cost, stock)
    )
for cycle in range(120):
    sku = "S{:02d}".format((cycle * 7) % 36)
    if cycle % 3 == 0:
        stress.append("UPDATE sku={} price={}".format(sku, 250 + cycle % 1700))
    elif cycle % 3 == 1:
        stress.append("UPDATE sku={} stock={}".format(sku, 10 + cycle % 90))
    else:
        stress.append("STEP ticks=1")
    if cycle % 10 == 0:
        stress.append("FILTER sort=stock limit=5")
    if cycle % 17 == 0:
        stress.append("REPORT top=3")
    if cycle % 29 == 0 and cycle > 0:
        stress.append("ROLLBACK steps=1")
stress.extend(["FILTER sort=margin limit=10", "REPORT top=5", "EXIT"])

emit(
    "19_stress_scale",
    "stress",
    "Six-hundred-plus deterministic commands across the full table.",
    stress,
)

churn = ["INIT capital=1000000 reputation=2500"]
churn.extend(
    [
        "OPEN sku=A price=1000 cost=600 stock=50",
        "OPEN sku=B price=500 cost=250 stock=50",
        "OPEN sku=C price=1500 cost=1000 stock=50",
    ]
)
for cycle in range(150):
    sku = "ABCD"[(cycle * 3) % 4]
    if sku == "D":
        price = 300 + RNG.randrange(0, 900)
        cost = 100 + RNG.randrange(0, 500)
        stock = RNG.randrange(0, 80)
        churn.append(
            "OPEN sku=D{:02d} price={} cost={} stock={}".format(
                cycle, price, cost, stock
            )
        )
    elif cycle % 5 == 0:
        churn.append("UPDATE sku={} stock=0".format(sku))
    elif cycle % 7 == 0:
        churn.append("ROLLBACK steps=1")
    else:
        churn.append("STEP ticks=1")
    if cycle % 4 == 0:
        churn.append("FILTER sort=sold limit=3")
    if cycle % 13 == 0:
        churn.append("REPORT top=2")
    if cycle % 19 == 0:
        churn.append("UPDATE sku={} price={}".format(sku, 400 + cycle % 1100))
churn.extend(["FILTER", "REPORT top=3", "QUIT"])

emit(
    "20_stress_adversarial_churn",
    "stress",
    "Interleaved create, stock-out, rollback and query churn.",
    churn,
)

manifest = {
    "schema_version": "2.0",
    "task_id": "p069_retail_simulator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated", len(cases), "cases")
