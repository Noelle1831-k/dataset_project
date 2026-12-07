"""Generate the deterministic 20-case ExpensePlanner conformance suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
RNG = random.Random(7777)


def write_case(ident, tag, description, lines):
    """Materialize one .in file and its manifest entry."""
    os.makedirs(CASES, exist_ok=True)
    body = "\n".join(lines).rstrip("\n") + "\n"
    with open(os.path.join(CASES, ident + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    return {
        "id": ident,
        "tag": tag,
        "in_file": "cases/" + ident + ".in",
        "out_file": "cases/" + ident + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def c(ident, tag, description, body):
    """Accept a triple-quoted command script."""
    return write_case(ident, tag, description, body.strip("\n").splitlines())


def functional_cases():
    """Eight hand-built functional workflows."""
    return [
        c("03_func_budget_add", "functional", "Budget replacement, normalization, duplicates", """
BUDGET 2024-01 50000
BUDGET 2024-01 80000
ADD 1 2024-01 Groceries 1250 2 1
ADD 2 2024-01 Rent 30000 1 1
ADD 3 2024-01 FUN 700 9 0
ADD 1 2024-01 fun 500 9 0
BUDGET 2024-02 120000
ADD 4 2024-02 utilities 2200 12 1
FILTER 2024-01
""" ),
        c("04_func_update_remove", "functional", "Field replacement, deletion, and missing ids", """
ADD 10 2024-03 food 900 3 1
ADD 11 2024-03 books 450 7 0
UPDATE 10 1200 4 FOOD 0
UPDATE 11 450 7 BOOKS 1
REMOVE 11
REMOVE 11
UPDATE 99 1 1 misc 0
FILTER 2024-03
REPORT 2024-03
""" ),
        c("05_func_filter_ranges", "functional", "Inclusive bounds and category predicates", """
ADD 1 2024-04 alpha 100 1 0
ADD 2 2024-04 beta 200 2 0
ADD 3 2024-04 alpha 300 3 0
ADD 4 2024-04 beta 400 4 0
ADD 5 2024-04 gamma 500 5 0
FILTER 2024-04 min=200 max=400
FILTER 2024-04 category=alpha
FILTER 2024-04 category=beta min=300
FILTER 2024-04 min=600
""" ),
        c("06_func_sort_ties", "functional", "Stable id tie-breaks for amount and day sorts", """
ADD 9 2024-05 x 200 2 0
ADD 3 2024-05 y 200 2 1
ADD 7 2024-05 z 200 1 0
ADD 1 2024-05 w 100 3 0
FILTER 2024-05 sort=amount order=desc
FILTER 2024-05 sort=amount order=asc limit=2
FILTER 2024-05 sort=day order=desc
FILTER 2024-05 sort=id order=desc
""" ),
        c("07_func_report_metrics", "functional", "Even median, nearest-rank P90, category top", """
BUDGET 2024-06 90000
ADD 1 2024-06 housing 30000 1 1
ADD 2 2024-06 food 10000 2 1
ADD 3 2024-06 food 15000 3 1
ADD 4 2024-06 travel 9000 8 0
ADD 5 2024-06 travel 11000 9 0
REPORT 2024-06
""" ),
        c("08_func_rollback_chain", "functional", "Layered undo of add, update, remove, budget", """
BUDGET 2024-07 40000
ADD 1 2024-07 food 5000 1 1
UPDATE 1 8000 2 FOOD 0
ADD 2 2024-07 travel 7000 3 0
REMOVE 1
ROLLBACK 2
REPORT 2024-07
ROLLBACK 2
REPORT 2024-07
""" ),
        c("09_func_budget_transitions", "functional", "Under, exactly-at, and over budget status", """
BUDGET 2024-08 10000
ADD 1 2024-08 base 4000 1 0
REPORT 2024-08
ADD 2 2024-08 extra 6000 2 0
REPORT 2024-08
ADD 3 2024-08 over 1 3 0
REPORT 2024-08
""" ),
        c("10_func_cross_command", "functional", "Period isolation and report/filter interaction", """
BUDGET 2024-09 30000
BUDGET 2024-10 45000
ADD 1 2024-09 food 1000 1 1
ADD 2 2024-09 travel 2000 2 0
ADD 3 2024-10 rent 25000 1 1
UPDATE 2 3500 5 TRAVEL 1
FILTER 2024-09 category=travel
REPORT 2024-09
REPORT 2024-10
ROLLBACK 1
FILTER 2024-10
""" ),
    ]


def boundary_cases():
    """Empty, threshold, extreme, and tie-boundary probes."""
    return [
        c("11_edge_empty", "boundary", "Blank lines, empty period, empty rollback", """
