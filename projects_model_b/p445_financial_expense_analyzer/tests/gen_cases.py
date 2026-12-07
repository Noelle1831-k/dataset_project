"""Generate the deterministic 20-case semantic suite for Model B."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
TASK_ID = "p445_financial_expense_analyzer"
CASES.mkdir(parents=True, exist_ok=True)


def emit(case_id, tag, description, lines):
    """Write one input file and register its manifest row."""
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    """Build all cases and the exact manifest schema."""
    rows = []
    rows.append(emit("01_smoke_basic", "smoke", "Two expenses, a budget and a compact summary.", [
        "BUDGET food 10000",
        "REGISTER a1 food 2500 1",
        "REGISTER a2 food 5000 2",
        "REPORT SUMMARY",
        "EXIT",
    ]))
    rows.append(emit("02_smoke_workflow", "smoke", "Cross-command workflow with update, remove, rollback and reports.", [
        "BUDGET transport 12000",
        "BUDGET utilities 7000",
        "REGISTER t1 transport 4000 3",
        "REGISTER u1 utilities 2500 4",
        "REPORT SUMMARY",
        "REPORT CATEGORY transport",
        "REPORT TOP 2",
        "UPDATE t1 6500 5",
        "REMOVE u1",
        "ROLLBACK 2",
        "REPORT SUMMARY",
        "EXIT",
    ]))
    rows.append(emit("03_func_budget_upsert", "functional", "Budget replacement, zero budget and two rollback depths.", [
        "BUDGET food 10000",
        "BUDGET food 8000",
        "REGISTER f1 food 3000 4",
        "BUDGET fuel 0",
        "REPORT SUMMARY",
        "REGISTER f2 food 4500 5",
        "UPDATE f1 6000 6",
        "ROLLBACK 2",
        "REPORT SUMMARY",
        "ROLLBACK 1",
        "REPORT SUMMARY",
        "EXIT",
    ]))
    rows.append(emit("04_func_update_remove", "functional", "Update mutable fields and remove several records.", [
        "BUDGET food 20000",
        "BUDGET rent 40000",
        "REGISTER a1 food 1100 1",
        "REGISTER a2 food 2200 2",
        "REGISTER a3 food 3300 3",
        "REGISTER r1 rent 12000 4",
        "UPDATE a2 9000 20",
        "UPDATE a1 500 30",
        "REMOVE a3",
        "REMOVE r1",
        "REPORT CATEGORY food",
        "REPORT CATEGORY rent",
        "REPORT SUMMARY",
        "EXIT",
    ]))
    rows.append(emit("05_func_rollback_mutations", "functional", "Rollback restores a removal and then unwinds older mutations.", [
        "BUDGET misc 30000",
        "REGISTER a misc 1000 1",
        "REGISTER b misc 2000 2",
        "UPDATE a 3000 3",
        "REMOVE b",
        "REPORT CATEGORY misc",
        "ROLLBACK 1",
        "REPORT CATEGORY misc",
        "ROLLBACK 3",
        "REPORT SUMMARY",
        "EXIT",
    ]))
    rows.append(emit("06_func_rollback_chains", "functional", "Budget upserts and removals are undone by chained rollbacks.", [
        "BUDGET food 500",
        "REGISTER f1 food 100 1",
        "BUDGET food 900",
        "BUDGET fuel 300",
        "UPDATE f1 700 2",
        "REMOVE f1",
        "ROLLBACK 2",
        "REPORT CATEGORY food",
        "ROLLBACK 2",
        "REPORT SUMMARY",
        "ROLLBACK 2",
        "REPORT SUMMARY",
        "EXIT",
    ]))
    rows.append(emit("07_func_filter_sort_ties", "functional", "Category filter with amount-descending and id-ascending ties.", [
        "BUDGET misc 10000",
        "REGISTER t1 misc 500 1",
        "REGISTER t2 misc 500 2",
        "REGISTER t3 misc 700 3",
        "REGISTER t4 misc 500 4",
        "REGISTER t0 misc 100 5",
        "UPDATE t1 900 6",
        "REPORT CATEGORY misc",
        "REPORT TOP 4",
        "EXIT",
    ]))
    rows.append(emit("08_func_top_leaderboard", "functional", "Global top-K ties and clamping when k exceeds the population.", [
        "BUDGET one 9000",
        "BUDGET two 9000",
        "BUDGET three 9000",
        "REGISTER a one 400 1",
        "REGISTER b two 800 2",
        "REGISTER c three 800 3",
        "REGISTER d one 400 4",
        "REGISTER e two 1200 5",
        "REPORT TOP 3",
        "REPORT TOP 9",
        "EXIT",
    ]))
    rows.append(emit("09_func_threshold_alerts", "functional", "Exact 90 percent watch, equality and overspend alert branches.", [
        "BUDGET under 1000",
        "BUDGET watch 1000",
        "BUDGET equal 1000",
        "BUDGET over 1000",
        "REGISTER u1 under 899 1",
        "REGISTER w1 watch 900 2",
        "REGISTER e1 equal 1000 3",
        "REGISTER o1 over 1001 4",
        "REPORT SUMMARY",
        "REPORT TOP 4",
        "EXIT",
    ]))
    rows.append(emit("10_func_metrics_median", "functional", "Even and odd median branches plus nearest-rank p90.", [
        "BUDGET even 9000",
        "BUDGET odd 9000",
        "REGISTER e1 even 1 1",
        "REGISTER e2 even 2 2",
        "REGISTER e3 even 3 3",
        "REGISTER e4 even 4 4",
        "REGISTER o1 odd 10 5",
        "REGISTER o2 odd 20 6",
        "REGISTER o3 odd 30 7",
        "REPORT CATEGORY even",
        "REPORT CATEGORY odd",
        "EXIT",
    ]))
    rows.append(emit("11_edge_empty", "boundary", "Empty blank-line stream, empty summary and empty leaderboard.", [
        "",
        "   ",
        "REPORT SUMMARY",
        "REPORT TOP 1",
        "REPORT CATEGORY absent",
        "EXIT",
    ]))
    rows.append(emit("12_edge_thresholds", "boundary", "Sweep just below, exactly at and just above policy thresholds.", [
        "BUDGET b899 1000",
        "BUDGET b900 1000",
        "BUDGET b1000 1000",
        "BUDGET b1001 1000",
        "BUDGET zero 0",
        "REGISTER a b899 899 1",
        "REGISTER b b900 900 2",
        "REGISTER c b1000 1000 3",
        "REGISTER d b1001 1001 4",
        "REGISTER z zero 0 5",
        "REPORT SUMMARY",
        "EXIT",
    ]))
    rows.append(emit("13_edge_zero_neg_extremes", "boundary", "Zero values, maximum amounts and day endpoints.", [
        "BUDGET zero 0",
        "BUDGET max 1000000000",
        "REGISTER z1 zero 0 1",
        "REPORT SUMMARY",
        "REGISTER z2 zero 1 366",
        "REGISTER m max 1000000000 100",
        "UPDATE m 0 1",
        "REPORT SUMMARY",
        "REPORT TOP 3",
        "EXIT",
    ]))
    rows.append(emit("14_edge_single_and_ties", "boundary", "Single-entity metrics and equal-spend tie ordering.", [
        "BUDGET alpha 1000",
        "BUDGET beta 1000",
        "REGISTER only alpha 100 1",
        "REPORT SUMMARY",
        "REPORT CATEGORY alpha",
        "REGISTER b1 beta 100 2",
        "REGISTER a9 alpha 100 3",
        "REPORT TOP 5",
        "REPORT CATEGORY beta",
        "EXIT",
    ]))
    rows.append(emit("15_cf_early_exits", "control_flow", "EXIT breaks the read loop before trailing invalid commands.", [
        "REPORT SUMMARY",
        "EXIT",
        "REGISTER ghost ghost 1 1",
        "BUDGET x 1",
        "REPORT TOP 1",
    ]))
    rows.append(emit("16_cf_loop_continue_break", "control_flow", "Blank lines are skipped and an explicit EXIT breaks the loop.", [
        "",
        "BUDGET gas 500",
        "",
        "REGISTER g1 gas 100 1",
        "REGISTER g2 gas 200 2",
        "REPORT CATEGORY gas",
        "",
        "REMOVE g1",
        "REPORT TOP 3",
        "EXIT",
        "REMOVE g2",
    ]))
    rows.append(emit("17_err_syntax_args", "error_handling", "Bad arity, bad types and bad report modes without mutation.", [
        "BUDGET",
        "BUDGET too 100 1",
        "BUDGET BadCat 10",
        "REGISTER",
        "REGISTER bad! food 10 1",
        "REGISTER r1 Cat 10 1",
        "REGISTER r1 food -1 1",
        "REGISTER r1 food 10 0",
        "UPDATE missing 5 2",
        "REMOVE !!",
        "ROLLBACK 5",
        "REPORT",
        "REPORT NOPE",
        "REPORT CATEGORY no_such",
        "REPORT TOP -1",
        "REPORT TOP 0",
        "EXIT",
    ]))
    rows.append(emit("18_err_domain_recovery", "error_handling", "Duplicates, missing ids and no-history errors followed by valid recovery.", [
        "BUDGET food 100",
        "REGISTER a food 50 1",
        "REGISTER a food 60 2",
        "REMOVE nope",
        "UPDATE a 70 3",
        "ROLLBACK 9",
        "REPORT CATEGORY food",
        "REGISTER b food 2000000000 4",
        "UPDATE a 80 5",
        "REMOVE a",
        "REPORT SUMMARY",
        "ROLLBACK 2",
        "REPORT CATEGORY food",
        "EXIT",
    ]))
    stress_rows = []
    rng = random.Random(7777)
    categories = [f"cat{i}" for i in range(6)]
    for category in categories:
        stress_rows.append(f"BUDGET {category} {rng.randrange(100000, 1000001)}")
    ids = []
    for i in range(300):
        ident = f"x{i:04d}"
        ids.append(ident)
        category = categories[i % 6]
        stress_rows.append(f"REGISTER {ident} {category} {rng.randrange(0, 250001)} {rng.randrange(1, 367)}")
    for _ in range(130):
        ident = rng.choice(ids)
        stress_rows.append(f"UPDATE {ident} {rng.randrange(0, 250001)} {rng.randrange(1, 367)}")
    alive = set(ids)
    for _ in range(70):
        ident = rng.choice(sorted(alive))
        alive.remove(ident)
        stress_rows.append(f"REMOVE {ident}")
    for _ in range(25):
        stress_rows.append(f"ROLLBACK {rng.randrange(0, 9)}")
    for i in range(40):
        mode = i % 3
        if mode == 0:
            stress_rows.append("REPORT SUMMARY")
        elif mode == 1:
            stress_rows.append(f"REPORT CATEGORY {categories[i % 6]}")
        else:
            stress_rows.append(f"REPORT TOP {rng.randrange(1, 13)}")
    stress_rows.append("EXIT")
    rows.append(emit("19_stress_scale", "stress", "More than five hundred deterministic mutations and reports.", stress_rows))

    churn = []
    for i in range(50):
        category = ["food", "rent", "fun", "travel"][i % 4]
        ident = f"ch{i:03d}"
        churn.extend([
            f"BUDGET {category} {5000 + i * 10}",
            f"REGISTER {ident} {category} {100 + i} {1 + i % 300}",
            f"UPDATE {ident} {500 + i} {1 + i % 300}",
            "REPORT TOP 2",
            "ROLLBACK 1",
            f"REMOVE {ident}",
            "REPORT SUMMARY",
        ])
    churn.append("EXIT")
    rows.append(emit("20_stress_adversarial_churn", "stress", "Fifty interleaved create-update-rollback-remove-report cycles.", churn))

    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": rows,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(rows)} cases")


if __name__ == "__main__":
    main()
