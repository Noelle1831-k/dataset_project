"""Deterministic case generator for the SavingsPlanner Model-B suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 7777
TASK_ID = "p427_savingsplanner"
TIMEOUT_MS = 2000

CASES = []
SORTS = ("progress", "gap", "due", "id")
CATS = ("salary", "bonus", "rent", "food", "fuel", "misc", "gift", "tuition")


def add(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": TIMEOUT_MS,
        "description": description,
        "lines": lines,
    })


def smoke():
    add("01_smoke_basic", "smoke", "One income, one expense, one goal and a fund.",
        ["INCOME id=i1 amount=250000 category=salary",
         "EXPENSE id=e1 amount=80000 category=food",
         "GOAL id=g1 target=500000 due=90",
         "FUND id=g1 amount=125000",
         "REPORT id=g1",
         "REPORT scope=all"])
    add("02_smoke_workflow", "smoke", "Two goals, over-funding and a leaderboard.",
        ["GOAL id=g_rent target=1200000 due=30",
         "GOAL id=g_trip target=800000 due=180",
         "FUND id=g_rent amount=400000",
         "FUND id=g_trip amount=800000",
         "LEADERBOARD sort=progress top=2",
         "REPORT scope=goals"])


def functional():
    add("03_func_income_expense", "functional",
        "Category rollups with an exact tie resolved by name.",
        ["INCOME id=i_a amount=100000 category=salary",
         "INCOME id=i_b amount=50000 category=bonus",
         "EXPENSE id=e_a amount=30000 category=rent",
         "EXPENSE id=e_b amount=25000 category=food",
         "EXPENSE id=e_c amount=5000 category=food",
         "REPORT scope=all"])
    add("04_func_goal_lifecycle", "functional",
        "A goal passes IDLE -> ACTIVE -> COMPLETE -> over-funded.",
        ["GOAL id=gA target=300000 due=45",
         "REPORT id=gA",
         "FUND id=gA amount=100000",
         "REPORT id=gA",
         "FUND id=gA amount=200000",
         "REPORT id=gA",
         "FUND id=gA amount=50000",
         "REPORT id=gA"])
    add("05_func_fund_alerts", "functional",
        "Threshold alerts fire once per crossing across two goals.",
        ["GOAL id=g1 target=10000 due=10",
         "GOAL id=g2 target=100000 due=20",
         "FUND id=g1 amount=4999",
         "FUND id=g1 amount=1",
         "FUND id=g1 amount=1",
         "FUND id=g1 amount=3999",
         "FUND id=g2 amount=50000",
         "FUND id=g2 amount=90000",
         "LEADERBOARD sort=progress top=3"])
    add("06_func_report_aggregate", "functional",
        "Even-sized median and mean over mixed progress goals.",
        ["GOAL id=a target=100000 due=5",
         "GOAL id=b target=200000 due=7",
         "GOAL id=c target=400000 due=9",
         "GOAL id=d target=500000 due=11",
         "FUND id=a amount=100000",
         "FUND id=b amount=50000",
         "FUND id=c amount=100000",
         "FUND id=d amount=500000",
         "REPORT scope=all",
         "REPORT id=b"])
    add("07_func_leaderboard_sort", "functional",
        "Every sort mode over one shared goal population.",
        ["GOAL id=gA target=100000 due=40",
         "GOAL id=gB target=400000 due=10",
         "GOAL id=gC target=200000 due=70",
         "FUND id=gA amount=25000",
         "FUND id=gB amount=380000",
         "FUND id=gC amount=200000",
         "LEADERBOARD sort=progress top=3",
         "LEADERBOARD sort=gap top=3",
         "LEADERBOARD sort=due top=3",
         "LEADERBOARD sort=id top=3"])
    add("08_func_leaderboard_filters", "functional",
        "Status equality, basis-point floors and top truncation.",
        ["GOAL id=fA target=10000 due=1",
         "GOAL id=fB target=10000 due=2",
         "GOAL id=fC target=10000 due=3",
         "GOAL id=fD target=10000 due=4",
         "FUND id=fA amount=10000",
         "FUND id=fB amount=1",
         "FUND id=fC amount=6000",
         "FUND id=fD amount=9000",
         "LEADERBOARD sort=progress top=2 status=ACTIVE",
         "LEADERBOARD sort=progress top=9 min_bp=6000",
         "LEADERBOARD sort=progress top=99 min_bp=10000",
         "LEADERBOARD sort=gap top=4 status=COMPLETE"])
    add("09_func_rollback_chain", "functional",
        "Two-step rollback removes a goal and its funding.",
        ["INCOME id=t1 amount=100000 category=salary",
         "GOAL id=g1 target=200000 due=30",
         "FUND id=g1 amount=50000",
         "ROLLBACK n=2",
         "REPORT scope=all",
         "LEADERBOARD sort=progress top=5"])
    add("10_func_rollback_then_state", "functional",
        "Mixed rollback depths then continued mutation.",
        ["INCOME id=t1 amount=100000 category=salary",
         "EXPENSE id=t2 amount=40000 category=rent",
         "GOAL id=g1 target=200000 due=30",
         "FUND id=g1 amount=50000",
         "FUND id=g1 amount=25000",
         "ROLLBACK n=1",
         "FUND id=g1 amount=75000",
         "REPORT scope=all",
         "ROLLBACK n=3",
         "INCOME id=t3 amount=12345 category=bonus",
         "REPORT scope=all"])
    add("21_func_median_even", "functional",
        "Six goals give an even median with floor averaging.",
        ["GOAL id=m0 target=1000 due=1",
         "GOAL id=m1 target=1000 due=2",
         "GOAL id=m2 target=1000 due=3",
         "GOAL id=m3 target=1000 due=4",
         "GOAL id=m4 target=1000 due=5",
         "GOAL id=m5 target=1000 due=6",
         "FUND id=m1 amount=100",
         "FUND id=m2 amount=200",
         "FUND id=m3 amount=300",
         "FUND id=m4 amount=400",
         "FUND id=m5 amount=500",
         "REPORT scope=all",
         "LEADERBOARD sort=progress top=6"])


def boundary():
    add("11_edge_empty", "boundary", "Blank and whitespace-only lines are ignored.",
        ["", "   ", "INCOME id=z1 amount=1 category=x", "\t", "",
         "REPORT scope=all"])
    add("12_edge_thresholds", "boundary",
        "Exact alert boundaries 4999/5000/5001 and 8999/9000/9001.",
        ["GOAL id=b1 target=10000 due=1",
         "GOAL id=b2 target=20000 due=2",
         "FUND id=b1 amount=4999",
         "FUND id=b1 amount=1",
         "FUND id=b1 amount=1",
         "FUND id=b1 amount=3999",
         "FUND id=b1 amount=1",
         "FUND id=b1 amount=1",
         "FUND id=b2 amount=8999",
         "FUND id=b2 amount=1",
         "FUND id=b2 amount=1",
         "FUND id=b2 amount=1000",
         "REPORT scope=all"])
    add("13_edge_zero_neg_extremes", "boundary",
        "Zero, negative, overflowing and over-wide amounts are rejected.",
        ["INCOME id=z0 amount=0 category=x",
         "INCOME id=z1 amount=-500 category=x",
         "EXPENSE id=z2 amount=999999999999999 category=x",
         "GOAL id=zg1 target=0 due=0",
         "GOAL id=zg2 target=1000 due=-1",
         "INCOME id=z3 amount=9223372036854775808 category=x",
         "INCOME id=z4 amount=9223372036854775807 category=x",
         "INCOME id=z5 amount=1000 category=x",
         "EXPENSE id=z6 amount=5000 category=x",
         "REPORT scope=all",
         "GOAL id=zg3 target=1000 due=0",
         "REPORT id=zg3",
         "LEADERBOARD sort=progress top=1 min_bp=0"])
    add("14_edge_single_and_ties", "boundary",
        "Identical progress, gap and due values collapse onto id order.",
        ["GOAL id=t1 target=100000 due=50",
         "GOAL id=t2 target=100000 due=50",
         "GOAL id=t3 target=100000 due=50",
         "FUND id=t1 amount=25000",
         "FUND id=t2 amount=25000",
         "FUND id=t3 amount=25000",
         "LEADERBOARD sort=progress top=3",
         "LEADERBOARD sort=gap top=3",
         "LEADERBOARD sort=due top=3",
         "LEADERBOARD sort=id top=2"])
    add("22_edge_top_and_range", "boundary",
        "Empty populations, oversized top and saturated min_bp.",
        ["LEADERBOARD sort=progress top=100",
         "REPORT scope=all",
         "GOAL id=s1 target=500 due=7",
         "FUND id=s1 amount=499",
         "LEADERBOARD sort=progress top=100 min_bp=10000",
         "LEADERBOARD sort=progress top=1 min_bp=10000",
         "LEADERBOARD sort=gap top=1 status=IDLE",
         "ROLLBACK n=1",
         "REPORT id=s1"])


def control_flow():
    add("15_cf_early_exits", "control_flow",
        "EXIT stops the loop and trailing commands never execute.",
        ["INCOME id=c1 amount=1000 category=a",
         "GOAL id=cg1 target=2000 due=3",
         "EXIT",
         "INCOME id=c2 amount=999 category=a",
         "GOAL id=cg2 target=999 due=9",
         "REPORT scope=all"])
    add("16_cf_loop_continue_break", "control_flow",
        "Alternating errors and valid work prove continue-based recovery.",
        ["INCOME id=k1 amount=abc category=a",
         "INCOME id=k2 amount=2500 category=a",
         "REPORT",
         "REPORT id=missing",
         "LEADERBOARD sort=nope top=1",
         "LEADERBOARD sort=progress top=0",
         "ROLLBACK n=abc",
         "ROLLBACK n=0",
         "GOAL id=kg1 target=5000 due=4",
         "FUND id=kg1 amount=5000",
         "ROLLBACK n=2",
         "LEADERBOARD sort=progress top=1",
         "QUIT",
         "INCOME id=k9 amount=1 category=a"])


def errors():
    add("17_err_syntax_args", "error_handling",
        "Unknown verbs, missing keys, duplicate keys and surplus args.",
        ["bogus id=1",
         "INCOME",
         "INCOME id",
         "INCOME id= amount=1 category=a",
         "INCOME id=x1 id=x2 amount=1 category=a",
         "INCOME ID=x1 amount=1 category=a",
         "INCOME id=x1 amount=1 category=a extra=1",
         "INCOME id=x1 amount=1",
         "GOAL id=g1 target=100",
         "REPORT id=g1 scope=all",
         "LEADERBOARD top=1"])
    add("18_err_domain_recovery", "error_handling",
        "NO_HISTORY, DUP_ID, NOT_FOUND and RANGE each followed by valid work.",
        ["ROLLBACK n=1",
         "GOAL id=g1 target=1000 due=1",
         "GOAL id=g1 target=2000 due=2",
         "FUND id=missing amount=10",
         "FUND id=g1 amount=0",
         "REPORT id=missing",
         "INCOME id=t1 amount=5000 category=pay",
         "FUND id=g1 amount=1000",
         "REPORT id=g1",
         "LEADERBOARD top=5 sort=progress"])


def stress():
    rng = random.Random(SEED)
    lines = []
    targets = []
    for index in range(60):
        amount = rng.randrange(1000, 500001)
        lines.append("INCOME id=inc%02d amount=%d category=%s"
                     % (index, amount, CATS[index % len(CATS)]))
    for index in range(40):
        amount = rng.randrange(500, 200001)
        lines.append("EXPENSE id=exp%02d amount=%d category=%s"
                     % (index, amount, CATS[(index + 3) % len(CATS)]))
    for index in range(80):
        target = rng.randrange(10000, 2000001)
        targets.append(target)
        lines.append("GOAL id=goal%02d target=%d due=%d"
                     % (index, target, rng.randrange(0, 400)))
    for index in range(80):
        for _ in range(3):
            lines.append("FUND id=goal%02d amount=%d"
                         % (index, rng.randrange(500, targets[index] // 2 + 1)))
    for index in range(80):
        lines.append("REPORT id=goal%02d" % index)
    for index in range(20):
        lines.append("LEADERBOARD sort=%s top=%d"
                     % (SORTS[index % len(SORTS)], rng.randrange(1, 11)))
    for index in range(10):
        lines.append("REPORT scope=%s" % ("all" if index % 2 == 0 else "goals"))
    for index in range(5):
        lines.append("ROLLBACK n=%d" % rng.randrange(1, 3))
    for index in range(5):
        lines.append("REPORT id=goal%02d" % (79 - index))
    add("19_stress_scale", "stress",
        "Sixty incomes, forty expenses, eighty goals and 240 funds.",
        lines)
    churn = []
    for step in range(48):
        goal_id = "ch%02d" % (step % 12)
        churn.append("INCOME id=ci%02d amount=%d category=%s"
                     % (step, rng.randrange(500, 90001),
                        CATS[step % len(CATS)]))
        churn.append("GOAL id=%s target=%d due=%d"
                     % (goal_id, rng.randrange(5000, 300001),
                        rng.randrange(0, 365)))
        for _ in range(2):
            churn.append("FUND id=%s amount=%d"
                         % (goal_id, rng.randrange(100, 200001)))
            churn.append("REPORT id=%s" % goal_id)
            churn.append("LEADERBOARD sort=%s top=3"
                         % rng.choice(SORTS))
        if step % 3 == 0:
            churn.append("ROLLBACK n=%d" % rng.randrange(1, 4))
        if step % 4 == 0:
            churn.append("EXPENSE id=ce%02d amount=%d category=misc"
                         % (step, rng.randrange(100, 40001)))
        if step % 5 == 0:
            churn.append("INCOME id=ci%02d amount=1 category=x" % step)
    add("20_stress_adversarial_churn", "stress",
        "Interleaved create/fund/report/rollback cycles across twelve ids.",
        churn)


def build():
    smoke()
    functional()
    boundary()
    control_flow()
    errors()
    stress()


def materialize():
    build()
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    cases = []
    for entry in CASES:
        body = "\n".join(entry["lines"]) + "\n"
        path = os.path.join(HERE, entry["in_file"])
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append({key: entry[key] for key in
                      ("id", "tag", "in_file", "out_file",
                       "expected_exit_code", "timeout_ms", "description")})
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": TIMEOUT_MS,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(cases)


if __name__ == "__main__":
    total = materialize()
    print("generated %d cases" % total)
