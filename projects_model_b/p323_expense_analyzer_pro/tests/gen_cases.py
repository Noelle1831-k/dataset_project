"""Deterministic generator for the Expense Analyzer Pro case corpus."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p323_expense_analyzer_pro"
SEED = 7777
CATS = ["groceries", "transport", "utilities", "dining", "health", "rent", "misc", "travel"]


def fixed_cases():
    """Return the nineteen hand-authored (id, tag, description, lines) cases."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Register, budget and report happy path",
                  ["# smoke: budgets and two categories",
                   "BUDGET groceries 50000",
                   "REGISTER 101 groceries 2350 4",
                   "REGISTER 102 transport 1200 5",
                   "BUDGET transport 20000",
                   "REPORT",
                   "LEADERBOARD 5",
                   "EXIT"]))
    cases.append(("02_smoke_workflow", "smoke", "Full CRUD workflow ending at EOF",
                  ["REGISTER 1 groceries 1200 2",
                   "REGISTER 2 transport 800 3",
                   "UPDATE 2 transport 950 4",
                   "REMOVE 1",
                   "BUDGET transport 5000",
                   "REPORT",
                   "ROLLBACK 1",
                   "LEADERBOARD 2"]))
    cases.append(("03_func_register_update", "functional", "Duplicate ids rejected, updates adjust totals",
                  ["REGISTER 11 misc 700 1",
                   "REGISTER 11 misc 700 1",
                   "REGISTER 12 misc 300 2",
                   "UPDATE 11 misc 900 3",
                   "UPDATE 12 travel 1000 4",
                   "UPDATE 99 misc 1 1",
                   "REPORT",
                   "LEADERBOARD 4"]))
    cases.append(("04_func_remove_lookup", "functional", "Removal then id reuse and missing lookups",
                  ["REGISTER 21 misc 400 1",
                   "REMOVE 21",
                   "REMOVE 21",
                   "REGISTER 21 dining 650 2",
                   "REGISTER 22 dining 350 3",
                   "REMOVE 22",
                   "REPORT category=dining",
                   "LEADERBOARD 3"]))
    cases.append(("05_func_budget_policy", "functional", "Budget rewrite drives UNDER/OVER/EXACT statuses",
                  ["BUDGET misc 1000",
                   "REGISTER 31 misc 400 1",
                   "REPORT category=misc",
                   "BUDGET misc 400",
                   "REPORT category=misc",
                   "BUDGET misc 200",
                   "REPORT category=misc",
                   "BUDGET misc 0",
                   "REPORT category=misc"]))
    cases.append(("06_func_report_scope", "functional", "Scoped reports by day and amount range",
                  ["REGISTER 41 groceries 100 1",
                   "REGISTER 42 groceries 900 10",
                   "REGISTER 43 groceries 5000 20",
                   "REGISTER 44 transport 700 15",
                   "BUDGET groceries 20000",
                   "REPORT day_min=5 day_max=20",
                   "REPORT min_cents=500 max_cents=1000",
                   "REPORT category=transport horizon=10",
                   "REPORT min_cents=900 max_cents=100",
                   "REPORT"]))
    cases.append(("07_func_leaderboard_ties", "functional", "Spend ties break by category name ascending",
                  ["REGISTER 51 misc 500 1",
                   "REGISTER 52 travel 500 1",
                   "REGISTER 53 dining 500 1",
                   "REGISTER 54 health 1400 2",
                   "LEADERBOARD 5",
                   "LEADERBOARD 2",
                   "LEADERBOARD 1",
                   "BUDGET misc 1000",
                   "REPORT"]))
    cases.append(("08_func_rollback_chain", "functional", "Multi-step rollback replay across mutations",
                  ["REGISTER 61 misc 100 1",
                   "BUDGET misc 1000",
                   "REGISTER 62 misc 200 2",
                   "UPDATE 61 misc 300 3",
                   "REMOVE 62",
                   "REPORT",
                   "ROLLBACK 2",
                   "REPORT",
                   "ROLLBACK 3",
                   "REPORT",
                   "ROLLBACK 1",
                   "ROLLBACK 1"]))
    cases.append(("09_func_forecast_scaling", "functional", "Forecast uses max day in scope as basis",
                  ["REGISTER 71 misc 1000 5",
                   "REGISTER 72 misc 2000 10",
                   "REGISTER 73 misc 3000 25",
                   "REPORT horizon=30",
                   "REPORT horizon=10",
                   "REPORT horizon=365 day_max=10",
                   "REPORT category=travel horizon=30"]))
    cases.append(("10_func_categories_and_days", "functional", "Boundary days and eight categories",
                  ["REGISTER 81 groceries 100 1",
                   "REGISTER 82 transport 200 31",
                   "REGISTER 83 utilities 300 15",
                   "REGISTER 84 dining 400 7",
                   "REGISTER 85 health 500 22",
                   "REGISTER 86 rent 600 2",
                   "REGISTER 87 misc 700 30",
                   "REGISTER 88 travel 800 16",
                   "BUDGET groceries 1000",
                   "BUDGET rent 500",
                   "REPORT",
                   "LEADERBOARD 8"]))
    cases.append(("11_edge_empty", "boundary", "Empty state reports and leaderboard",
                  ["REPORT",
                   "LEADERBOARD 1",
                   "LEADERBOARD 64",
                   "ROLLBACK 1",
                   "REMOVE 5",
                   "REPORT category=groceries",
                   "BUDGET groceries 1000",
                   "REPORT category=groceries"]))
    cases.append(("12_edge_thresholds", "boundary", "Alert sweep at 7499/7500/9000/10000/10001 bps",
                  ["BUDGET utilities 10000",
                   "REGISTER 91 utilities 7499 1",
                   "BUDGET dining 10000",
                   "REGISTER 92 dining 7500 1",
                   "BUDGET health 10000",
                   "REGISTER 93 health 9000 1",
                   "BUDGET rent 10000",
                   "REGISTER 94 rent 9999 1",
                   "BUDGET misc 10000",
                   "REGISTER 95 misc 10000 1",
                   "BUDGET travel 10000",
                   "REGISTER 96 travel 10001 1",
                   "REPORT",
                   "REPORT category=health"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero, maximum and out-of-range values",
                  ["BUDGET misc 0",
                   "REGISTER 900001 misc 0 1",
                   "REGISTER 900002 travel 100000000 31",
                   "REGISTER 0 misc 100 1",
                   "REGISTER 1000000 misc 100 1",
                   "REGISTER 900003 misc -5 2",
                   "REGISTER 900004 misc 100 0",
                   "REGISTER 900005 Misc 100 2",
                   "REGISTER 900006 misc 100000001 2",
                   "REPORT",
                   "LEADERBOARD 64"]))
    cases.append(("14_edge_single_and_ties", "boundary", "Single record plus even-count medians and ties",
                  ["REGISTER 1 misc 500 1",
                   "REPORT",
                   "REGISTER 2 misc 500 1",
                   "REPORT",
                   "REGISTER 3 misc 500 1",
                   "REGISTER 4 misc 1500 2",
                   "REPORT",
                   "LEADERBOARD 1"]))
    cases.append(("15_cf_early_exits", "control_flow", "QUIT terminates before trailing garbage",
                  ["REGISTER 111 misc 100 1",
                   "REPORT",
                   "QUIT",
                   "REGISTER 112 misc 200 2",
                   "THIS_IS_NOT_A_COMMAND",
                   "REPORT"]))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Comments and blank lines skip, errors continue",
                  ["# leading comment",
                   "",
                   "REGISTER 121 misc 100 1",
                   "   ",
                   "BADCMD_A",
                   "REGISTER 122 misc 200 2",
                   "\t# indented comment",
                   "REGISTER 121 misc 100 1",
                   "REGISTER 123 misc 300 2",
                   "",
                   "LEADERBOARD 2",
                   "REPORT",
                   "REGISTER 124 misc 400 3"]))
    cases.append(("17_err_syntax_args", "error_handling", "Malformed pairs, arity and range errors",
                  ["REPORT category",
                   "REPORT category=Groceries",
                   "REPORT badkey=1",
                   "REPORT day_min=32",
                   "REPORT min_cents=900 max_cents=100",
                   "REGISTER 1 misc 100",
                   "REGISTER 1 misc 100 1 extra",
                   "LEADERBOARD",
                   "LEADERBOARD 0",
                   "LEADERBOARD 65",
                   "LEADERBOARD abc",
                   "ROLLBACK 0",
                   "ROLLBACK 97",
                   "REGISTER abc misc 100 1",
                   "REGISTER 1 misc 100 1"]))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
                  ["REGISTER 1 misc 100 1",
                   "REGISTER 1 misc 100 1",
                   "UPDATE 2 misc 100 1",
                   "REMOVE 9",
                   "BUDGET Misc 100",
                   "ROLLBACK 1",
                   "REGISTER 1 misc 100 1",
                   "UPDATE 1 misc 400 2",
                   "REPORT",
                   "ROLLBACK 2",
                   "ROLLBACK 1",
                   "REGISTER 1 misc 700 5",
                   "REPORT"]))
    return cases