BUDGET 2024-11 5000

REPORT 2024-11
FILTER 2024-11
ROLLBACK 3
REPORT 2024-11

""" ),
        c("12_edge_thresholds", "boundary", "Exact less/equal/greater and inclusive filters", """
BUDGET 2025-01 10000
ADD 1 2025-01 a 9999 1 0
REPORT 2025-01
ADD 2 2025-01 a 1 2 0
REPORT 2025-01
ADD 3 2025-01 a 1 3 0
REPORT 2025-01
BUDGET 2025-02 0
ADD 4 2025-02 z 0 1 0
REPORT 2025-02
ADD 5 2025-02 z 1 2 0
REPORT 2025-02
FILTER 2025-01 min=1 max=9999
""" ),
        c("13_edge_zero_extremes", "boundary", "Zero cents, max cents, negative and format errors", """
BUDGET 1999-12 999
BUDGET 2024-13 999
BUDGET 2024-01 -1
ADD -1 2024-01 a 0 1 0
ADD 1 2024-01 a -5 1 0
ADD 2 2024-01 zero 0 1 0
ADD 3 2024-01 huge 1000000000 31 0
ADD 4 2024-01 badday 10 32 0
ADD 5 2024-01 badflag 10 1 2
ADD 6 2024-01 ok 10 1 1
REPORT 2024-01
FILTER 2024-01 min=-1
FILTER 2024-01 min=100 max=50
""" ),
        c("14_edge_single_ties", "boundary", "Single-value percentile and lexicographic top tie", """
BUDGET 2024-12 2000
ADD 1 2024-12 only 0 1 1
REPORT 2024-12
ADD 2 2024-12 beta 500 2 0
ADD 3 2024-12 alpha 500 3 0
REPORT 2024-12
FILTER 2024-12 sort=amount
FILTER 2024-12 limit=1 order=desc sort=day
""" ),
    ]


def control_cases():
    """Early termination and multi-branch loop probes."""
    return [
        c("15_cf_early_exits", "control_flow", "EXIT short-circuits later invalid commands", """
BUDGET 2024-01 10000
ADD 1 2024-01 food 500 1 1
REPORT 2024-01
EXIT
NOPE
ADD 2 2024-01 hidden 1 2 0
""" ),
        c("16_cf_loop_branches", "control_flow", "Empty filters, predicate skips, rollback resume", """
ADD 1 2024-02 alpha 100 1 0
ADD 2 2024-02 beta 200 2 0
ADD 3 2024-02 alpha 300 3 1
FILTER 2024-02 category=zzz
FILTER 2024-02 min=250
FILTER 2024-02 category=alpha max=200
REMOVE 2
FILTER 2024-02
ROLLBACK 1
FILTER 2024-02 category=beta
UPDATE 1 150 4 alpha 1
REPORT 2024-02
QUIT
""" ),
    ]


def error_cases():
    """Syntax and domain failures followed by successful recovery."""
    return [
        c("17_err_syntax_args", "error_handling", "Bad arity, unknown keys, and recovery", """
NOPE
BUDGET 2024-01
BUDGET 2024-01 5 extra
ADD 1 2024-01
FILTER 2024-01 bogus
FILTER 2024-01 sort=name
FILTER 2024-01 order=sideways
FILTER 2024-01 limit=0
FILTER 2024-01 limit=501
REPORT
REPORT 2024-01 extra
ROLLBACK
ROLLBACK abc
ROLLBACK 0
BUDGET 2024-01 500
ADD 1 2024-01 good 50 2 0
REPORT 2024-01
""" ),
        c("18_err_domain_recovery", "error_handling", "Type/range/notfound errors then valid edits", """
