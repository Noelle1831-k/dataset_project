"""Deterministic case generator for the BudgetOptimizer Model-B cohort.

Usage: python3 tests/gen_cases.py  (writes cases/*.in and manifest.json)
"""

import json
import os
import random

SEED = 7777
TASK_ID = "p236_budgetoptimizer"
ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")

STATIC_CASES = [
    (
        "01_smoke_basic",
        "smoke",
        "Create categories, record expenses and income, print a report and filter.",
        [
            "CATEGORY food 50000",
            "CATEGORY transport 20000",
            "EXPENSE food 1200 3",
            "EXPENSE food 800 4",
            "EXPENSE transport 5000 5",
            "INCOME 120000",
            "REPORT",
            "FILTER sort=util top=2",
            "EXIT",
        ],
    ),
    (
        "02_smoke_workflow",
        "smoke",
        "Multi-category workflow with overspending, leaderboard and QUIT.",
        [
            "CATEGORY rent 200000",
            "CATEGORY food 60000",
            "CATEGORY fun 10000",
            "INCOME 300000",
            "EXPENSE rent 200000 1",
            "EXPENSE food 15000 2",
            "EXPENSE food 30000 9",
            "EXPENSE fun 12000 10",
            "FILTER sort=spent",
            "REPORT",
            "LEADERBOARD top=3 metric=overspend",
            "QUIT",
        ],
    ),
    (
        "03_func_category",
        "functional",
        "Category creation including zero budget, large budget and duplicate rejection.",
        [
            "CATEGORY alpha 10000",
            "CATEGORY beta 0",
            "CATEGORY gamma 999999999",
            "CATEGORY alpha 20000",
            "CATEGORY alpha 1",
            "REPORT",
            "FILTER sort=name",
        ],
    ),
    (
        "04_func_expense",
        "functional",
        "Accumulating expenses, exact and overspent status transitions.",
        [
            "CATEGORY food 1000",
            "CATEGORY rent 5000",
            "EXPENSE food 100 1",
            "EXPENSE food 200 2",
            "EXPENSE food 700 3",
            "EXPENSE rent 6000 4",
            "EXPENSE rent 1 5",
            "FILTER cat=rent",
            "REPORT",
        ],
    ),
    (
        "05_func_income_update",
        "functional",
        "Income accumulation and repeated budget updates before and after spending.",
        [
            "INCOME 100000",
            "INCOME 25000",
            "CATEGORY food 40000",
            "UPDATE food 30000",
            "EXPENSE food 30000 7",
            "UPDATE food 20000",
            "UPDATE food 30000",
            "INCOME 1",
            "REPORT",
            "FILTER cat=food sort=name",
        ],
    ),
    (
        "06_func_remove",
        "functional",
        "Removing categories drops their expenses and makes later references unknown.",
        [
            "CATEGORY a 100",
            "CATEGORY b 200",
            "CATEGORY c 300",
            "EXPENSE a 50 1",
            "EXPENSE b 250 2",
            "REMOVE a",
            "REMOVE b",
            "FILTER",
            "REPORT",
            "REMOVE a",
        ],
    ),
    (
        "07_func_filter",
        "functional",
        "Range, status, name and sort predicates over a mixed category set.",
        [
            "CATEGORY alpha 1000",
            "CATEGORY beta 2000",
            "CATEGORY gamma 3000",
            "CATEGORY delta 4000",
            "EXPENSE alpha 500 1",
            "EXPENSE beta 2000 2",
            "EXPENSE gamma 3100 3",
            "EXPENSE delta 4000 4",
            "FILTER min=1500 max=3500 sort=spent",
            "FILTER status=over sort=util",
            "FILTER cat=beta",
            "FILTER sort=overspend top=2",
            "FILTER min=9999",
        ],
    ),
    (
        "08_func_leaderboard",
        "functional",
        "Leaderboard metrics with equal-value ties resolved by name.",
        [
            "CATEGORY a 1000",
            "CATEGORY b 1000",
            "CATEGORY c 2000",
            "CATEGORY d 500",
            "EXPENSE a 900 1",
            "EXPENSE b 900 2",
            "EXPENSE c 100 3",
            "EXPENSE d 1000 4",
            "LEADERBOARD",
            "LEADERBOARD top=2 metric=spent",
            "LEADERBOARD top=10 metric=util",
            "LEADERBOARD metric=overspend top=1",
        ],
    ),
    (
        "09_func_report",
        "functional",
        "Report statistics, median parity switch and five-row advice cap.",
        [
            "INCOME 100000",
            "CATEGORY a 1000",
            "CATEGORY b 2000",
            "CATEGORY c 3000",
            "CATEGORY d 4000",
            "CATEGORY e 5000",
            "CATEGORY f 6000",
            "CATEGORY g 7000",
            "EXPENSE a 1200 1",
            "EXPENSE b 2200 1",
            "EXPENSE c 3300 1",
            "EXPENSE d 4400 1",
            "EXPENSE e 5600 1",
            "EXPENSE f 6600 1",
            "EXPENSE g 7000 1",
            "REPORT",
            "REMOVE a",
            "EXPENSE b 1 2",
            "REPORT",
        ],
    ),
    (
        "10_func_rollback",
        "functional",
        "Chained rollbacks across expenses, categories and income.",
        [
            "INCOME 50000",
            "CATEGORY food 10000",
            "CATEGORY rent 20000",
            "EXPENSE food 3000 1",
            "EXPENSE rent 5000 2",
            "ROLLBACK steps=2",
            "FILTER",
            "EXPENSE food 1000 3",
            "INCOME 1000",
            "ROLLBACK steps=1",
            "REPORT",
            "ROLLBACK steps=2",
            "FILTER sort=name",
            "ROLLBACK steps=99",
        ],
    ),
    (
        "11_edge_empty",
        "boundary",
        "Empty registry queries and blank input lines.",
        [
            "",
            "   ",
            "REPORT",
            "FILTER",
            "LEADERBOARD",
            "FILTER status=over",
            "\t",
            "REPORT",
        ],
    ),
    (
        "12_edge_thresholds",
        "boundary",
        "Exact, one-below and one-above budget boundaries plus zero budget.",
        [
            "CATEGORY zero 0",
            "CATEGORY exact 1000",
            "CATEGORY under 1000",
            "CATEGORY over 1000",
            "EXPENSE exact 1000 1",
            "EXPENSE under 999 1",
            "EXPENSE over 1001 1",
            "FILTER min=999 max=1001 sort=spent",
            "FILTER status=exact",
            "FILTER status=under",
            "FILTER status=over",
            "LEADERBOARD top=5 metric=util",
            "REPORT",
            "EXPENSE zero 1 1",
            "FILTER status=over sort=util",
        ],
    ),
    (
        "13_edge_zero_neg_extremes",
        "boundary",
        "Negative values, maximum budget, maximum income and zero-budget utilization.",
        [
            "CATEGORY max 10000000000",
            "CATEGORY neg -1",
            "EXPENSE max 10000000000 31",
            "EXPENSE max 10000000000 32",
            "EXPENSE max -5 1",
            "INCOME 100000000000",
            "UPDATE max 0",
            "FILTER cat=max",
            "REPORT",
            "CATEGORY tiny 1",
            "EXPENSE tiny 2 1",
            "INCOME 0",
            "ROLLBACK steps=1",
        ],
    ),
    (
        "14_edge_single_and_ties",
        "boundary",
        "Single-category scans and fully-tied multi-key ordering.",
        [
            "CATEGORY solo 500",
            "FILTER",
            "FILTER top=1 sort=name",
            "EXPENSE solo 500 15",
            "FILTER status=exact",
            "LEADERBOARD top=3",
            "CATEGORY twin_a 100",
            "CATEGORY twin_b 100",
            "CATEGORY twin_c 100",
            "EXPENSE twin_a 150 1",
            "EXPENSE twin_b 150 2",
            "EXPENSE twin_c 150 3",
            "FILTER sort=overspend",
            "LEADERBOARD top=3 metric=overspend",
        ],
    ),
    (
        "15_cf_early_exits",
        "control_flow",
        "Lowercase quit short-circuits the loop and later commands are ignored.",
        [
            "CATEGORY food 100",
            "EXPENSE food 10 1",
            "FILTER",
            "quit",
            "CATEGORY never 5",
            "REPORT",
        ],
    ),
    (
        "16_cf_loop_continue_break",
        "control_flow",
        "Guard clauses and range guards continue the loop after errors.",
        [
            "CATEGORY a 100",
            "EXPENSE a 50 1",
            "FILTER min=200 max=100",
            "FILTER cat=missing",
            "CATEGORY b 200",
            "EXPENSE b 200 2",
            "FILTER status=exact",
            "FILTER min=1 max=1000 sort=util top=1",
            "ROLLBACK steps=0",
            "FILTER",
            "QUIT",
            "CATEGORY after 1",
        ],
    ),
    (
        "17_err_syntax_args",
        "error_handling",
        "Malformed verbs, arity, names, numbers and option keys each return a code.",
        [
            "NOPE",
            "CATEGORY",
            "CATEGORY onlyname",
            "CATEGORY bad$name 100",
            "CATEGORY ok notanumber",
            "CATEGORY ok 1.5",
            "CATEGORY ok -10",
            "EXPENSE nopeish 100 1",
            "FILTER cat",
            "FILTER cat=",
            "FILTER bogus=1",
            "FILTER sort=name sort=spent",
            "FILTER top=abc",
            "FILTER top=0",
            "FILTER top=101",
            "LEADERBOARD metric=bogus",
            "LEADERBOARD top=-2",
            "REPORT extra",
            "ROLLBACK",
            "ROLLBACK steps=abc",
            "ROLLBACK steps=1 steps=2",
            "CATEGORY ok 100",
            "EXPENSE ok 50 0",
            "EXPENSE ok 50 32",
            "INCOME 0",
            "INCOME -3",
            "INCOME abc",
        ],
    ),
    (
        "18_err_domain_recovery",
        "error_handling",
        "Domain errors are followed by valid mutations and deep rollbacks.",
        [
            "INCOME 5000",
            "CATEGORY food 1000",
            "EXPENSE food 200 1",
            "REMOVE food",
            "EXPENSE food 100 2",
            "CATEGORY food 900",
            "EXPENSE food 900 3",
            "UPDATE food 500",
            "EXPENSE food 100 4",
            "FILTER cat=food",
            "ROLLBACK steps=5",
            "REPORT",
            "ROLLBACK steps=1",
            "REMOVE ghost",
            "CATEGORY ghost 1",
            "FILTER sort=name",
            "ROLLBACK steps=3",
            "FILTER sort=name",
        ],
    ),
]


