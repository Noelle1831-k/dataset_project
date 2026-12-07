"""Deterministic case corpus generator for BudgetOptimizerLiteEZ (Model-B)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, description, lines):
    """Register one input line list and append its corpus descriptor."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_lines": lines,
    })


add("01_smoke_basic", "smoke", "Create, spend, filter and report one budget.", [
    "CREATE id=b1 cat=food limit=50000",
    "SPEND id=b1 amount=12500",
    "FILTER sort=usage",
    "REPORT",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Two-budget workflow with update, remove and rollback.", [
    "CREATE id=b1 cat=food limit=40000",
    "CREATE id=b2 cat=travel limit=60000",
    "SPEND id=b1 amount=8000",
    "SPEND id=b2 amount=45000",
    "UPDATE id=b1 limit=30000",
    "REMOVE id=b2",
    "FILTER",
    "ROLLBACK n=1",
    "REPORT",
    "QUIT",
])

add("03_func_lifecycle", "functional", "Full create/spend/update/filter/report lifecycle.", [
    "CREATE id=alpha cat=food limit=10000",
    "SPEND id=alpha amount=2500",
    "UPDATE id=alpha limit=20000",
    "FILTER id=ignored",
    "FILTER cat=food status=UNDER",
    "REPORT",
    "EXIT",
])
add("04_func_sorting_ties", "functional", "Usage sort uses ascending id as tie break.", [
    "CREATE id=zeta cat=food limit=10000",
    "CREATE id=alpha cat=food limit=10000",
    "CREATE id=mid cat=food limit=10000",
    "CREATE id=delta cat=travel limit=20000",
    "SPEND id=zeta amount=5000",
    "SPEND id=alpha amount=5000",
    "SPEND id=mid amount=5000",
    "SPEND id=delta amount=1000",
    "FILTER sort=usage order=desc top=3",
    "FILTER sort=usage order=asc",
    "FILTER cat=food sort=id order=desc",
    "EXIT",
])
add("05_func_rollback_chain", "functional", "Nested create, spend, update and remove undone in LIFO order.", [
    "CREATE id=r1 cat=food limit=30000",
    "CREATE id=r2 cat=travel limit=45000",
    "SPEND id=r1 amount=9000",
    "UPDATE id=r2 limit=50000",
    "REMOVE id=r1",
    "ROLLBACK n=2",
    "FILTER",
    "REPORT",
    "ROLLBACK n=3",
    "FILTER",
    "REPORT",
    "EXIT",
])
add("06_func_cross_state", "functional", "Updates and removal change later queries and rollback state.", [
    "CREATE id=x1 cat=home limit=8000",
    "CREATE id=x2 cat=home limit=12000",
    "SPEND id=x1 amount=7600",
    "SPEND id=x2 amount=11000",
    "UPDATE id=x1 limit=19000",
    "REMOVE id=x2",
    "FILTER cat=home",
    "ROLLBACK n=1",
    "FILTER status=NEAR sort=spent order=desc",
    "EXIT",
])
add("07_func_predicates", "functional", "Category, status and usage-range predicates compose.", [
    "CREATE id=p1 cat=food limit=10000",
    "CREATE id=p2 cat=food limit=10000",
    "CREATE id=p3 cat=fun limit=10000",
    "CREATE id=p4 cat=fun limit=10000",
    "SPEND id=p1 amount=2000",
    "SPEND id=p2 amount=9000",
    "SPEND id=p3 amount=9000",
    "SPEND id=p4 amount=18000",
    "FILTER cat=food min_usage=8000 max_usage=10000",
    "FILTER cat=fun status=OVER",
    "FILTER status=NEAR sort=limit order=desc top=2",
    "EXIT",
])
add("08_func_topk", "functional", "Leaderboard truncation reports matched count and sorted page.", [
    "CREATE id=k1 cat=saving limit=10000",
    "CREATE id=k2 cat=saving limit=10000",
    "CREATE id=k3 cat=saving limit=10000",
    "CREATE id=k4 cat=saving limit=10000",
    "CREATE id=k5 cat=saving limit=10000",
    "SPEND id=k1 amount=1000",
    "SPEND id=k2 amount=1000",
    "SPEND id=k3 amount=1000",
    "SPEND id=k4 amount=1000",
    "SPEND id=k5 amount=1000",
    "FILTER sort=usage order=desc top=1",
    "FILTER sort=limit order=desc top=2",
    "EXIT",
])
add("09_func_report_rollup", "functional", "Median, mean, P90 and aggregate usage rollups.", [
    "CREATE id=m1 cat=food limit=10000",
    "CREATE id=m2 cat=travel limit=20000",
    "CREATE id=m3 cat=home limit=40000",
    "SPEND id=m1 amount=2500",
    "SPEND id=m2 amount=15000",
    "SPEND id=m3 amount=60000",
    "REPORT",
    "UPDATE id=m3 limit=100000",
    "SPEND id=m3 amount=50000",
    "REPORT",
    "EXIT",
])
add("10_func_orders", "functional", "All sort keys in both directions with deterministic ties.", [
    "CREATE id=o1 cat=one limit=10000",
    "CREATE id=o2 cat=two limit=20000",
    "CREATE id=o3 cat=one limit=20000",
    "SPEND id=o1 amount=7000",
    "SPEND id=o2 amount=7000",
    "SPEND id=o3 amount=3000",
    "FILTER sort=spent order=desc",
    "FILTER sort=limit order=asc",
    "FILTER sort=id order=asc",
    "FILTER sort=id order=desc",
    "EXIT",
])

