"""Deterministic generator for the Financial Scheduler conformance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777
TASK_ID = "p444_financial_scheduler"


def register(i, kind="expense", name=None, amount=10000, day=1, cycle="monthly",
             month=None, status=None):
    text = "REGISTER id={} kind={} name={} amount={} day={} cycle={}".format(
        i, kind, name or ("item" + i[1:]), amount, day, cycle)
    if month is not None:
        text += " month={}".format(month)
    if status is not None:
        text += " status={}".format(status)
    return text


def update(i, field, value):
    return "UPDATE id={} field={} value={}".format(i, field, value)


def remove(i):
    return "REMOVE id={}".format(i)


def rollback(n):
    return "ROLLBACK n={}".format(n)


def report(month, horizon, budget):
    return "REPORT month={} horizon={} budget={}".format(month, horizon, budget)


def build_static():
    cases = []

    cases.append(("01_smoke_basic", "smoke", [
        "# basic schedule registration and listing",
        register("salary", "income", "Paycheck", 500000, 1),
        register("rent", "expense", "Rent", 180000, 5),
        "",
        "FILTER sort=amount order=desc",
        report(3, 10, 400000),
    ], "Two registrations followed by a sorted listing and a report."))

    cases.append(("02_smoke_workflow", "smoke", [
        register("pay", "income", "Salary", 700000, 2),
        register("bill", "expense", "Electric", 95000, 9),
        register("sub", "expense", "Streaming", 15000, 17),
        update("bill", "amount", "110000"),
        remove("sub"),
        "FILTER kind=expense sort=amount order=desc",
        "LEADERBOARD k=2",
        rollback(1),
        "FILTER",
        report(4, 20, 500000),
    ], "Full lifecycle: create, update, remove, filter, rank, rollback."))

    cases.append(("03_func_register_variants", "functional", [
        register("m1", "income", "WeeklyPay", 250000, 4),
        register("m2", "expense", "Insurance", 60000, 12, "once", 7),
        register("m3", "expense", "Gym", 4000, 28, "monthly", None, "suspended"),
        register("m4", "income", "Bonus", 900000, 31, "once", 12, "active"),
        "REGISTER id=m5 kind=expense name=Food amount=30000 day=3 cycle=monthly month=4",
        "REGISTER id=m6 kind=expense name=Fee amount=5000 day=9 cycle=once",
        "REGISTER id=m1 kind=expense name=Again amount=100 day=2 cycle=monthly",
        "REGISTER id=bad kind=gift name=Oops amount=100 day=2 cycle=monthly",
        "REGISTER id=7up kind=expense name=Bad amount=100 day=2 cycle=monthly",
        "FILTER",
    ], "Registration defaults, both cycles, duplicate and domain rejects."))

    cases.append(("04_func_update_atomic", "functional", [
        register("u1", "expense", "Phone", 20000, 8),
        register("u2", "income", "Freelance", 300000, 20, "once", 6),
        update("u1", "name", "PhoneBill"),
        update("u1", "amount", "25000"),
        update("u1", "day", "14"),
        update("u2", "month", "9"),
        update("u1", "status", "suspended"),
        update("u1", "cycle", "once"),
        update("u1", "amount", "0"),
        update("u1", "day", "32"),
        update("u2", "month", "0"),
        "FILTER sort=id",
    ], "Field-by-field updates with rejected atomic edits leaving values intact."))

    cases.append(("05_func_remove_recount", "functional", [
        register("r1", "income", "A", 400000, 1),
        register("r2", "expense", "B", 50000, 6),
        register("r3", "expense", "C", 70000, 11),
        register("r4", "expense", "D", 90000, 16),
        remove("r2"),
        "FILTER sort=id",
        remove("r4"),
        remove("r1"),
        "FILTER",
        "LEADERBOARD k=50",
    ], "Removals shrink aggregates and re-index the repository."))

    cases.append(("06_func_rollback_chain", "functional", [
        register("c1", "expense", "One", 30000, 2),
        register("c2", "expense", "Two", 60000, 5),
        update("c1", "amount", "45000"),
        remove("c2"),
        register("c3", "income", "Three", 200000, 9),
        rollback(1),
        "FILTER sort=id",
        rollback(2),
        "FILTER sort=id",
        rollback(2),
        "FILTER",
        rollback(1),
        "FILTER sort=id",
    ], "Snapshot rollback of 1, 2 and deeper chains restores exact states."))

    cases.append(("07_func_filter_predicates", "functional", [
        register("f1", "expense", "Rent", 180000, 5),
        register("f2", "expense", "Food", 45000, 12),
        register("f3", "income", "Salary", 650000, 25),
        register("f4", "income", "Dividend", 120000, 15, "once", 8),
        register("f5", "expense", "Loan", 90000, 18, "once", 3, "suspended"),
        register("f6", "expense", "Fuel", 30000, 7),
        register("f7", "income", "Refund", 20000, 22, "once", 3),
        "FILTER kind=expense status=active",
        "FILTER kind=income",
        "FILTER cycle=once",
        "FILTER min=45000 max=180000 sort=amount",
        "FILTER kind=expense status=active min=40000 max=120000 limit=2",
    ], "Every filter predicate, inclusive amount bounds and limits."))

    cases.append(("08_func_filter_sort_ties", "functional", [
        register("t1", "expense", "Alpha", 50000, 9),
        register("t2", "expense", "Beta", 50000, 4),
        register("t3", "expense", "Gamma", 50000, 4),
        register("t4", "income", "Delta", 50000, 19),
        register("t5", "expense", "Epsilon", 90000, 4),
        "FILTER sort=amount order=desc",
        "FILTER sort=amount order=asc",
        "FILTER sort=day",
        "FILTER sort=name order=desc limit=3",
        "FILTER sort=id order=desc",
        "FILTER kind=expense sort=amount order=desc",
    ], "Multi-key ordering: day then id ties under both sort directions."))

    cases.append(("09_func_leaderboard_rank", "functional", [
        register("l1", "expense", "Card", 250000, 10),
        register("l2", "expense", "Mortgage", 900000, 3),
        register("l3", "income", "Salary", 1000000, 1),
        register("l4", "expense", "Insurance", 250000, 7),
        register("l5", "expense", "Lease", 250000, 7, "monthly", None, "suspended"),
        register("l6", "expense", "Utilities", 120000, 14),
        "LEADERBOARD k=3",
        "LEADERBOARD k=10 kind=income",
        "LEADERBOARD k=50",
        "LEADERBOARD k=2 kind=expense",
        "LEADERBOARD k=1 kind=expense",
    ], "Ranked top-K with amount, day and id tie-breaking; suspended excluded."))

    cases.append(("10_func_report_projection", "functional", [
        register("p1", "income", "Main", 700000, 1),
        register("p2", "income", "Side", 80000, 16, "once", 6),
        register("p3", "expense", "Rent", 220000, 2),
        register("p4", "expense", "Cards", 90000, 12),
        register("p5", "expense", "Trip", 300000, 20, "once", 6),
        register("p6", "expense", "Other", 150000, 11, "once", 4),
        register("p7", "income", "Hidden", 600000, 5, "monthly", None, "suspended"),
        report(6, 18, 350000),
        report(6, 31, 1000000),
        report(6, 12, 200000),
        report(4, 15, 500000),
        report(12, 31, 0),
    ], "Monthly/once scoping, horizon cutoffs, budget shortfall and ratio."))

    cases.append(("11_edge_empty", "boundary", [
        "FILTER",
        "FILTER kind=income limit=3",
        "LEADERBOARD k=5",
        "LEADERBOARD k=1 kind=income",
        report(1, 1, 0),
        report(1, 31, 1000000000000),
        rollback(1),
        "REMOVE id=ghost",
        "FILTER",
    ], "Empty-state behavior for list, rank, report and rollback."))

    cases.append(("12_edge_thresholds", "boundary", [
        register("th1", "income", "In", 100000, 3),
        register("th2", "expense", "Out", 90000, 4),
        register("th3", "expense", "Late", 5000, 20),
        report(5, 10, 100000),
        report(5, 10, 89999),
        report(5, 4, 50000),
        report(5, 5, 49999),
        report(5, 31, 0),
        update("th2", "amount", "89990"),
        report(5, 10, 100000),
        update("th2", "amount", "90010"),
        report(5, 10, 100000),
    ], "Exact 9000 basis-point and non-negative balance boundaries."))

    cases.append(("13_edge_zero_neg_extremes", "boundary", [
        register("x1", "expense", "Minimum", 1, 31, "once", 12),
        register("x2", "expense", "ZeroDay", 5, 1, "monthly"),
        "REGISTER id=x3 kind=income name=Over amount=9223372036854775808 day=2 cycle=monthly",
        "REGISTER id=x4 kind=income name=Giant amount=100000001 day=2 cycle=monthly",
        report(12, 31, 0),
        report(12, 1, 0),
        "REPORT month=0 horizon=1 budget=0",
        "REPORT month=13 horizon=1 budget=0",
        "REPORT month=1 horizon=1 budget=-1",
        "FILTER min=-9223372036854775808 max=1",
        "FILTER limit=257",
        "LEADERBOARD k=0",
        "ROLLBACK n=0",
        "FILTER sort=id",
    ], "Integer extremes, zero budget, overflow and range sweeps."))

    cases.append(("14_edge_single_and_ties", "boundary", [
        register("s1", "expense", "Solo", 120000, 6),
        "FILTER",
        "LEADERBOARD k=50",
        report(7, 6, 120000),
        report(7, 6, 119999),
        report(7, 5, 120000),
        register("s2", "expense", "Twin", 120000, 6),
        register("s3", "expense", "TwinToo", 120000, 6),
        "FILTER sort=amount order=desc",
        "LEADERBOARD k=50",
        "FILTER sort=id order=desc limit=1",
    ], "Single-entity boundaries and three-way exact ties."))

    cases.append(("15_cf_early_exits", "control_flow", [
        "# lines after EXIT must never be evaluated",
        register("e1", "income", "Early", 300000, 2),
        "FILTER",
        "EXIT",
        "REGISTER id=e2 kind=expense name=Ignored amount=999 day=1 cycle=monthly",
        "THIS IS NOT A COMMAND",
        "FILTER",
    ], "EXIT stops the loop immediately; trailing garbage is ignored."))

    cases.append(("16_cf_loop_continue_break", "control_flow", [
        "",
        "# alternating report branches and bounded scans",
        register("b1", "income", "InA", 200000, 2),
        register("b2", "expense", "OutA", 50000, 3),
        register("b3", "expense", "OutB", 150000, 28, "once", 2),
        register("b4", "income", "InB", 100000, 15),
        report(2, 1, 200000),
        report(2, 3, 200000),
        report(2, 28, 50000),
        report(2, 31, 0),
        "FILTER limit=1",
        "FILTER min=200000",
        "LEADERBOARD k=1",
        "QUIT",
    ], "Loop guard branches across horizons, limits and QUIT termination."))

    cases.append(("17_err_syntax_args", "error_handling", [
        "BOGUS",
        "BOGUS key=value",
        "REGISTER id=a kind=income",
        "REGISTER id=a kind=income name=A amount=100 day=1 cycle=monthly extra=1",
        "REGISTER id=a kind=income name=A amount=100 day=1 cycle=monthly cycle=once",
        "REGISTER id=a kind=income name=A amount=1x0 day=1 cycle=monthly",
        "REGISTER id=a kind=income name=A amount=+100 day=1 cycle=monthly",
        "REGISTER id=a kind=income name=A amount=100 day=1 cycle=daily",
        "REGISTER id=-a kind=income name=A amount=100 day=1 cycle=monthly",
        "FILTER sort=bogus",
        "FILTER order=sideways",
        "FILTER limit=-1",
        "UPDATE id=a field=kind value=expense",
        "ROLLBACK",
        "REPORT month=2 horizon=9",
        "REMOVE",
        "REGISTER id=ok1 kind=expense name=Recover amount=100 day=2 cycle=monthly",
        "FILTER sort=id",
    ], "Bad command, key, type, enum and arity errors each followed by recovery."))

    cases.append(("18_err_domain_recovery", "error_handling", [
        register("d1", "expense", "Base", 80000, 4),
        "REGISTER id=d1 kind=expense name=Duplicate amount=200 day=8 cycle=monthly",
        update("d1", "month", "3"),
        update("missing", "amount", "100"),
        remove("missing"),
        "ROLLBACK n=2",
        rollback(99),
        "REPORT month=11 horizon=2 budget=10",
        "LEADERBOARD k=51",
        "FILTER status=archived",
        "UPDATE id=d1 field=status value=bogus",
        update("d1", "amount", "99999999"),
        "FILTER",
        report(1, 31, 100000),
        rollback(2),
        "FILTER",
    ], "Domain-rule failures are non-mutating and later commands recover."))

    rng = random.Random(SEED)
    stress = []
    ids = []
    for n in range(180):
        i = "e{:04d}".format(n)
        ids.append(i)
        kind = "income" if n % 5 == 0 else "expense"
        amount = 100 + (n * 37) % 900000
        day = 1 + (n * 11) % 28
        cycle = "once" if n % 7 == 0 else "monthly"
        month = 1 + n % 12 if cycle == "once" else None
        stress.append(register(i, kind, "n{}".format(i), amount, day, cycle, month))
    for n in range(120):
        i = ids[(n * 17) % 120]
        field = ("amount", "day", "name", "status")[n % 4]
        if field == "amount":
            value = str(100 + (n * 53) % 500000)
        elif field == "day":
            value = str(1 + (n * 7) % 28)
        elif field == "name":
            value = "ren{}".format(n)
        else:
            value = "suspended" if n % 2 else "active"
        stress.append(update(i, field, value))
    for n in range(120):
        i = ids[(n * 23) % 180]
        stress.append(remove(i))
    for n in range(100):
        op = n % 5
        if op == 0:
            stress.append("FILTER kind=expense min={} sort=amount order=desc limit=5".format(
                (n * 101) % 300000))
        elif op == 1:
            stress.append("LEADERBOARD k={} kind={}".format(1 + n % 10,
                            "income" if n % 2 else "expense"))
        elif op == 2:
            stress.append(report(1 + n % 12, 1 + n % 31, (n * 7000) % 1000000))
        elif op == 3:
            stress.append("FILTER cycle={} sort=day order={} limit={}".format(
                "once" if n % 2 else "monthly", "asc" if n % 3 else "desc", n % 7))
        else:
            stress.append(rollback(1 + n % 4))
    stress.append("FILTER sort=id limit=10")
    cases.append(("19_stress_scale", "stress", stress,
                  "Seven hundred deterministic mutations and queries at scale."))

    churn = []
    live = []
    churn.append(register("z0", "expense", "Seed", 100000, 1))
    live.append("z0")
    for n in range(90):
        i = "z{:03d}".format(n + 1)
        mode = n % 6
        if mode == 0 and len(live) < 200:
            churn.append(register(i, "income" if n % 3 == 0 else "expense",
                                  "churn{}".format(i), 500 + n * 31, 1 + n % 30,
                                  "once" if n % 4 == 0 else "monthly",
                                  1 + n % 12 if n % 4 == 0 else None))
            live.append(i)
        elif mode == 1 and live:
            target = live[(n * 5) % len(live)]
            churn.append(update(target, "amount", str(1000 + n * 17)))
        elif mode == 2 and live:
            target = live[(n * 11) % len(live)]
            churn.append(remove(target))
            if target in live:
                live.remove(target)
        elif mode == 3:
            churn.append(rollback(1 + n % 3))
        elif mode == 4:
            churn.append("FILTER kind={} sort=amount order=desc limit=4".format(
                "income" if n % 2 else "expense"))
        else:
            churn.append(report(1 + n % 12, 1 + n % 31, (n * 13000) % 800000))
        if n % 10 == 9:
            churn.append("FILTER sort=id limit=3")
            churn.append("LEADERBOARD k=3")
    for n in range(120):
        op = n % 4
        if op == 0:
            churn.append(update("z{:03d}".format(1 + n % 90), "day", str(1 + n % 28)))
        elif op == 1:
            churn.append(remove("z{:03d}".format(1 + n % 90)))
        elif op == 2:
            churn.append(rollback(1 + n % 5))
        else:
            churn.append(report(1 + n % 12, 1 + n % 31, n * 5000))
    churn.append("FILTER")
    cases.append(("20_stress_adversarial_churn", "stress", churn,
                  "Interleaved create/update/remove/rollback/query churn cycles."))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for cid, tag, lines, description in build_static():
        text = "\n".join(lines) + "\n"
        (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/{}.in".format(cid),
            "out_file": "cases/{}.out".format(cid),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(entries)))


if __name__ == "__main__":
    main()
