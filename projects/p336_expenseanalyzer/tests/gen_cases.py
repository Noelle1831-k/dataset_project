import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)


def emit(case_id, tag, lines, description):
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


def build():
    cases = []

    cases.append(("01_smoke_basic", "smoke", [
        "ADD food 1250 lunch",
        "ADD rent 90000 monthly",
        "LIST",
        "QUIT",
    ], "Two expenses then a full listing."))

    cases.append(("02_smoke_workflow", "smoke", [
        "LIMIT 100000",
        "INCOME salary 250000",
        "ADD food 3200 groceries",
        "ADD travel 15000 flight",
        "STATS",
        "BALANCE",
        "QUIT",
    ], "Budget limit, income, two expenses, report and balance."))

    cases.append(("03_func_add_list", "functional", [
        "ADD food 500 snack",
        "ADD food 700",
        "ADD books 2200 novel",
        "ADD food 120",
        "LIST food",
        "LIST books",
        "LIST",
    ], "Category filtering and per-kind totals."))

    cases.append(("04_func_income_balance", "functional", [
        "INCOME salary 500000",
        "INCOME gift 15000",
        "ADD rent 200000",
        "ADD food 45000",
        "BALANCE",
        "STATS",
    ], "Income aggregation and net balance arithmetic."))

    cases.append(("05_func_update_delete", "functional", [
        "ADD food 1000 a",
        "ADD travel 2000 b",
        "ADD books 3000 c",
        "UPD 2 2500",
        "DEL 1",
        "LIST",
        "UPD 99 500",
        "DEL 42",
        "LIST",
    ], "Updates, deletes, then not-found errors."))

    cases.append(("06_func_undo_chain", "functional", [
        "ADD food 1000",
        "ADD food 2000",
        "ADD food 3000",
        "UNDO",
        "LIST",
        "UNDO",
        "LIST",
        "UPD 1 5000",
        "UNDO",
        "LIST",
    ], "Multi-step undo restores entries and prior amounts."))

    cases.append(("07_func_top_ranking", "functional", [
        "ADD food 900",
        "ADD travel 900",
        "ADD rent 5000",
        "ADD books 900",
        "INCOME salary 99999",
        "TOP 3",
        "TOP 10",
        "TOP 1",
    ], "Ranking ties break by ascending id; income excluded."))

    cases.append(("08_func_stats_report", "functional", [
        "ADD a 100",
        "ADD b 250",
        "ADD c 400",
        "ADD d 1000",
        "INCOME pay 2000",
        "STATS",
    ], "Mean and lower-middle median on four expenses."))

    cases.append(("09_func_limit_thresholds", "functional", [
        "LIMIT 5000",
        "INCOME pay 8000",
        "ADD food 2000",
        "ADD food 3000",
        "BALANCE",
        "ADD food 1",
        "BALANCE",
        "LIMIT 3000",
        "BALANCE",
        "STATS",
    ], "Budget status transitions ok -> over."))

    cases.append(("10_func_cross_command", "functional", [
        "ADD food 400",
        "LIMIT 10000",
        "INCOME salary 30000",
        "ADD rent 6000",
        "TOP 2",
        "DEL 1",
        "STATS",
        "UNDO",
        "LIST",
        "BALANCE",
    ], "Undo after delete restores both row and totals."))

    cases.append(("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t\t",
    ], "Whitespace-only stdin yields no output."))

    cases.append(("12_edge_thresholds", "boundary", [
        "LIMIT 1000",
        "ADD food 1000",
        "BALANCE",
        "ADD food 1",
        "BALANCE",
        "LIMIT 1001",
        "BALANCE",
        "LIMIT 1000",
        "ADD food 1",
        "STATS",
    ], "Exact equality versus one-cent overflow."))

    cases.append(("13_edge_zero_neg_extremes", "boundary", [
        "ADD food 0",
        "ADD food -5",
        "LIMIT 0",
        "LIMIT -100",
        "TOP 0",
        "UPD 1 0",
        "DEL -1",
        "INCOME pay 1000000000",
        "ADD food 1000000000",
        "ADD food 1000000001",
        "STATS",
    ], "Non-positive and out-of-range numeric arguments."))

    cases.append(("14_edge_single_and_ties", "boundary", [
        "ADD only 777",
        "TOP 5",
        "STATS",
        "ADD tie 777",
        "ADD tie 777",
        "TOP 3",
        "BALANCE",
    ], "Single row then a three-way amount tie."))

    cases.append(("15_cf_early_exits", "control_flow", [
        "STATS",
        "UNDO",
        "DEL 1",
        "QUIT",
        "ADD food 100",
        "LIST",
    ], "Early exit on QUIT ignores trailing commands."))

    cases.append(("16_cf_loop_continue_break", "control_flow", [
        "ADD food 100",
        "ADD food 200",
        "ADD travel 300",
        "ADD food 400",
        "ADD books 500",
        "LIST food",
        "TOP 4",
        "DEL 2",
        "LIST",
        "UNDO",
        "LIST food",
        "STATS",
    ], "Filtered scans and ranking loops over mixed categories."))

    cases.append(("17_err_syntax_args", "error_handling", [
        "ADD",
        "ADD food",
        "ADD food abc",
        "ADD Food 100",
        "ADD food 100 two notes",
        "LIST a b",
        "TOP",
        "TOP two",
        "UPD 1",
        "LIMIT 100 200",
        "NOPE 1",
        "BALANCE extra",
        "ADD food 100 ok",
        "LIST",
    ], "Every malformed shape followed by a valid recovery."))

    cases.append(("18_err_domain_recovery", "error_handling", [
        "DEL 5",
        "UPD 7 100",
        "ADD food 100",
        "DEL 5",
        "UPD 7 100",
        "ADD food 200",
        "DEL 1",
        "UPD 1 999",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ], "Missing ids, then recovery through add/undo."))

    lines = []
    alive = []
    total_exp = 0
    for step in range(600):
        pick = RNG.randint(0, 9)
        if pick <= 3:
            cat = RNG.choice(["food", "rent", "travel", "books", "tech", "misc"])
            amt = RNG.randint(1, 9000)
            lines.append("ADD %s %d n%d" % (cat, amt, step))
            alive.append(step + 1)
        elif pick == 4:
            lines.append("INCOME salary %d" % RNG.randint(1000, 500000))
        elif pick == 5 and alive:
            eid = RNG.choice(alive)
            lines.append("UPD %d %d" % (eid, RNG.randint(1, 9000)))
        elif pick == 6 and len(alive) > 3:
            idx = RNG.randrange(len(alive))
            lines.append("DEL %d" % alive[idx])
            alive.pop(idx)
        elif pick == 7:
            lines.append("TOP %d" % RNG.randint(1, 6))
        elif pick == 8:
            lines.append("LIST %s" % RNG.choice(["food", "rent", "travel"]))
        else:
            lines.append("STATS")
    lines.append("UNDO")
    lines.append("BALANCE")
    cases.append(("19_stress_scale", "stress", lines, "600 deterministic mixed commands."))

    churn = []
    for step in range(180):
        mod = step % 9
        if mod == 0:
            churn.append("ADD food %d c%d" % (RNG.randint(1, 700), step))
        elif mod == 1:
            churn.append("ADD travel %d" % RNG.randint(1, 700))
        elif mod == 2:
            churn.append("DEL %d" % RNG.randint(1, 40))
        elif mod == 3:
            churn.append("UNDO")
        elif mod == 4:
            churn.append("LIST food")
        elif mod == 5:
            churn.append("TOP 4")
        elif mod == 6:
            churn.append("STATS")
        elif mod == 7:
            churn.append("LIMIT %d" % RNG.randint(100, 5000))
        else:
            churn.append("UPD %d %d" % (RNG.randint(1, 40), RNG.randint(1, 900)))
    churn.append("BALANCE")
    cases.append(("20_stress_adversarial_churn", "stress", churn, "Interleaved add/del/undo/query churn."))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p336_expenseanalyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, lines, description in cases:
        emit(case_id, tag, lines, description)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


build()
