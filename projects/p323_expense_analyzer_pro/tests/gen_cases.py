"""Generate the deterministic semantic-preservation suite for Expense Analyzer Pro."""

import json
import os
import random

TASK_ID = "p323_expense_analyzer_pro"
HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
SEED = 2026

CATEGORIES = ["groceries", "transport", "utilities", "rent", "health", "fun"]
DATES = ["20260105", "20260117", "20260201", "20260214", "20260303",
         "20260321", "20260409", "20260427"]


def join(lines):
    """Join command lines with a trailing newline."""
    return "\n".join(lines) + "\n"


def add(eid, cat, amount, date):
    """Format one ADD command."""
    return "ADD %s %s %d %s" % (eid, cat, amount, date)


def upd(eid, cat, amount, date):
    """Format one UPDATE command."""
    return "UPDATE %s %s %d %s" % (eid, cat, amount, date)


def budget(cat, limit):
    """Format one BUDGET command."""
    return "BUDGET %s %d" % (cat, limit)


def stress_scale():
    """Long additive workload with periodic aggregate queries."""
    rng = random.Random(SEED)
    lines = []
    alive = []
    counter = 0
    while len(lines) < 640:
        if not alive or (len(lines) % 8 == 0 and counter < 480):
            eid = "s%04d" % counter
            counter += 1
            cat = CATEGORIES[counter % len(CATEGORIES)]
            amount = rng.randrange(0, 500000)
            date = DATES[counter % len(DATES)]
            lines.append(add(eid, cat, amount, date))
            alive.append((eid, cat, amount, date))
            continue
        slot = len(lines) % 10
        if slot == 3:
            lines.append("LIST")
        elif slot == 5:
            lines.append("RANK 3")
        elif slot == 6:
            lines.append(budget(CATEGORIES[len(lines) % len(CATEGORIES)],
                                rng.randrange(10000, 900000)))
        elif slot == 8:
            lines.append("REPORT")
        else:
            eid, cat, amount, date = alive[rng.randrange(len(alive))]
            lines.append(upd(eid, cat, amount + 7, date))
            alive[rng.randrange(len(alive))] = (eid, cat, amount + 7, date)
    return join(lines)


def stress_churn():
    """Interleaved create/update/delete/undo/query churn."""
    rng = random.Random(SEED + 1)
    lines = []
    alive = []
    counter = 0
    steps = 0
    while steps < 430:
        pick = rng.randrange(0, 100)
        steps += 1
        if pick < 42 or not alive:
            eid = "c%04d" % counter
            counter += 1
            cat = CATEGORIES[counter % len(CATEGORIES)]
            amount = rng.randrange(0, 250000)
            date = DATES[counter % len(DATES)]
            lines.append(add(eid, cat, amount, date))
            alive.append((eid, cat, amount, date))
            continue
        if pick < 62:
            index = rng.randrange(len(alive))
            eid, cat, amount, date = alive[index]
            new_amount = amount + rng.randrange(0, 9000)
            lines.append(upd(eid, cat, new_amount, date))
            alive[index] = (eid, cat, new_amount, date)
            continue
        if pick < 74:
            index = rng.randrange(len(alive))
            eid = alive[index][0]
            lines.append("DEL " + eid)
            alive.pop(index)
            continue
        if pick < 82:
            lines.append("UNDO")
            continue
        if pick < 88:
            lines.append("RANK " + str(rng.randrange(1, 7)))
            continue
        if pick < 94:
            lines.append("LIST " + CATEGORIES[rng.randrange(len(CATEGORIES))])
            continue
        lines.append("REPORT")
    return join(lines)


