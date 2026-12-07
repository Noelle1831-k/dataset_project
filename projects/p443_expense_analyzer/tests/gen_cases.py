"""Deterministic test-case generator for the Expense Analyzer project."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(2026)

CATS = ["groceries", "rent", "utilities", "transport", "dining",
        "health", "tech", "fun", "tuition", "misc"]


def case_list():
    """Build the ordered (id, tag, description, input-lines) case table."""
    cases = []

    cases.append(("01_smoke_basic", "smoke", "Single add and list round-trip",
                  ["ADD 1 groceries 1200 3", "LIST", "REPORT"]))
    cases.append(("02_smoke_workflow", "smoke", "Budget, rank and report across two categories",
                  ["ADD 1 groceries 5000 2", "ADD 2 fun 2500 4",
                   "BUDGET groceries 4000", "BUDGET fun 3000",
                   "RANK 5", "REPORT", "LIST", "QUIT"]))

    cases.append(("03_func_crud_cycle", "functional", "Add, update, delete with total recomputation",
                  ["ADD 10 rent 90000 1", "ADD 11 dining 2100 2",
                   "UPDATE 11 3300 5", "DEL 10", "LIST",
                   "UPDATE 99 100 1", "REPORT"]))
    cases.append(("04_func_budget_thresholds", "functional", "Budget deltas at exact and near limits",
                  ["BUDGET rent 10000", "ADD 1 rent 10000 1",
                   "BUDGET fun 10000", "ADD 2 fun 10001 2",
                   "BUDGET misc 2000", "ADD 3 misc 1800 3",
                   "REPORT", "RANK 3"]))
    cases.append(("05_func_rank_ties", "functional", "Equal-spend ties broken by category name",
                  ["ADD 1 tech 400 1", "ADD 2 fun 400 1", "ADD 3 misc 400 1",
                   "ADD 4 rent 900 1", "RANK 2", "RANK 4", "RANK 9"]))
    cases.append(("06_func_undo_stack", "functional", "Undo replays add, update, delete and budget inverses",
                  ["ADD 1 groceries 1000 1", "UPDATE 1 2000 2",
                   "DEL 1", "UNDO", "LIST", "UNDO", "UNDO",
                   "BUDGET groceries 500", "UNDO", "REPORT"]))
    cases.append(("07_func_cross_state", "functional", "Category budgets survive deletes and reports",
                  ["ADD 1 utilities 3000 6", "ADD 2 utilities 2000 7",
                   "BUDGET utilities 4000", "DEL 1",
                   "RANK 3", "REPORT", "LIST"]))
    cases.append(("08_func_multi_category", "functional", "Aggregation across five categories",
                  ["ADD 1 groceries 1500 1", "ADD 2 groceries 2500 2",
                   "ADD 3 transport 900 3", "ADD 4 health 4400 4",
                   "ADD 5 fun 1200 5", "BUDGET groceries 5000",
                   "BUDGET health 4000", "RANK 5", "REPORT"]))
    cases.append(("09_func_undo_empty", "functional", "Undo on an empty stack stays stable",
                  ["UNDO", "UNDO", "LIST", "ADD 7 misc 800 9", "UNDO", "UNDO", "REPORT"]))
    cases.append(("10_func_day_values", "functional", "Days spread across the month",
                  ["ADD 1 rent 100 1", "ADD 2 rent 200 15", "ADD 3 rent 300 31",
                   "BUDGET rent 500", "REPORT", "RANK 1", "LIST"]))

    cases.append(("11_edge_empty", "boundary", "Empty and whitespace-only input",
                  ["", "   ", "\t", ""]))
    cases.append(("12_edge_thresholds", "boundary", "Exact equality sweeps across spend and budget",
                  ["BUDGET a 100", "ADD 1 a 100 1", "REPORT",
                   "BUDGET a 100", "ADD 1 a 101 2", "REPORT",
                   "BUDGET b 0", "ADD 2 b 1 3", "REPORT"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero budgets, negative and oversized numbers",
                  ["BUDGET zero 0", "ADD 1 zero 0 0", "ADD 2 zero -5 1",
                   "ADD -3 zero 500 1", "ADD 4 zero 100000000 31",
                   "ADD 5 zero 100000001 1", "ADD 6 zero 700 32", "REPORT"]))
    cases.append(("14_edge_single_and_ties", "boundary", "Single record and full tie ordering",
                  ["ADD 1 solo 999 31", "LIST", "RANK 1", "REPORT",
                   "ADD 2 alpha 999 31", "ADD 3 beta 999 31",
                   "ADD 4 gamma 999 31", "RANK 50", "RANK 0", "RANK 51"]))

    cases.append(("15_cf_early_exits", "control_flow", "Guard clauses and short-circuit validation",
                  ["ADD", "ADD 1", "ADD 1 groceries", "ADD 1 groceries 100",
                   "ADD 1 groceries 100 1", "ADD 1 groceries 100 1",
                   "BUDGET", "BUDGET groceries", "BUDGET groceries -1",
                   "BUDGET groceries 300", "DEL", "DEL 42", "LIST"]))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Loop filtering with continue and quit short-circuit",
                  ["ADD 1 misc 10 1", "ADD 2 misc 20 2", "ADD 3 misc 30 3",
                   "BUDGET misc 15", "DEL 2", "LIST", "REPORT",
                   "RANK 2", "QUIT", "ADD 9 misc 99 9", "LIST"]))

    cases.append(("17_err_syntax_args", "error_handling", "Bad arity, types and unknown commands",
                  ["ADD 1 groceries abc 1", "ADD x groceries 100 1",
                   "UPDATE 1 100", "RANK", "RANK two", "NOPE 1",
                   "LIST", "REPORT"]))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
                  ["ADD 1 bad*cat 100 1", "ADD 2 ok 100 1",
                   "DEL 2", "UPDATE 2 100 1", "UNDO", "LIST",
                   "BUDGET bad*cat 50", "REPORT", "RANK 2"]))

    cases.append(("19_stress_scale", "stress", "Hundreds of deterministic ledger operations",
                  stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", "Interleaved churn with undo and queries",
                  stress_churn()))

    return cases


def stress_scale():
    """Build a large deterministic command stream with periodic reports."""
    lines = []
    for i in range(1, 121):
        cat = CATS[i % len(CATS)]
        lines.append("ADD %d %s %d %d" % (i, cat, RNG.randint(100, 9000), RNG.randint(1, 31)))
    for name in CATS:
        lines.append("BUDGET %s %d" % (name, RNG.randint(500, 60000)))
    for i in range(1, 61, 3):
        lines.append("UPDATE %d %d %d" % (i, RNG.randint(200, 12000), RNG.randint(1, 31)))
    for i in range(2, 41, 4):
        lines.append("DEL %d" % i)
    for step in range(6):
        lines.append("RANK %d" % (step * 3 + 1))
        lines.append("REPORT")
    lines.append("LIST")
    lines.append("RANK 10")
    return lines


def stress_churn():
    """Heavy mixed churn: add/update/delete/undo plus repeated queries."""
    lines = []
    live = []
    eid = 1
    for step in range(90):
        action = step % 7
        if action == 0 or action == 3:
            cat = CATS[eid % len(CATS)]
            lines.append("ADD %d %s %d %d" % (eid, cat, RNG.randint(150, 8000),
                                              RNG.randint(1, 31)))
            live.append(eid)
            eid += 1
        elif action == 1 and live:
            pick = live[RNG.randrange(len(live))]
            lines.append("UPDATE %d %d %d" % (pick, RNG.randint(200, 9000),
                                             RNG.randint(1, 31)))
        elif action == 2 and live:
            pick = live[RNG.randrange(len(live))]
            lines.append("DEL %d" % pick)
            live.remove(pick)
            lines.append("UNDO")
            live.append(pick)
        elif action == 4:
            lines.append("BUDGET %s %d" % (CATS[step % len(CATS)],
                                           RNG.randint(0, 20000)))
            lines.append("UNDO")
        elif action == 5:
            lines.append("RANK %d" % RNG.randint(1, 8))
        else:
            lines.append("REPORT")
            lines.append("LIST")
    lines.append("UNDO")
    lines.append("REPORT")
    return lines


def main():
    """Write every .in file plus the manifest."""
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p443_expense_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, lines in case_list():
        rel = "cases/%s.in" % cid
        path = os.path.join(HERE, rel)
        with open(path, "w", encoding="utf-8") as fh:
            fh.write("\n".join(lines))
            if lines:
                fh.write("\n")
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": rel,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("wrote %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