def stress_scale():
    """Build a 620 command mixed workload from the seeded generator."""
    rng = random.Random(SEED)
    lines = ["# stress scale workload"]
    for _ in range(620):
        roll = rng.randrange(100)
        if roll < 55:
            rid = rng.randint(1, 220)
            cat = CATS[rng.randrange(len(CATS))]
            lines.append("REGISTER %d %s %d %d" % (rid, cat, rng.randrange(0, 50001), rng.randint(1, 31)))
        elif roll < 72:
            lines.append("UPDATE %d %s %d %d" % (rng.randint(1, 220), CATS[rng.randrange(len(CATS))],
                                                  rng.randrange(0, 60001), rng.randint(1, 31)))
        elif roll < 82:
            lines.append("REMOVE %d" % rng.randint(1, 220))
        elif roll < 88:
            lines.append("BUDGET %s %d" % (CATS[rng.randrange(len(CATS))], rng.randrange(0, 90001)))
        elif roll < 94:
            mode = rng.randrange(3)
            if mode == 0:
                lines.append("REPORT horizon=%d" % rng.choice([1, 10, 30, 90, 365]))
            elif mode == 1:
                lines.append("REPORT category=%s" % CATS[rng.randrange(len(CATS))])
            else:
                lines.append("REPORT day_min=%d day_max=%d" % (rng.randint(1, 15), rng.randint(16, 31)))
        else:
            lines.append("LEADERBOARD %d" % rng.choice([1, 2, 3, 5, 8, 64]))
    lines.append("REPORT")
    return lines


