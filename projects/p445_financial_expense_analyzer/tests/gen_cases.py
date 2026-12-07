"""Deterministic generator for the 22-case semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
CATS = ["FOOD", "TRANSPORT", "UTILITIES", "GROCERIES", "LEISURE", "HEALTH"]


def add(eid, cat, amt, day):
    return "ADD %d %s %d %d" % (eid, cat, amt, day)


def budget(cat, limit):
    return "BUDGET %s %d" % (cat, limit)


def case_smoke_basic():
    return [
        add(1, "FOOD", 1250, 2),
        add(2, "FOOD", 800, 5),
        add(3, "TRANSPORT", 450, 5),
        budget("FOOD", 3000),
        "LIST FOOD",
        "STATS",
        "REPORT",
    ]


def case_smoke_workflow():
    return [
        add(10, "UTILITIES", 9000, 12),
        add(11, "GROCERIES", 4300, 13),
        add(12, "LEISURE", 2200, 14),
        budget("UTILITIES", 8000),
        budget("GROCERIES", 5000),
        "TOP 2",
        "UPD 11 5100",
        "REPORT",
        "UNDO",
        "REPORT",
        "STATS",
    ]


def case_func_add_list():
    rows = []
    day = 1
    for i in range(1, 8):
        rows.append(add(i, CATS[i % 3], i * 700 + 100, day))
        day += 2
    rows.append("LIST FOOD")
    rows.append("LIST TRANSPORT")
    rows.append("LIST LEISURE")
    rows.append("TOP 3")
    return rows


def case_func_update_del():
    rows = [add(i, CATS[i % 4], 1000 + i * 25, i + 1) for i in range(1, 9)]
    rows.append("UPD 2 9999")
    rows.append("UPD 5 1")
    rows.append("DEL 3")
    rows.append("DEL 7")
    rows.append("LIST TRANSPORT")
    rows.append("TOP 4")
    rows.append("STATS")
    rows.append("UPD 9 500")
    rows.append("DEL 3")
    return rows


def case_func_budget_report():
    rows = [
        add(1, "FOOD", 4000, 3),
        add(2, "FOOD", 2500, 9),
        add(3, "TRANSPORT", 1800, 4),
        add(4, "UTILITIES", 6100, 20),
        add(5, "LEISURE", 900, 21),
        budget("FOOD", 6000),
        budget("TRANSPORT", 1800),
        budget("HEALTH", 2500),
        "REPORT",
        "STATS",
    ]
    return rows


def case_func_top_ties():
    rows = [
        add(9, "FOOD", 3000, 2),
        add(4, "FOOD", 3000, 3),
        add(7, "TRANSPORT", 3000, 4),
        add(2, "UTILITIES", 1500, 5),
        add(1, "GROCERIES", 1500, 6),
        add(6, "LEISURE", 800, 7),
        "TOP 10",
        "TOP 1",
        "TOP 3",
    ]
    return rows


def case_func_stats_integers():
    rows = [
        add(1, "FOOD", 101, 1),
        add(2, "FOOD", 202, 2),
        add(3, "TRANSPORT", 303, 3),
        add(4, "TRANSPORT", 404, 4),
        add(5, "UTILITIES", 505, 5),
        add(6, "UTILITIES", 606, 6),
        add(7, "GROCERIES", 707, 7),
        "STATS",
        "UPD 2 999",
        "STATS",
        "DEL 1",
        "STATS",
    ]
    return rows


def case_func_undo_depth():
    rows = [
        add(1, "FOOD", 500, 1),
        add(2, "FOOD", 600, 2),
        budget("FOOD", 2000),
        "UPD 1 700",
        "DEL 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "REPORT",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]
    return rows


def case_func_cross_state():
    rows = [
        add(1, "GROCERIES", 3200, 6),
        budget("GROCERIES", 4000),
        add(2, "GROCERIES", 1500, 7),
        "REPORT",
        "UPD 2 1200",
        "REPORT",
        "DEL 1",
        "REPORT",
        "UNDO",
        "REPORT",
        "UNDO",
        "REPORT",
        budget("GROCERIES", 500),
        "REPORT",
    ]
    return rows


def case_func_category_scan():
    rows = []
    for i in range(1, 13):
        rows.append(add(i, CATS[i % len(CATS)], 100 * (i % 5) + 50, (i % 28) + 1))
    for cat in CATS:
        rows.append("LIST " + cat)
    rows.append("TOP 6")
    rows.append("STATS")
    rows.append("REPORT")
    return rows


def case_edge_empty():
    return ["", "   ", "\t  ", ""]


def case_edge_thresholds():
    rows = [
        budget("FOOD", 1000),
        add(1, "FOOD", 999, 1),
        "REPORT",
        add(2, "FOOD", 1, 1),
        "REPORT",
        add(3, "FOOD", 1, 1),
        "REPORT",
        "STATS",
        "TOP 100",
    ]
    return rows


def case_edge_zero_extremes():
    rows = [
        add(1, "FOOD", 0, 1),
        budget("FOOD", 0),
        "REPORT",
        add(2, "TRANSPORT", 100000000, 365),
        "TOP 2",
        "STATS",
        budget("TRANSPORT", 1),
        "REPORT",
        "UNDO",
        "UNDO",
        "REPORT",
    ]
    return rows


def case_edge_single_ties():
    rows = [
        add(50, "LEISURE", 42, 1),
        "TOP 1",
        "TOP 2",
        "LIST LEISURE",
        "STATS",
        add(51, "LEISURE", 42, 2),
        "TOP 5",
        "LIST LEISURE",
        "STATS",
        budget("LEISURE", 84),
        "REPORT",
    ]
    return rows


def case_cf_early_exits():
    return [
        "ADD 1 FOOD 100 1",
        "ADD 2",
        "UPD 1",
        "TOP",
        "LIST",
        "STATS extra",
        "REPORT extra",
        "UNDO extra",
        "ADD 1 FOOD 100 1",
        add(2, "TRANSPORT", 300, 3),
        "QUIT",
        add(3, "FOOD", 400, 4),
        "STATS",
    ]


def case_cf_loop_break():
    rows = []
    for i in range(1, 25):
        rows.append(add(i, CATS[i % 3], (i * 37) % 900 + 100, i % 28 + 1))
    for k in [1, 2, 3, 5, 8, 13, 21, 24, 50]:
        rows.append("TOP %d" % k)
    rows.append("DEL 7")
    rows.append("DEL 7")
    rows.append("LIST FOOD")
    rows.append("UNDO")
    rows.append("LIST FOOD")
    return rows


def case_err_syntax_args():
    return [
        "ADD",
        "ADD 1",
        "ADD 1 FOOD",
        "ADD 1 FOOD 100",
        "ADD 1 FOOD 100 1 7",
        "add 1 FOOD 100 1",
        "ADD 0 FOOD 100 1",
        "ADD -3 FOOD 100 1",
        "ADD 1 food 100 1",
        "ADD 1 FOODX 100 1",
        "ADD 1 F00D 100 1",
        "ADD 1 FOOD 100000001 1",
        "ADD 1 FOOD 100 366",
        "ADD 1 FOOD 100 0",
        "ADD 1 FOOD 1e3 1",
        "ADD 1 FOOD 0100 1",
        "TOP 0",
        "TOP 101",
        "TOP -1",
        "TOP 2 3",
        "LIST FOOD extra",
        "BUDGET FOOD",
        "BUDGET FOOD 100000001",
        "BUDGET food 100",
        "STATS 1",
        "REPORT 2",
        "UNDO 3",
        "BOGUS",
        "QUIT",
    ]


def case_err_domain_recovery():
    return [
        "DEL 1",
        "UPD 1 100",
        "UNDO",
        "BUDGET FOOD 5000",
        add(1, "FOOD", 4000, 1),
        "ADD 1 FOOD 100 2",
        "DEL 1",
        "DEL 1",
        "UPD 1 100",
        "STATS",
        add(2, "FOOD", 6000, 3),
        "REPORT",
        "TOP 3",
        "UNDO",
        "UNDO",
        "DEL 1",
        "STATS",
        "REPORT",
    ]


def case_stress_scale(rng):
    rows = []
    live = {}
    nxt = 1
    cats = CATS
    for step in range(600):
        op = rng.randint(0, 9)
        if op <= 4:
            cat = cats[step % len(cats)]
            rows.append(add(nxt, cat, rng.randint(0, 20000), rng.randint(1, 365)))
            live[nxt] = True
            nxt += 1
        elif op == 5 and live:
            key = sorted(live.keys())[step % len(live)]
            rows.append("UPD %d %d" % (key, rng.randint(0, 25000)))
        elif op == 6 and live:
            key = sorted(live.keys())[step % len(live)]
            rows.append("DEL %d" % key)
            del live[key]
        elif op == 7:
            rows.append(budget(cats[step % len(cats)], rng.randint(0, 50000)))
        elif op == 8:
            if step % 3 == 0:
                rows.append("TOP %d" % rng.randint(1, 20))
            else:
                rows.append("LIST " + cats[step % len(cats)])
        else:
            if step % 2 == 0:
                rows.append("UNDO")
            else:
                rows.append("STATS")
    return rows


def case_stress_churn(rng):
    rows = []
    live = []
    nxt = 1
    for step in range(520):
        pick = step % 10
        if pick < 4:
            rows.append(add(nxt, CATS[nxt % len(CATS)], rng.randint(0, 9000), rng.randint(1, 28)))
            live.append(nxt)
            nxt += 1
        elif pick == 4 and live:
            rows.append("UPD %d %d" % (live[-1], rng.randint(0, 12000)))
        elif pick == 5 and live:
            victim = live.pop(rng.randint(0, len(live) - 1))
            rows.append("DEL %d" % victim)
        elif pick == 6:
            rows.append("UNDO")
        elif pick == 7:
            rows.append(budget(CATS[step % len(CATS)], rng.randint(0, 30000)))
        elif pick == 8:
            rows.append("REPORT")
        else:
            rows.append("TOP %d" % rng.randint(1, 5))
        if step % 97 == 0:
            rows.append("STATS")
    rows.append("STATS")
    return rows


def build():
    rng = random.Random(2026)
    specs = [
        ("01_smoke_basic", "smoke", "minimal add/list/stats/report walk", case_smoke_basic()),
        ("02_smoke_workflow", "smoke", "end-to-end add, budget, rank, update, undo", case_smoke_workflow()),
        ("03_func_add_list", "functional", "adds across categories, per-category listings", case_func_add_list()),
        ("04_func_update_del", "functional", "update and delete transitions plus query follow-ups", case_func_update_del()),
        ("05_func_budget_report", "functional", "budget report states over/under/ok/none", case_func_budget_report()),
        ("06_func_top_ties", "functional", "top-k ranking with amount and id tie-breaks", case_func_top_ties()),
        ("07_func_stats_integers", "functional", "integer mean/median/max/min aggregates", case_func_stats_integers()),
        ("08_func_undo_depth", "functional", "undo stack replay across all mutation kinds", case_func_undo_depth()),
        ("09_func_cross_state", "functional", "budget and expense state interacting over undo", case_func_cross_state()),
        ("10_func_category_scan", "functional", "full category scan across six categories", case_func_category_scan()),
        ("11_edge_empty", "boundary", "empty and whitespace-only stdin", case_edge_empty()),
        ("12_edge_thresholds", "boundary", "exact equality boundary of budget states", case_edge_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", "zero amounts, zero budgets and negative remainders", case_edge_zero_extremes()),
        ("14_edge_single_ties", "boundary", "single record plus duplicate amounts", case_edge_single_ties()),
        ("15_cf_early_exits", "control_flow", "arity guards and QUIT short-circuit exit", case_cf_early_exits()),
        ("16_cf_loop_break", "control_flow", "rank loop sizes, repeated delete and undo branches", case_cf_loop_break()),
        ("17_err_syntax_args", "error_handling", "syntax, range and category rejections without state change", case_err_syntax_args()),
        ("18_err_domain_recovery", "error_handling", "missing ids followed by valid recovery commands", case_err_domain_recovery()),
        ("19_stress_scale", "stress", "600 deterministic mixed commands", case_stress_scale(rng)),
        ("20_stress_churn", "stress", "520 interleaved add/update/del/undo/query commands", case_stress_churn(rng)),
        ("21_func_mixed_categories", "functional", "budgeted and unbudgeted categories in one report", [
            add(1, "HEALTH", 1200, 8), add(2, "HEALTH", 300, 9), budget("HEALTH", 2000),
            add(3, "TRAVEL", 5000, 10), add(4, "FOOD", 0, 11), budget("TRAVEL", 4500),
            "LIST HEALTH", "TOP 3", "REPORT", "STATS", "UNDO", "REPORT",
        ]),
        ("22_boundary_dup_ids", "boundary", "duplicate ids and id reuse after delete", [
            add(7, "FOOD", 100, 1), "ADD 7 FOOD 200 2", "DEL 7", add(7, "TRANSPORT", 300, 3),
            "TOP 2", "STATS", "UNDO", "STATS", "ADD 7 FOOD 400 4", "ADD 7 FOOD 500 5",
        ]),
    ]
    manifest = {
        "schema_version": "2.0",
        "task_id": "p445_financial_expense_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    os.makedirs(CASES, exist_ok=True)
    for cid, tag, desc, lines in specs:
        payload = "\n".join(lines) + "\n"
        with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as fh:
            fh.write(payload)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    return len(specs)


if __name__ == "__main__":
    total = build()
    print("generated %d cases" % total)