def gen_stress_scale():
    """Build a 600-command workload over pre-created categories."""
    rng = random.Random(SEED)
    names = ["cat_%02d" % index for index in range(1, 31)]
    sorts = ["name", "spent", "budget", "util", "overspend"]
    metrics = ["spent", "overspend", "util"]
    lines = []
    alive = []
    for name in names[:24]:
        lines.append("CATEGORY %s %d" % (name, rng.randrange(0, 9000)))
        alive.append(name)
    for _ in range(576):
        roll = rng.randrange(100)
        if roll < 58 and alive:
            name = alive[rng.randrange(len(alive))]
            lines.append(
                "EXPENSE %s %d %d" % (name, rng.randrange(1, 4000), rng.randrange(1, 32))
            )
        elif roll < 72:
            lines.append("INCOME %d" % rng.randrange(1, 50000))
        elif roll < 80 and alive:
            name = alive[rng.randrange(len(alive))]
            lines.append("UPDATE %s %d" % (name, rng.randrange(0, 12000)))
        elif roll < 86:
            lines.append(
                "FILTER sort=%s top=%d"
                % (sorts[rng.randrange(len(sorts))], rng.randrange(1, 11))
            )
        elif roll < 90:
            lines.append(
                "LEADERBOARD top=%d metric=%s"
                % (rng.randrange(1, 11), metrics[rng.randrange(len(metrics))])
            )
        elif roll < 94:
            lines.append("REPORT")
        elif alive:
            name = alive.pop(rng.randrange(len(alive)))
            lines.append("REMOVE %s" % name)
        else:
            lines.append("FILTER status=over")
    return lines