def build_cases():
    """Return (id, tag, description, stdin-text) tuples."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "three adds, plain list and report",
                  join([add("e1", "groceries", 1250, "20260105"),
                        add("e2", "transport", 300, "20260105"),
                        add("e3", "utilities", 8800, "20260109"),
                        "LIST", "REPORT"])))
    cases.append(("02_smoke_workflow", "smoke", "budget, update, delete and undo",
                  join([add("a1", "rent", 40000, "20260101"),
                        budget("rent", 45000),
                        upd("a1", "rent", 42000, "20260102"),
                        "RANK 3", "LIST", "DEL a1", "UNDO", "REPORT",
                        "QUIT"])))
    cases.append(("03_func_crud", "functional", "create two, update one, delete one",
                  join([add("x1", "groceries", 500, "20260201"),
                        add("x2", "groceries", 700, "20260203"),
                        upd("x2", "groceries", 900, "20260204"),
                        "LIST groceries", "DEL x1", "LIST", "REPORT"])))
    cases.append(("04_func_budget_variance", "functional", "exact, under and over budgets",
                  join([add("b1", "rent", 50000, "20260201"),
                        budget("rent", 50000),
                        add("b2", "fun", 1200, "20260202"),
                        budget("fun", 5000),
                        add("b3", "health", 9000, "20260205"),
                        budget("health", 4000),
                        "REPORT", "RANK 2"])))
    cases.append(("05_func_list_filters", "functional", "category and amount range filters",
                  join([add("f1", "transport", 100, "20260210"),
                        add("f2", "transport", 4500, "20260211"),
                        add("f3", "transport", 9900, "20260211"),
                        add("f4", "groceries", 2500, "20260212"),
                        add("f5", "utilities", 7700, "20260213"),
                        "LIST", "LIST transport", "LIST transport 1000 9000",
                        "LIST groceries 0 1000000000"
                        ])))
    cases.append(("06_func_rank_ties", "functional", "equal totals tie-break by name",
                  join([add("r1", "fun", 4000, "20260301"),
                        add("r2", "health", 4000, "20260301"),
                        add("r3", "rent", 4000, "20260302"),
                        add("r4", "utilities", 12000, "20260303"),
                        "RANK 1", "RANK 3", "RANK 50",
                        upd("r4", "utilities", 500, "20260304"), "RANK 4"])))
    cases.append(("07_func_report_stats", "functional", "even and odd median paths",
                  join([add("m1", "fun", 100, "20260305"),
                        add("m2", "fun", 300, "20260306"),
                        add("m3", "fun", 500, "20260307"),
                        "REPORT",
                        add("m4", "fun", 700, "20260308"),
                        "REPORT",
                        "DEL m3", "REPORT"])))
    cases.append(("08_func_undo_chain", "functional", "undo across all mutation kinds",
                  join([add("u1", "rent", 30000, "20260310"),
                        upd("u1", "rent", 33000, "20260311"),
                        budget("rent", 35000),
                        add("u2", "fun", 400, "20260312"),
                        "DEL u2",
                        "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "LIST", "REPORT"])))
    cases.append(("09_func_history_limit", "functional", "bounded 64-deep undo stack",
                  join([add("h%02d" % i, CATEGORIES[i % 6], 100 + i, DATES[i % 8])
                        for i in range(70)] + ["UNDO"] * 67)))
    cases.append(("10_func_cross_command", "functional", "interleaved state across commands",
                  join([add("z1", "groceries", 1000, "20260401"),
                        budget("groceries", 3000),
                        upd("z1", "groceries", 2500, "20260402"),
                        add("z2", "transport", 2500, "20260402"),
                        "RANK 2", "REPORT", "DEL z1", "UNDO",
                        "LIST transport", "BUDGET transport 1000", "REPORT"])))
    cases.append(("11_edge_empty", "boundary", "blank and whitespace-only input",
                  "\n   \n\t\n\n"))
    cases.append(("12_edge_thresholds", "boundary", "amount and k boundaries, exact budget",
                  join([add("t1", "fun", 0, "20260501"),
                        add("t2", "fun", 1000000000, "20260502"),
                        add("t3", "fun", 1000000001, "20260503"),
                        budget("fun", 1000000000),
                        "REPORT", "RANK 1", "RANK 50", "RANK 51",
                        "LIST fun 0 1000000000"])))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "zero spend, signed input, negative variance",
                  join([add("y1", "rent", 0, "20260504"),
                        budget("rent", 1),
                        add("y2", "rent", 999999999, "20260505"),
                        add("y3", "fun", -5, "20260506"),
                        add("y4", "fun", 5, "20260507"),
                        "REPORT", "LIST", "RANK 2"])))
    cases.append(("14_edge_single_and_ties", "boundary", "single record then perfect tie",
                  join([add("o1", "health", 777, "20260508"),
                        "REPORT", "RANK 5", "LIST health",
                        add("o2", "fun", 777, "20260508"),
                        add("o3", "rent", 777, "20260508"),
                        "RANK 5", "REPORT"])))
    cases.append(("15_cf_early_exits", "control_flow", "early validation returns and QUIT",
                  join([add("q1", "fun", 100, "20260509"),
                        "ADD q2 fun 100",
                        "ADD q2 fun notanumber 20260509",
                        "ADD q2 fun 100 20261309",
                        "RANK zero",
                        "UNDO now",
                        "REPORT extra",
                        add("q3", "rent", 500, "20260510"),
                        "QUIT",
                        "ADD q4 fun 1 20260511", "LIST"])))
    cases.append(("16_cf_loop_continue_break", "control_flow", "filter skips drive continue paths",
                  join([add("w%02d" % i, CATEGORIES[i % 6], (i * 137) % 9000,
                            DATES[i % 8]) for i in range(18)] +
                       ["LIST groceries 100 8000", "LIST fun 0 4000",
                        "LIST utilities 5000 1000000000", "LIST health 1 1000000000",
                        "LIST", "RANK 6", "REPORT"])))
    cases.append(("17_err_syntax_args", "error_handling", "arity and syntax errors then recovery",
                  join(["ADD", "ADD only", "LIST a b", "RANK", "REPORT x",
                        "UNDO x", "BUDGET fun", "BUDGET fun 1 2",
                        "FROBNICATE 1", "BUDGET fun -1",
                        add("k1", "fun", 600, "20260601"), "LIST fun",
                        "RANK 1", "REPORT"])))
    cases.append(("18_err_domain_recovery", "error_handling", "domain errors then valid recovery",
                  join([add("Bad", "fun", 100, "20260602"),
                        add("k2", "Fun", 100, "20260602"),
                        add("k2", "fun", 100, "20260230"),
                        add("k2", "fun", 100, "20260602"),
                        add("k2", "fun", 100, "20260603"),
                        "DEL missing", "UPDATE missing fun 5 20260604",
                        "BUDGET fun bad",
                        upd("k2", "fun", 800, "20260604"),
                        "DEL k2", "UNDO", "UNDO", "REPORT"])))
    cases.append(("19_stress_scale", "stress", "640 additive and aggregate commands",
                  stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", "430 churn commands with undo",
                  stress_churn()))
    return cases


def main():
    """Write every .in file and the manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    cases = build_cases()
    manifest = {"schema_version": "2.0", "task_id": TASK_ID,
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case_id, tag, description, text in cases:
        in_name = case_id + ".in"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
