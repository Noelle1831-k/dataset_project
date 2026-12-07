"""Generate deterministic finance protocol cases and their manifest."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
CATS = ("food", "rent", "travel", "salary", "health", "misc")


def case(cid, tag, description, commands):
    text = "\n".join(commands) + "\n"
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/{}.in".format(cid),
        "out_file": "cases/{}.out".format(cid),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_text": text,
    }


def build_cases():
    rows = []
    rows.append(case("01_smoke_basic", "smoke", "Create account, record both kinds, report and rank.",
        ["ACCOUNT a1 Alice", "RECORD t1 a1 10000 salary income",
         "RECORD t2 a1 2500 food expense", "REPORT a1",
         "FILTER a1 all 0 100000", "REPORT top 5", "EXIT"]))
    rows.append(case("02_smoke_workflow", "smoke", "Two-account ledger workflow with update and rollback.",
        ["ACCOUNT aa Alpha", "ACCOUNT bb Beta", "RECORD x aa 700 salary income",
         "RECORD y bb 300 rent expense", "UPDATE x 900 salary",
         "ROLLBACK 1", "REPORT top 2", "REPORT aa", "EXIT"]))
    rows.append(case("03_func_ledger_flow", "functional", "Full create-record-report-filter flow.",
        ["ACCOUNT f1 Fin", "RECORD t1 f1 42000 salary income",
         "RECORD t2 f1 9000 rent expense", "RECORD t3 f1 1200 food expense",
         "REPORT f1", "FILTER f1 expense 1000 10000", "EXIT"]))
    rows.append(case("04_func_update_adjustments", "functional", "Updates adjust balances and aggregates.",
        ["ACCOUNT u1 User", "RECORD i u1 50000 salary income",
         "RECORD e u1 8000 food expense", "UPDATE i 60000 salary",
         "UPDATE e 9500 food", "REPORT u1", "ROLLBACK 2", "REPORT u1", "EXIT"]))
    rows.append(case("05_func_remove_reverse", "functional", "Removal reverses totals and permits re-record.",
        ["ACCOUNT r1 Rem", "RECORD one r1 25000 gift income",
         "RECORD two r1 4000 travel expense", "REMOVE two",
         "REPORT r1", "RECORD two r1 6000 travel expense",
         "FILTER r1 all 0 30000", "EXIT"]))
    rows.append(case("06_func_filter_windows", "functional", "All, income and expense predicate windows.",
        ["ACCOUNT w1 Win", "RECORD a w1 1500 food expense",
         "RECORD b w1 15000 salary income", "RECORD c w1 800 travel expense",
         "RECORD d w1 1500 misc income", "FILTER w1 all 1500 15000",
         "FILTER w1 income 0 99999", "FILTER w1 expense 900 1600", "EXIT"]))
    rows.append(case("07_func_rollback_chain", "functional", "Long rollback reverses update/remove/record.",
        ["ACCOUNT c1 Chain", "RECORD t1 c1 10000 salary income",
         "RECORD t2 c1 3000 food expense", "UPDATE t2 3500 food",
         "REMOVE t1", "ROLLBACK 2", "REPORT c1",
         "ROLLBACK 2", "REPORT c1", "FILTER c1 all 0 20000", "EXIT"]))
    rows.append(case("08_func_report_metrics", "functional", "Median, top category and negative savings bps.",
        ["ACCOUNT m1 Metric", "RECORD i m1 45000 salary income",
         "RECORD e1 m1 12000 rent expense", "RECORD e2 m1 13000 food expense",
         "RECORD e3 m1 14000 travel expense", "RECORD e4 m1 15000 health expense",
         "REPORT m1", "FILTER m1 expense 12000 15000", "EXIT"]))
    rows.append(case("09_func_ranking_ties", "functional", "Leaderboard tie order and top clipping.",
        ["ACCOUNT z9 Zed", "ACCOUNT a9 Ann", "ACCOUNT m9 Max",
         "RECORD zz z9 500 gift income", "RECORD aa a9 900 salary income",
         "RECORD ae a9 400 food expense", "RECORD mm m9 700 salary income",
         "REPORT top 2", "REPORT top 20", "EXIT"]))
    rows.append(case("10_func_cross_state", "functional", "State survives filter/report and partial rollback.",
        ["ACCOUNT s1 State", "ACCOUNT s2 Other",
         "RECORD p s1 20000 salary income", "RECORD q s1 5000 rent expense",
         "RECORD r s2 3000 food expense", "REPORT s1", "REPORT s2",
         "UPDATE r 4500 food", "REPORT top 2", "ROLLBACK 1",
         "REPORT s2", "FILTER s1 all 0 25000", "EXIT"]))
    rows.append(case("11_edge_empty", "boundary", "Empty accounts, boundaries and blank input.",
        ["", "ACCOUNT empty Void", "REPORT empty", "FILTER empty all 0 0",
         "REPORT top 1", "", "EXIT"]))
    rows.append(case("12_edge_thresholds", "boundary", "Exact amount and range boundaries.",
        ["ACCOUNT b1 Bound", "RECORD tiny b1 1 food expense",
         "RECORD huge b1 1000000000 salary income",
         "RECORD zero b1 0 food expense",
         "RECORD over b1 1000000001 food expense",
         "FILTER b1 all 1 1", "FILTER b1 all 1 1000000000",
         "FILTER b1 expense 0 1", "REPORT b1", "REPORT top 20", "EXIT"]))
    rows.append(case("13_edge_zero_neg_extremes", "boundary", "Zero net, negative net and even median.",
        ["ACCOUNT n1 Neg", "RECORD i n1 3 gift income",
         "RECORD e n1 4 food expense", "REPORT n1",
         "ACCOUNT n2 Zero", "RECORD x n2 1 food expense",
         "RECORD y n2 1 gift income", "REPORT n2",
         "REPORT top 2", "EXIT"]))
    rows.append(case("14_edge_single_and_ties", "boundary", "Single transaction and multi-key net ties.",
        ["ACCOUNT t2 TieB", "ACCOUNT t1 TieA", "ACCOUNT t3 TieC",
         "ACCOUNT solo Solo", "RECORD one solo 500 gift income",
         "RECORD a t1 100 salary income", "RECORD b t2 100 salary income",
         "RECORD c t3 100 salary income", "REPORT solo",
         "REPORT top 3", "FILTER solo all 500 500", "EXIT"]))
    rows.append(case("15_cf_early_exits", "control_flow", "EXIT short-circuits trailing commands.",
        ["ACCOUNT e1 Early", "RECORD t e1 700 salary income", "REPORT e1",
         "EXIT", "RECORD ignored e1 900 salary income",
         "NO_SUCH_COMMAND", "REPORT top 1"]))
    rows.append(case("16_cf_loop_continue_break", "control_flow", "Invalid lines continue while valid work accumulates.",
        ["", "RECORD before ghost 10 food expense", "ACCOUNT loop Loop",
         "REPORT loop", "RECORD t1 loop 20 food expense",
         "BOGUS x y", "RECORD t2 loop 30 food expense",
         "FILTER loop all 21 29", "REPORT loop", "QUIT ignored words"]))
    rows.append(case("17_err_syntax_args", "error_handling", "Arity and type failures followed by recovery.",
        ["ACCOUNT", "ACCOUNT one", "ACCOUNT one Name extra",
         "RECORD t one 10 food", "RECORD t one x food income",
         "UPDATE id", "UPDATE id -5 food", "REMOVE", "FILTER one all 1",
         "ROLLBACK z", "REPORT top 0", "REPORT top 21", "REPORT top x",
         "ACCOUNT good Valid", "RECORD ok good 10 food expense",
         "REPORT good", "EXIT"]))
    rows.append(case("18_err_domain_recovery", "error_handling", "Domain errors then a clean recovery batch.",
        ["ACCOUNT d1 Dup", "ACCOUNT d1 Again",
         "RECORD x missing 100 food income",
         "RECORD x d1 100 food snack",
         "RECORD x d1 100 food income", "RECORD x d1 100 food income",
         "RECORD y d1 100 food income", "UPDATE y 20 food",
         "UPDATE nope 20 food", "FILTER d1 all 10 5",
         "FILTER d1 bogus 0 10", "REMOVE nope",
         "ROLLBACK 1", "REPORT d1", "ACCOUNT d2 Fine",
         "RECORD z d2 50 gift income", "REPORT top 2", "EXIT"]))
    rows.append(stress_scale())
    rows.append(stress_churn())
    return rows


def stress_scale():
    commands = []
    for i in range(60):
        commands.append("ACCOUNT s{} Acct{}".format(i, i))
    for i in range(530):
        account = "s{}".format(RNG.randrange(60))
        amount = RNG.randint(1, 500000)
        kind = "income" if RNG.random() < 0.42 else "expense"
        category = CATS[RNG.randrange(len(CATS))]
        commands.append("RECORD t{} {} {} {} {}".format(i, account, amount, category, kind))
    for i in range(20):
        commands.append("REPORT s{}".format(RNG.randrange(60)))
    for i in range(20):
        account = "s{}".format(RNG.randrange(60))
        low = RNG.randint(0, 250000)
        commands.append("FILTER {} all {} {}".format(account, low, low + RNG.randint(0, 200000)))
    commands.append("REPORT top 20")
    commands.append("EXIT")
    return case("19_stress_scale", "stress", "610+ deterministic accounts, rows and reports.",
                commands)


def stress_churn():
    commands = []
    live = []
    for i in range(20):
        commands.append("ACCOUNT c{} Churn{}".format(i, i))
    for step in range(650):
        roll = RNG.random()
        if roll < 0.46 or not live:
            txn = "tx{}".format(step)
            account = "c{}".format(RNG.randrange(20))
            amount = RNG.randint(1, 90000)
            kind = "income" if RNG.random() < 0.5 else "expense"
            commands.append("RECORD {} {} {} {} {}".format(
                txn, account, amount, CATS[RNG.randrange(len(CATS))], kind))
            live.append(txn)
        elif roll < 0.61:
            txn = live[RNG.randrange(len(live))]
            commands.append("UPDATE {} {} {}".format(
                txn, RNG.randint(1, 90000), CATS[RNG.randrange(len(CATS))]))
        elif roll < 0.77:
            txn = live.pop(RNG.randrange(len(live)))
            commands.append("REMOVE {}".format(txn))
        elif roll < 0.88:
            commands.append("ROLLBACK {}".format(RNG.randint(1, 5)))
        elif roll < 0.95:
            account = "c{}".format(RNG.randrange(20))
            low = RNG.randint(0, 30000)
            commands.append("FILTER {} all {} {}".format(account, low, low + 60000))
        else:
            commands.append("REPORT c{}".format(RNG.randrange(20)))
    commands.append("REPORT top 20")
    commands.append("EXIT")
    return case("20_stress_adversarial_churn", "stress",
                "Interleaved create/update/remove/rollback/query churn.", commands)


def main():
    rows = build_cases()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p417_finance_insights",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for row in rows:
        text = row.pop("_text")
        with open(os.path.join(ROOT, row["in_file"]), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append(row)
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
