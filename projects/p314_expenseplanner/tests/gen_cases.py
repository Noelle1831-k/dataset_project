"""Deterministic semantic-preservation corpus for ExpensePlanner."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CATEGORIES = ["food", "travel", "tech", "home", "fun", "books", "health", "misc"]


def assemble(parts):
    return "\n".join(parts).rstrip("\n") + "\n"


def smoke_basic():
    return assemble([
        "ADD 1 food 1250 2",
        "ADD 2 travel 4300 5",
        "BUDGET food 1500",
        "QUERY food 0 4",
        "REPORT 0 7",
    ])


def smoke_workflow():
    return assemble([
        "ADD 10 food 2000 1",
        "ADD 11 food 1000 2",
        "UPDATE 10 food 1800 2",
        "BUDGET food 2500",
        "TOP 2 0 9",
        "REPORT 0 9",
        "UNDO",
        "UNDO",
        "QUERY ALL 0 9",
        "QUIT",
    ])


def stress_scale():
    rng = random.Random(2026)
    active = []
    next_id = 1
    lines = []
    for _ in range(700):
        pick = rng.random()
        if not active or (len(active) < 120 and pick < 0.42):
            category = CATEGORIES[rng.randrange(len(CATEGORIES))]
            amount = rng.randrange(0, 5001)
            day = rng.randrange(0, 31)
            lines.append("ADD %d %s %d %d" % (next_id, category, amount, day))
            active.append(next_id)
            next_id += 1
        elif pick < 0.57:
            ident = active[rng.randrange(len(active))]
            category = CATEGORIES[rng.randrange(len(CATEGORIES))]
            amount = rng.randrange(0, 5001)
            day = rng.randrange(0, 31)
            lines.append("UPDATE %d %s %d %d" % (ident, category, amount, day))
        elif pick < 0.66:
            index = rng.randrange(len(active))
            ident = active.pop(index)
            lines.append("DELETE %d" % ident)
        elif pick < 0.71:
            category = CATEGORIES[rng.randrange(len(CATEGORIES))]
            lines.append("BUDGET %s %d" % (category, rng.randrange(0, 7001)))
        elif pick < 0.81:
            lines.append("UNDO")
        elif pick < 0.88:
            category = "ALL" if rng.random() < 0.25 else CATEGORIES[rng.randrange(8)]
            start = rng.randrange(0, 15)
            end = start + rng.randrange(0, 17)
            lines.append("QUERY %s %d %d" % (category, start, end))
        elif pick < 0.94:
            lines.append("TOP %d %d %d" % (rng.randrange(1, 10), 0, 30))
        else:
            start = rng.randrange(0, 10)
            lines.append("REPORT %d %d" % (start, start + rng.randrange(0, 21)))
    lines.append("QUIT")
    return assemble(lines)


def stress_churn():
    rng = random.Random(2026)
    active = [1, 2, 3]
    next_id = 4
    lines = [
        "ADD 1 food 100 1",
        "ADD 2 travel 200 2",
        "ADD 3 tech 300 3",
        "BUDGET food 150",
    ]
    for step in range(356):
        slot = step % 12
        if slot in (0, 7):
            category = CATEGORIES[rng.randrange(8)]
            amount = rng.randrange(0, 4000)
            day = rng.randrange(0, 20)
            lines.append("ADD %d %s %d %d" % (next_id, category, amount, day))
            active.append(next_id)
            next_id += 1
        elif slot in (2, 8) and active:
            ident = active[rng.randrange(len(active))]
            category = CATEGORIES[rng.randrange(8)]
            amount = rng.randrange(0, 4000)
            day = rng.randrange(0, 20)
            lines.append("UPDATE %d %s %d %d" % (ident, category, amount, day))
        elif slot == 3 and active:
            index = rng.randrange(len(active))
            ident = active.pop(index)
            lines.append("DELETE %d" % ident)
        elif slot == 4:
            lines.append("UNDO")
        elif slot == 5:
            category = "ALL" if rng.random() < 0.3 else CATEGORIES[rng.randrange(8)]
            lines.append("QUERY %s 0 20" % category)
        elif slot == 6:
            category = CATEGORIES[rng.randrange(8)]
            lines.append("BUDGET %s %d" % (category, rng.randrange(0, 5000)))
        elif slot == 9:
            lines.append("UNDO")
            lines.append("UNDO")
        elif slot == 10:
            lines.append("REPORT 0 20")
        else:
            lines.append("TOP %d 0 20" % rng.randrange(1, 12))
    lines.append("QUIT")
    return assemble(lines)


def build_cases():
    return [
        ("01_smoke_basic", "smoke", "Add, budget, filtered query, report.",
         smoke_basic()),
        ("02_smoke_workflow", "smoke", "CRUD, ranking, undo, and recovery.",
         smoke_workflow()),
        ("03_func_basic_crud", "functional", "Create, list, update, delete, report.",
         assemble([
             "ADD 1 books 999 3",
             "ADD 2 books 1500 4",
             "QUERY books 3 4",
             "UPDATE 1 books 1200 5",
             "QUERY ALL 3 5",
             "DELETE 2",
             "REPORT 0 9",
         ])),
        ("04_func_update_delete", "functional", "Update/delete inverses exercised by undo.",
         assemble([
             "ADD 4 tech 3000 2",
             "UPDATE 4 tech 2500 5",
             "QUERY ALL 0 9",
             "DELETE 4",
             "QUERY ALL 0 9",
             "UNDO",
             "REPORT 0 9",
             "UNDO",
             "QUERY ALL 0 9",
         ])),
        ("05_func_budget_alerts", "functional", "Category limit alert boundaries.",
         assemble([
             "ADD 1 food 1000 1",
             "ADD 2 food 500 2",
             "ADD 3 fun 800 3",
             "BUDGET food 1500",
             "BUDGET fun 500",
             "REPORT 0 9",
             "BUDGET food 1400",
             "REPORT 0 9",
         ])),
        ("06_func_query_filters", "functional", "Inclusive ranges and deterministic ordering.",
         assemble([
             "ADD 5 alpha 100 1",
             "ADD 6 beta 900 1",
             "ADD 7 alpha 900 2",
             "ADD 8 alpha 900 2",
             "ADD 9 beta 900 2",
             "QUERY alpha 1 2",
             "QUERY beta 2 2",
             "QUERY ALL 1 1",
         ])),
        ("07_func_top_ties", "functional", "Top-K amount, day, and id tie breaks.",
         assemble([
             "ADD 1 a 500 3",
             "ADD 2 b 900 5",
             "ADD 3 c 900 2",
             "ADD 4 d 900 4",
             "TOP 2 0 9",
             "TOP 5 0 9",
             "TOP 1 3 5",
         ])),
        ("08_func_report_stats", "functional", "Even/odd medians and floor averages.",
         assemble([
             "ADD 1 a 101 1",
             "ADD 2 b 202 2",
             "ADD 3 c 303 3",
             "ADD 4 d 404 4",
             "REPORT 0 9",
             "REPORT 1 2",
         ])),
        ("09_func_undo_history", "functional", "Deep undo stack drains cleanly.",
         assemble([
             "ADD 1 a 100 1",
             "ADD 2 b 200 2",
             "UPDATE 1 a 300 3",
             "BUDGET a 250",
             "UNDO",
             "UNDO",
             "UNDO",
             "UNDO",
             "UNDO",
             "QUERY ALL 0 9",
             "REPORT 0 9",
         ])),
        ("10_func_cross_command", "functional", "Budget, update, report, and undo state.",
         assemble([
             "BUDGET food 1000",
             "ADD 11 food 600 2",
             "ADD 12 food 400 3",
             "BUDGET food 1000",
             "TOP 2 0 9",
             "REPORT 0 9",
             "UPDATE 12 food 700 3",
             "REPORT 0 9",
             "UNDO",
             "REPORT 0 9",
         ])),
        ("11_edge_empty", "boundary", "Whitespace and blank lines are ignored.",
         "   \n\n\t\n  \n"),
        ("12_edge_thresholds", "boundary", "Exact amount, day, and limit boundaries.",
         assemble([
             "ADD 1 a 0 0",
             "ADD 2 b 1 10000",
             "BUDGET a 0",
             "BUDGET b 1",
             "REPORT 0 10000",
             "BUDGET b 0",
             "REPORT 0 10000",
             "QUERY ALL 0 0",
             "QUERY ALL 10000 10000",
             "QUERY ALL 1 9999",
         ])),
        ("13_edge_zero_neg_extremes", "boundary", "Zero and maximum values, negative rejection.",
         assemble([
             "ADD 1 zero 0 0",
             "ADD 2 big 1000000000 10000",
             "BUDGET zero 1000000000",
             "ADD 3 neg -1 0",
             "ADD 4 bad 100 10001",
             "ADD 5 bad2 100 -1",
             "REPORT 0 10000",
         ])),
        ("14_edge_single_and_ties", "boundary", "Single record, repeated ties, odd median.",
         assemble([
             "ADD 9 solo 777 5",
             "TOP 1 0 9",
             "TOP 3 0 9",
             "REPORT 5 5",
             "ADD 8 tie 100 5",
             "ADD 7 tie 100 5",
             "QUERY ALL 5 5",
             "TOP 2 5 5",
             "REPORT 5 5",
         ])),
        ("15_cf_early_exits", "control_flow", "Guard clauses reject invalid ranges immediately.",
         assemble([
             "ADD 1 a 100 1",
             "ADD 1 a 200 2",
             "UPDATE 99 a 100 1",
             "DELETE 88",
             "QUERY ALL 5 1",
             "REPORT 9 2",
             "UNDO",
             "UNDO",
             "QUERY ALL 0 9",
         ])),
        ("16_cf_loop_continue_break", "control_flow", "Range loops skip records and undo removes adds.",
         assemble([
             "ADD 1 a 100 0",
             "ADD 2 a 200 1",
             "ADD 3 b 300 2",
             "ADD 4 b 400 3",
             "ADD 5 c 500 4",
             "QUERY ALL 1 3",
             "TOP 3 0 4",
             "REPORT 0 1",
             "REPORT 2 4",
             "QUERY ALL 4 4",
             "UNDO",
             "UNDO",
             "QUERY ALL 0 4",
         ])),
        ("17_err_syntax_args", "error_handling", "Syntax, arity, type, and reserved word errors.",
         assemble([
             "BOGUS 1",
             "ADD 1 a",
             "ADD x a 100 1",
             "ADD 2 a 1x 0",
             "ADD 3 bad! 100 0",
             "ADD 4 all 100 0",
             "BUDGET 5",
             "QUERY ALL 5 1",
             "TOP 0 0 5",
             "TOP 2 2 3 4",
             "REPORT 1",
             "UNDO extra",
             "QUIT extra",
             "ADD 5 ok 100 1",
         ])),
        ("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery.",
         assemble([
             "DELETE 100",
             "UNDO",
             "UPDATE 9 a 100 1",
             "ADD 1 a 100 1",
             "ADD 1 b 50 2",
             "ADD 2 a 100 10001",
             "ADD 3 a 100 -1",
             "ADD 4 a -10 2",
             "BUDGET a -1",
             "QUERY a 0 10001",
             "ADD 2 b 50 3",
             "UNDO",
             "DELETE 2",
             "REPORT 0 9",
         ])),
        ("19_stress_scale", "stress", "Seven hundred deterministic mixed operations.",
         stress_scale()),
        ("20_stress_adversarial_churn", "stress", "Interleaved CRUD, undo, query, and reports.",
         stress_churn()),
        ("21_func_budget_boundary", "functional", "Equal spending is not over budget; undo restores.",
         assemble([
             "ADD 1 a 100 1",
             "ADD 2 a 200 2",
             "ADD 3 b 0 3",
             "BUDGET a 300",
             "BUDGET b 0",
             "REPORT 0 9",
             "BUDGET a 299",
             "REPORT 0 9",
             "BUDGET a 0",
             "UNDO",
             "REPORT 0 9",
         ])),
        ("22_func_undo_interleaved", "functional", "Undo walks back update, budget, delete, add.",
         assemble([
             "ADD 1 a 100 1",
             "BUDGET a 150",
             "UPDATE 1 a 150 2",
             "DELETE 1",
             "UNDO",
             "REPORT 0 9",
             "UNDO",
             "REPORT 0 9",
             "UNDO",
             "REPORT 0 9",
             "UNDO",
             "REPORT 0 9",
         ])),
    ]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p314_expenseplanner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, content in cases:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(content)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