def gen_churn():
    """Build interleaved churn with an exact existence model for rollbacks."""
    rng = random.Random(SEED)
    pool = ["bud_%03d" % index for index in range(1, 121)]
    cursor = [0]
    exists = set()
    journal = []
    lines = []

    def record(name):
        journal.append((name, name in exists))

    def create():
        if cursor[0] >= len(pool):
            return None
        name = pool[cursor[0]]
        cursor[0] += 1
        record(name)
        exists.add(name)
        lines.append("CATEGORY %s %d" % (name, rng.randrange(0, 7000)))
        return name

    def rollback(steps):
        for _ in range(steps):
            name, was = journal.pop()
            if name is None:
                continue
            if was:
                exists.add(name)
            else:
                exists.discard(name)

    lines.append("INCOME 400000")
    journal.append((None, False))
    create()
    create()
    for cycle in range(58):
        if create() is None:
            break
        create()
        for name in sorted(exists)[:2]:
            lines.append(
                "EXPENSE %s %d %d" % (name, rng.randrange(1, 2500), rng.randrange(1, 29))
            )
            record(name)
        if exists:
            name = sorted(exists)[rng.randrange(len(exists))]
            lines.append("UPDATE %s %d" % (name, rng.randrange(0, 6000)))
            record(name)
        if exists and cycle % 2 == 0:
            name = sorted(exists)[0]
            lines.append("REMOVE %s" % name)
            record(name)
            exists.discard(name)
        steps = rng.randrange(1, 4)
        if len(journal) >= steps:
            lines.append("ROLLBACK steps=%d" % steps)
            rollback(steps)
        lines.append("FILTER status=over sort=util top=4")
        lines.append("LEADERBOARD top=3 metric=overspend")
        if cycle % 4 == 0:
            lines.append("REPORT")
    return lines


def write_case(case_id, tag, description, lines, manifest):
    """Write one ``.in`` file and append its manifest entry."""
    path = os.path.join(CASES_DIR, case_id + ".in")
    payload = "\n".join(lines) + "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(payload)
    manifest.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def write_manifest(manifest):
    document = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(document, handle, indent=2)
        handle.write("\n")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)

    def emit(case_id, tag, description, lines):
        write_case(case_id, tag, description, lines, manifest)

    manifest = []
    for case_id, tag, description, lines in STATIC_CASES:
        emit(case_id, tag, description, lines)
    emit("19_stress_scale", "stress", "600 deterministic commands over 30 categories", gen_stress_scale())
    emit(
        "20_stress_adversarial_churn",
        "stress",
        "Interleaved create, update, remove, rollback and query cycles",
        gen_churn(),
    )
    write_manifest(manifest)
    print("wrote %d cases" % len(manifest))


if __name__ == "__main__":
    main()