def churn_case():
    """Build interleaved create/update/remove/rollback/query cycles."""
    rng = random.Random(SEED + 1)
    lines = []
    for cycle in range(50):
        base = cycle * 4
        for step in range(3):
            rid = base + step + 1
            cat = CATS[(cycle + step) % len(CATS)]
            lines.append("REGISTER %d %s %d %d" % (rid, cat, 500 + rng.randrange(0, 4000), step + 1))
        lines.append("UPDATE %d %s %d %d" % (max(1, base + 2), CATS[cycle % len(CATS)],
                                             1000 + rng.randrange(0, 2000), 6))
        if cycle % 3 == 0:
            lines.append("REMOVE %d" % max(1, base + 1))
        if cycle % 4 == 0:
            lines.append("BUDGET %s %d" % (CATS[(cycle + 1) % len(CATS)], 2000 + rng.randrange(0, 8000)))
        lines.append("REPORT category=%s" % CATS[cycle % len(CATS)])
        if cycle % 7 == 3:
            lines.append("ROLLBACK 2")
        if cycle % 11 == 5:
            lines.append("LEADERBOARD 3")
        if cycle % 13 == 7:
            lines.append("ROLLBACK 1")
    lines.append("REPORT")
    return lines


def main():
    """Write every .in file plus the manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    fixed = fixed_cases()
    corpus = list(fixed)
    corpus.append(("19_stress_scale", "stress", "620 command mixed workload", stress_scale()))
    corpus.append(("20_stress_adversarial_churn", "stress", "Interleaved churn cycles with rollbacks", churn_case()))
    for cid, tag, desc, lines in corpus:
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w") as handle:
            handle.write("\n".join(lines) + "\n")
        entries.append({"id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
                        "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
                        "timeout_ms": 2000, "description": desc})
    manifest = {"schema_version": "2.0", "task_id": TASK_ID, "default_timeout_ms": 2000,
                "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