add("11_edge_empty", "boundary", "Empty registry report, filter and rollback behavior.", [
    "",
    "REPORT",
    "FILTER top=5",
    "ROLLBACK",
    "REMOVE id=none",
    "EXIT",
])
add("12_edge_thresholds", "boundary", "Exact usage sweep at 7999, 8000, 8001 and 10000 bp.", [
    "CREATE id=t1 cat=th limit=10000",
    "CREATE id=t2 cat=th limit=10000",
    "CREATE id=t3 cat=th limit=10000",
    "CREATE id=t4 cat=th limit=10000",
    "CREATE id=t5 cat=th limit=10000",
    "SPEND id=t1 amount=7999",
    "SPEND id=t2 amount=8000",
    "SPEND id=t3 amount=8001",
    "SPEND id=t4 amount=10000",
    "SPEND id=t5 amount=10001",
    "FILTER status=UNDER",
    "FILTER status=NEAR",
    "FILTER status=OVER",
    "FILTER min_usage=8000 max_usage=10000 sort=id",
    "REPORT",
    "EXIT",
])
add("13_edge_zero_neg_extremes", "boundary", "Zero, signed, overflow and maximum integer inputs.", [
    "CREATE id=x cat=c limit=0",
    "CREATE id=x cat=c limit=-1",
    "CREATE id=x cat=c limit=1000000001",
    "CREATE id=max cat=c limit=1000000000",
    "SPEND id=max amount=0",
    "SPEND id=max amount=1000000000",
    "UPDATE id=max limit=1",
    "FILTER min_usage=999999",
    "ROLLBACK n=0",
    "ROLLBACK n=2",
    "REPORT",
    "EXIT",
])
add("14_edge_single_ties", "boundary", "Single-row percentiles, tie ordering and top boundary.", [
    "CREATE id=only cat=x limit=10000",
    "SPEND id=only amount=1",
    "REPORT",
    "FILTER sort=usage order=desc top=1",
    "CREATE id=a cat=x limit=10000",
    "CREATE id=b cat=x limit=10000",
    "SPEND id=a amount=5000",
    "SPEND id=b amount=5000",
    "FILTER sort=usage order=desc top=1",
    "FILTER sort=usage order=asc top=2",
    "EXIT",
])

