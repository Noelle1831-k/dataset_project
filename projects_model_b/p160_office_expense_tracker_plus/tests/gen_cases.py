"""Deterministic corpus generator for the expense tracker protocol."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
MANIFEST = {"schema_version": "2.0", "task_id": "p160_office_expense_tracker_plus",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def emit(case_id, tag, lines, description):
    """Write one input file and append its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    body = "\n".join(lines) + "\n"
    (CASES / f"{case_id}.in").write_text(body, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def scale_case():
    """Build a 650-command deterministic high-volume session."""
    lines = []
    ids = [f"E{i:04d}" for i in range(160)]
    categories = [f"CAT{i}" for i in range(8)]
    for index, expense_id in enumerate(ids):
        amount = RNG.randrange(0, 1000000)
        lines.append(f"REGISTER {expense_id} {categories[index % 8]} {amount}")
    for index, expense_id in enumerate(ids):
        amount = RNG.randrange(0, 900000)
        lines.append(f"UPDATE {expense_id} {amount} {categories[(index + 3) % 8]}")
    for expense_id in ids[:80]:
        lines.append(f"REMOVE {expense_id}")
    for index in range(100):
        lines.append(f"BUDGET {categories[index % 8]} {RNG.randrange(0, 2500000)}")
    for index in range(100):
        mode = index % 4
        if mode == 0:
            lines.append(f"REPORT STATS {categories[index % 8]}")
        elif mode == 1:
            low = RNG.randrange(0, 400000)
            lines.append(f"REPORT FILTER * {low} {low + RNG.randrange(0, 500000)}")
        elif mode == 2:
            lines.append(f"REPORT TOP {RNG.randrange(0, 12)}")
        else:
            lines.append("REPORT CATEGORIES")
    for index in range(50):
        lines.append(f"REPORT STATS {categories[index % 8]}")
    lines.append("EXIT")
    assert len(lines) - 1 == 650
    return lines


def churn_case():
    """Build interleaved create/update/remove/rollback/query cycles."""
    lines = []
    live = []
    for cycle in range(35):
        base = cycle * 10
        created = []
        for offset in range(4):
            key = f"C{base + offset:03d}"
            category = f"K{cycle % 5}"
            lines.append(f"REGISTER {key} {category} {RNG.randrange(0, 80000)}")
            created.append(key)
            live.append(key)
        for key in created[:2]:
            lines.append(f"UPDATE {key} {RNG.randrange(0, 90000)} K{cycle % 5}")
        if live:
            lines.append(f"REMOVE {live.pop(0)}")
        lines.append("ROLLBACK 1")
        lines.append(f"BUDGET K{cycle % 5} {RNG.randrange(0, 300000)}")
        lines.append(f"REPORT FILTER * 0 {RNG.randrange(10000, 120000)}")
        lines.append("ROLLBACK 2")
        lines.append(f"REPORT STATS K{cycle % 5}")
    lines.append("REPORT CATEGORIES")
    lines.append("REPORT TOP 6")
    lines.append("EXIT")
    return lines


def main():
    """Generate all 22 fixed cases and the manifest."""
    emit("01_smoke_basic", "smoke", [
        "REGISTER E001 TRAVEL 120000", "REGISTER E002 MEALS 45000",
        "REPORT STATS *", "REPORT FILTER * 0 100000", "EXIT"], "Basic registration and two reports.")
    emit("02_smoke_workflow", "smoke", [
        "BUDGET TRAVEL 100000", "REGISTER E001 TRAVEL 60000",
        "REGISTER E002 MEALS 25000", "UPDATE E002 40000 MEALS",
        "REPORT STATS TRAVEL", "REPORT FILTER * 40000 60000",
        "REPORT TOP 3", "REPORT CATEGORIES", "ROLLBACK 1",
        "REPORT CATEGORIES", "REMOVE E001", "REPORT STATS *", "EXIT"],
        "End-to-end workflow with undo and removal.")
    emit("03_func_register_update", "functional", [
        "REGISTER A1 TRAVEL 0", "REGISTER A2 MEALS 1299",
        "REGISTER A1 TRAVEL 10", "UPDATE A2 1500 SUPPLIES",
        "UPDATE A1 999999999", "REPORT STATS *",
        "UPDATE A1 1000000001", "UPDATE Z9 10", "EXIT"],
        "Registration, duplicate, and update branches.")
    emit("04_func_remove", "functional", [
        "REGISTER X1 OFFICE 500", "REGISTER X2 OFFICE 700", "REMOVE X1",
        "REMOVE X1", "REMOVE X2", "REMOVE X2", "REMOVE X3",
        "REGISTER X1 OFFICE 900", "REPORT STATS OFFICE", "EXIT"],
        "Removal lifecycle and missing identifiers.")
    emit("05_func_budget_thresholds", "functional", [
        "BUDGET FOOD 1000", "REGISTER F1 FOOD 1000", "BUDGET FOOD 1000",
        "BUDGET FOOD 999", "BUDGET FOOD 1001", "REGISTER F2 FOOD 0",
        "BUDGET FOOD 0", "REPORT STATS FOOD", "BUDGET HOUSING 0",
        "REPORT STATS HOUSING", "BUDGET HOUSING 500", "REPORT STATS HOUSING",
        "REPORT STATS *", "EXIT"], "Strict budget comparisons and empty scope.")
    emit("06_func_filter_ranges", "functional", [
        "REGISTER F1 FOOD 10", "REGISTER F2 FOOD 20", "REGISTER F3 TRAVEL 30",
        "REGISTER F4 TRAVEL 20", "REGISTER F5 MISC 0",
        "REPORT FILTER FOOD 10 20", "REPORT FILTER * 20 30",
        "REPORT FILTER FOOD 20 10", "REPORT FILTER * 31 50",
        "REPORT FILTER TRAVEL 21 29", "EXIT"],
        "Inclusive range filtering and invalid range handling.")
    emit("07_func_stats", "functional", [
        "REGISTER S1 MIX 10", "REGISTER S2 MIX 20", "REGISTER S3 MIX 30",
        "REGISTER S4 MIX 40", "REGISTER S5 MIX 50", "REGISTER S6 MIX 60",
        "REGISTER S7 MIX 70", "REGISTER S8 MIX 100", "BUDGET MIX 35",
        "REPORT STATS MIX", "REPORT STATS *", "EXIT"],
        "Mean, lower median, p90, and over-budget rollups.")
    emit("08_func_top_ties", "functional", [
        "REGISTER B1 BETA 20", "REGISTER B2 BETA 10", "REGISTER A1 ALPHA 30",
        "REGISTER D1 DELTA 20", "REGISTER G1 GAMMA 10",
        "REPORT TOP 2", "REPORT TOP 10", "REPORT TOP 0",
        "REPORT FILTER * 20 30", "EXIT"], "Leaderboard ties break by category and id.")
    emit("09_func_rollback_chain", "functional", [
        "REGISTER R1 A 100", "BUDGET A 50", "UPDATE R1 200", "REMOVE R1",
        "REGISTER R2 B 300", "ROLLBACK 2", "REPORT CATEGORIES",
        "ROLLBACK 1", "REPORT FILTER * 0 999", "ROLLBACK 10",
        "REPORT CATEGORIES", "ROLLBACK 0", "ROLLBACK 1",
        "REGISTER R9 C 400", "EXIT"], "Multi-step rollback replay and exhaustion.")
    emit("10_func_categories", "functional", [
        "BUDGET TRAVEL 500", "BUDGET MEALS 0", "REGISTER C1 TRAVEL 500",
        "REGISTER C2 TRAVEL 1", "REGISTER C3 MEALS 0",
        "REPORT CATEGORIES", "REGISTER C4 MISC 5", "REPORT CATEGORIES",
        "REPORT TOP 10", "EXIT"], "Budget-only, spend-only, and overrun category rows.")
    emit("11_edge_empty", "boundary", [
        "REPORT FILTER * 0 100", "REPORT STATS *", "REPORT TOP 5",
        "REPORT CATEGORIES", "ROLLBACK 0", "ROLLBACK 5",
        "REMOVE X", "UPDATE X 1", "EXIT"], "All reports and mutations on empty state.")
    emit("12_edge_thresholds", "boundary", [
        "BUDGET CAP 100", "REGISTER T1 CAP 99", "REGISTER T2 CAP 1",
        "REPORT STATS CAP", "BUDGET CAP 99", "REGISTER T3 CAP 0",
        "REPORT STATS CAP", "UPDATE T1 1000000000",
        "REGISTER MAX MAXCAT 1000000000",
        "REPORT FILTER MAXCAT 1000000000 1000000000", "ROLLBACK 0", "EXIT"],
        "Exact budget, amount, and inclusive range thresholds.")
    emit("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER Z1 ZERO 0", "UPDATE Z1 0", "REGISTER Z2 ODD 000000001",
        "REGISTER Z3 NEG -1", "REGISTER Z4 HUGE 1000000001",
        "REGISTER Z5 BIG 1000000000", "REPORT STATS ZERO",
        "REPORT FILTER * 0 1", "REPORT TOP 1", "EXIT"],
        "Zero values, leading zeros, negatives, and integer ceilings.")
    emit("14_edge_single_and_ties", "boundary", [
        "REGISTER ONE ONE 500", "REPORT STATS *", "REPORT TOP 1",
        "REPORT FILTER * 500 500", "REGISTER T2 TIE 500",
        "REGISTER T3 TIE 500", "REPORT TOP 2",
        "REPORT FILTER * 500 500", "UPDATE T2 400", "EXIT"],
        "Single-record statistics and deterministic equal-value ties.")
    emit("15_cf_early_exits", "control_flow", [
        "START", "EXIT now", "", "REPORT", "rePort stats *",
        "QUIT", "REGISTER ignored A 1", "EXIT"], "Exit guards stop input processing promptly.")
    emit("16_cf_loop_continue_break", "control_flow", [
        "", "REGISTER L1 A 10", "# note", "REGISTER L2 A -5",
        "REGISTER L3 B 20", "REPORT FILTER * 5 25", "ROLLBACK 0",
        "REPORT STATS A", "ROLLBACK 99", "REPORT STATS A",
        "UPDATE NOPE 100", "BUDGET A 0", "REPORT STATS A", "EXIT"],
        "Recoverable loop iterations, no-op guards, and exhausted rollback.")
    emit("17_err_syntax_args", "error_handling", [
        ",,", "REGISTER", "REGISTER id cat", "REGISTER bad/name A 1",
        "REGISTER id bad?cat 1", "REGISTER id A x1", "REGISTER id A 1.5",
        "REGISTER id A -5", "BUDGET A", "ROLLBACK one", "REPORT WAT",
        "REPORT FILTER A 1", "UPDATE id 1 extra extra",
        "REGISTER id A 25", "REPORT STATS A", "EXIT"],
        "Bad syntax, arity, identifiers, and numeric types with recovery.")
    emit("18_err_domain_recovery", "error_handling", [
        "REGISTER D1 A 10", "REGISTER D1 A 20", "UPDATE D1 30", "REMOVE D1",
        "UPDATE D1 1", "REMOVE D1", "BUDGET A 25",
        "BUDGET A 18446744073709551616", "REPORT FILTER * 10 5",
        "REPORT STATS A", "ROLLBACK 2", "REPORT STATS A", "EXIT"],
        "Duplicate/not-found/range errors followed by rollback recovery.")
    emit("21_func_mixed_scope", "functional", [
        "BUDGET FOOD 5000", "BUDGET TRAVEL 1000", "BUDGET EMPTY 0",
        "REGISTER M1 FOOD 4999", "REGISTER M2 FOOD 2", "REGISTER M3 TRAVEL 0",
        "REPORT STATS FOOD", "REPORT STATS TRAVEL", "REPORT STATS EMPTY",
        "REPORT STATS *", "REPORT FILTER FOOD 0 5000", "REPORT TOP 4", "EXIT"],
        "Wildcard versus category scopes and empty budgeted categories.")
    emit("22_err_rollback_bounds", "error_handling", [
        "ROLLBACK -1", "ROLLBACK 2", "ROLLBACK 1001", "BUDGET B 0",
        "REGISTER B1 B 0", "REGISTER B2 B 1000000000",
        "REPORT STATS B", "BUDGET B 18446744073709551615",
        "ROLLBACK 0", "ROLLBACK 1", "REPORT STATS B", "EXIT"],
        "Rollback argument bounds and restoration of zero-budget state.")
    emit("19_stress_scale", "stress", scale_case(), "650 deterministic bulk ledger operations.")
    emit("20_stress_adversarial_churn", "stress", churn_case(),
         "Interleaved create/update/remove/rollback/report churn.")
    manifest_path = HERE / "manifest.json"
    manifest_path.write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(MANIFEST['cases'])} cases")


if __name__ == "__main__":
    main()