ADD 0 2024-01 a 1 1 0
ADD -1 2024-01 a 1 1 0
ADD 1 1999-01 a 1 1 0
ADD 1 2024-01 bad!cat 1 1 0
ADD 1 2024-01 a nope 1 0
ADD 1 2024-01 a 1 1 9
ADD 1 2024-01 a 500 1 1
ADD 1 2024-01 a 500 1 1
UPDATE 99 700 2 a 1
UPDATE 1 700 32 a 1
UPDATE 1 700 2 A 1
REMOVE 0
REMOVE 88
REPORT 2024-01
FILTER 2024-01 min=x
ROLLBACK 2
REPORT 2024-01
""" ),
    ]


def stress_scale():
    """A 500+ command workload with a stable pseudo-random schedule."""
    lines = ["BUDGET 2024-03 8000000"]
    categories = ["food", "rent", "travel", "utilities", "health", "fun", "books"]
    live = []
    for ident in range(1, 401):
        category = RNG.choice(categories)
        amount = RNG.randrange(0, 50001)
        day = RNG.randrange(1, 32)
        essential = RNG.randrange(0, 2)
        lines.append("ADD {} 2024-03 {} {} {} {}".format(ident, category, amount, day, essential))
        live.append(ident)
    for _ in range(30):
        ident = RNG.choice(live)
        lines.append("UPDATE {} {} {} {} {}".format(
            ident, RNG.randrange(0, 50001), RNG.randrange(1, 32),
            RNG.choice(categories), RNG.randrange(0, 2)))
    for _ in range(40):
        parts = ["FILTER", "2024-03"]
        if RNG.randrange(0, 3) == 0:
            parts.append("category=" + RNG.choice(categories))
        if RNG.randrange(0, 2) == 0:
            parts.append("min=" + str(RNG.randrange(0, 30000)))
        if RNG.randrange(0, 2) == 0:
            parts.append("sort=" + RNG.choice(["id", "amount", "day"]))
        if RNG.randrange(0, 2) == 0:
            parts.append("order=" + RNG.choice(["asc", "desc"]))
        if RNG.randrange(0, 2) == 0:
            parts.append("limit=" + str(RNG.randrange(1, 30)))
        lines.append(" ".join(parts))
    for _ in range(10):
        lines.append("REPORT 2024-03")
    for _ in range(20):
        ident = live.pop(RNG.randrange(len(live)))
        lines.append("REMOVE {}".format(ident))
    for _ in range(15):
        lines.append("ROLLBACK {}".format(RNG.randrange(1, 6)))
    for ident in range(1000, 1010):
        lines.append("ADD {} 2024-03 {} {} {} {}".format(
            ident, RNG.choice(categories), RNG.randrange(0, 50001),
            RNG.randrange(1, 32), RNG.randrange(0, 2)))
    return lines


def stress_churn():
    """Interleaved create/edit/remove/undo/query cycles."""
    lines = ["BUDGET 2024-04 120000", "BUDGET 2024-05 100000"]
    next_id = 1
    known = []
    for cycle in range(14):
        period = "2024-04" if cycle % 2 == 0 else "2024-05"
        for _ in range(2):
            lines.append("ADD {} {} {} {} {} {}".format(
                next_id, period, RNG.choice(["food", "fun", "travel", "books"]),
                RNG.randrange(0, 9000), RNG.randrange(1, 32), RNG.randrange(0, 2)))
            known.append(next_id)
            next_id += 1
        target = RNG.choice(known)
        lines.append("UPDATE {} {} {} food {}".format(
            target, RNG.randrange(0, 9000), RNG.randrange(1, 32), RNG.randrange(0, 2)))
        lines.append("FILTER {} sort=amount order=desc limit={}".format(period, RNG.randrange(1, 8)))
        if cycle % 3 == 0:
            victim = RNG.choice(known)
            lines.append("REMOVE {}".format(victim))
        lines.append("ROLLBACK {}".format(RNG.randrange(1, 4)))
        if cycle % 4 == 0:
            lines.append("REPORT " + period)
        if cycle % 5 == 0:
            lines.append("FILTER {} min={} max={}".format(
                period, RNG.randrange(0, 5000), RNG.randrange(5000, 15000)))
    for ident in range(100, 112):
        lines.append("ADD {} 2024-04 final {} {} {}".format(
            ident, RNG.randrange(0, 8000), RNG.randrange(1, 32), RNG.randrange(0, 2)))
    lines.append("REPORT 2024-04")
    lines.append("REPORT 2024-05")
    return lines


def main():
    """Write all cases and a schema-2 manifest in one deterministic pass."""
    cases = []
    cases.append(c("01_smoke_basic", "smoke", "Minimal budget/add/report/filter smoke", """
BUDGET 2024-01 100000
ADD 10 2024-01 FOOD 2500 4 1
ADD 11 2024-01 transport 1200 5 0
REPORT 2024-01
FILTER 2024-01
EXIT
""" ))
    cases.append(c("02_smoke_workflow", "smoke", "CRUD, report, rollback lifecycle", """
BUDGET 2024-02 80000
ADD 1 2024-02 food 5000 1 1
ADD 2 2024-02 travel 9000 8 0
UPDATE 2 11000 9 TRAVEL 1
FILTER 2024-02 sort=amount order=desc
REMOVE 1
ROLLBACK 1
REPORT 2024-02
EXIT
""" ))
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(write_case("19_stress_scale", "stress", "526 mixed commands over one month", stress_scale()))
    cases.append(write_case("20_stress_churn", "stress", "Adversarial create/update/remove/undo cycles", stress_churn()))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p314_expenseplanner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