add("15_cf_early_exits", "control_flow", "EXIT stops the loop; trailing input is not evaluated.", [
    "CREATE id=e1 cat=x limit=10000",
    "SPEND id=e1 amount=5000",
    "REPORT",
    "EXIT trailing=1",
    "CREATE id=e2 cat=x limit=10000",
    "REPORT",
])
add("16_cf_continue_break", "control_flow", "Blank lines and recoverable errors continue the loop.", [
    "",
    "CREATE id=f1 cat=x limit=10000",
    "BOGUS",
    "SPEND id=missing amount=1",
    "",
    "SPEND id=f1 amount=8500",
    "FILTER status=NEAR top=1",
    "FILTER status=OVER",
    "ROLLBACK n=1",
    "REPORT",
    "EXIT",
])

add("17_err_syntax_args", "error_handling", "Unknown, duplicate, missing and malformed arguments recover.", [
    "CREATE id=b1 cat=food limit=10000 extra=1",
    "CREATE id=b1 id=b1 cat=food limit=1",
    "CREAT id=b1 cat=food limit=1",
    "CREATE =b1 cat=food limit=1",
    "CREATE id=b1 cat=food",
    "CREATE id=b1 cat=food limit=abc",
    "CREATE id=b1 cat=food limit=1",
    "SPEND id=b1",
    "SPEND id=b1 amount=-5",
    "SPEND id=b1 amount=5000",
    "EXIT",
])
add("18_err_domain_recovery", "error_handling", "Duplicate/missing entities and rollback ranges recover.", [
    "CREATE id=d1 cat=food limit=10000",
    "CREATE id=d1 cat=home limit=5000",
    "SPEND id=ghost amount=1000",
    "UPDATE id=ghost limit=2000",
    "REMOVE id=ghost",
    "ROLLBACK n=1",
    "SPEND id=d1 amount=9000",
    "REMOVE id=d1",
    "ROLLBACK n=4",
    "ROLLBACK n=3",
    "REPORT",
    "EXIT",
])

rng = random.Random(7777)
stress = []
for index in range(80):
    ident = f"s{index:03d}"
    category = ["food", "travel", "home", "fun"][index % 4]
    limit = rng.randint(2000, 50000)
    stress.append(f"CREATE id={ident} cat={category} limit={limit}")
for _ in range(540):
    ident = f"s{rng.randrange(80):03d}"
    amount = rng.randint(1, 3000)
    stress.append(f"SPEND id={ident} amount={amount}")
for _ in range(4):
    stress.append(f"SPEND id=ghost{rng.randrange(10)} amount=100")
for _ in range(15):
    form = rng.choice(["FILTER", "FILTER sort=usage order=desc top=3",
                       "FILTER status=OVER", "FILTER sort=spent order=asc top=8"])
    stress.append(form)
for _ in range(8):
    stress.append("REPORT")
for _ in range(2):
    stress.append("ROLLBACK n=5")
stress.append("REPORT")
stress.append("EXIT")
add("19_stress_scale", "stress", "650 deterministic commands over an 80-budget registry.", stress)

churn = []
alive = []
for round_no in range(35):
    ident = f"c{round_no:03d}"
    cat = ["food", "travel", "home"][round_no % 3]
    churn.append(f"CREATE id={ident} cat={cat} limit={10000 + round_no * 500}")
    if round_no % 3 == 0 and alive:
        churn.append(f"CREATE id={alive[-1]} cat={cat} limit=9000")
    target = alive[-1] if alive else ident
    churn.append(f"SPEND id={target} amount={1000 + round_no * 123}")
    churn.append(f"UPDATE id={target} limit={15000 + round_no * 777}")
    churn.append(f"FILTER cat={cat} sort=usage order=desc top=2")
    churn.append("ROLLBACK n=2")
    if round_no % 4 == 0:
        churn.append("REPORT")
    if round_no % 5 == 0 and len(alive) > 2:
        victim = alive.pop(0)
        churn.append(f"REMOVE id={victim}")
    alive.append(ident)
churn.append("REPORT")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/spend/remove/rollback churn.", churn)

CASES_DIR = ROOT / "cases"
CASES_DIR.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for item in CASES:
    lines = item.pop("_lines")
    (ROOT / item["in_file"]).write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest_cases.append(item)
manifest = {
    "schema_version": "2.0",
    "task_id": "p452_budgetoptimizerliteez",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(manifest_cases)} cases")
