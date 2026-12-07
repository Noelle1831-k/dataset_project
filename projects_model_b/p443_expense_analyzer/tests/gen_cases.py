"""Generate the deterministic 22-case protocol conformance suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
CASE_LIST = []


def add_case(case_id, tag, description, text):
    """Write one input file and register its manifest entry."""
    body = text.strip("\n") + "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASE_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_stress_scale(rng):
    """Build a large, repeatable register/update/query workload."""
    lines = []
    cats = ["cat%02d" % i for i in range(8)]
    for index, category in enumerate(cats):
        lines.append("BUDGET %s %d" % (category, 100000 + index * 50000))
    for index in range(520):
        ident = "e%04d" % index
        category = cats[rng.randrange(len(cats))]
        amount = rng.randrange(0, 80001)
        lines.append("REGISTER %s %s %d" % (ident, category, amount))
    for _ in range(30):
        index = rng.randrange(520)
        category = cats[rng.randrange(len(cats))]
        amount = rng.randrange(0, 90001)
        lines.append("UPDATE e%04d %s %d" % (index, category, amount))
    for _ in range(12):
        index = rng.randrange(520)
        lines.append("REMOVE e%04d" % index)
    for step in range(8):
        lines.append("ROLLBACK %d" % rng.randrange(1, 5))
        if step % 2 == 0:
            lines.append("REPORT")
        else:
            lines.append("LEADERBOARD %d" % rng.randrange(1, 16))
    lines.append("LEADERBOARD 25")
    lines.append("EXIT")
    return "\n".join(lines)


def build_adversarial_churn(rng):
    """Build interleaved create/update/remove/rollback/query cycles."""
    lines = []
    active = []
    cats = ["food", "fun", "home", "travel", "health"]
    serial = 0
    for cycle in range(120):
        for _ in range(2):
            ident = "c%04d" % serial
            serial += 1
            category = cats[rng.randrange(len(cats))]
            amount = rng.randrange(0, 25001)
            lines.append("REGISTER %s %s %d" % (ident, category, amount))
            active.append(ident)
        if active:
            ident = active[rng.randrange(len(active))]
            category = cats[rng.randrange(len(cats))]
            amount = rng.randrange(0, 30001)
            lines.append("UPDATE %s %s %d" % (ident, category, amount))
        if active and cycle % 3 == 0:
            pos = rng.randrange(len(active))
            ident = active.pop(pos)
            lines.append("REMOVE %s" % ident)
        if cycle % 4 == 0:
            category = cats[rng.randrange(len(cats))]
            lines.append("BUDGET %s %d" % (category, 20000 + cycle * 100))
        lines.append("ROLLBACK %d" % rng.randrange(1, 4))
        if cycle % 2 == 0:
            lines.append("REPORT")
        else:
            lines.append("LEADERBOARD %d" % rng.randrange(1, 9))
    lines.append("REPORT food")
    lines.append("EXIT")
    return "\n".join(lines)


def main():
    """Generate all inputs and the v2 manifest."""
    os.makedirs(CASES, exist_ok=True)
    rng = random.Random(7777)

    add_case("01_smoke_basic", "smoke", "Budget, two expenses, report and ranking.",
             "BUDGET groceries 100000\nREGISTER e1 groceries 25000\n"
             "REGISTER e2 entertainment 15000\nREPORT\nLEADERBOARD 2\nEXIT")
    add_case("02_smoke_workflow", "smoke", "Update then remove with reports after each phase.",
             "BUDGET utilities 50000\nREGISTER u1 utilities 20000\n"
             "UPDATE u1 utilities 60000\nREPORT\nREMOVE u1\nREPORT\nEXIT")
    add_case("03_func_register", "functional", "Registration, filtered report and full ranking.",
             "REGISTER a groceries 100\nREGISTER b groceries 250\n"
             "REGISTER c transport 400\nREPORT groceries\nLEADERBOARD 10\nEXIT")
    add_case("04_func_update", "functional", "Category-changing updates and rank order changes.",
             "REGISTER a groceries 500\nUPDATE a entertainment 700\n"
             "REGISTER b entertainment 100\nUPDATE b entertainment 300\n"
             "REPORT entertainment\nLEADERBOARD 2\nEXIT")
    add_case("05_func_remove", "functional", "Removal, missing-id recovery and remaining totals.",
             "REGISTER a utilities 700\nREGISTER b utilities 300\nREMOVE a\n"
             "REMOVE missing\nREPORT utilities\nLEADERBOARD 5\nEXIT")
    add_case("06_func_rollback", "functional", "One-step and over-deep rollback chains.",
             "REGISTER a fun 100\nREGISTER b fun 200\nROLLBACK 1\nREPORT\n"
             "ROLLBACK 5\nREPORT\nEXIT")
    add_case("07_func_report_filter", "functional", "Single-category reports and absent category.",
             "BUDGET food 500\nREGISTER x food 200\nREGISTER y travel 300\n"
             "REPORT food\nREPORT travel\nREPORT missing\nLEADERBOARD 1 food\nEXIT")
    add_case("08_func_leaderboard_tie", "functional", "Amount-descending and id-ascending tie breaks.",
             "REGISTER zeta fun 500\nREGISTER alpha fun 500\n"
             "REGISTER beta fun 700\nREGISTER gamma fun 500\nLEADERBOARD 4\n"
             "LEADERBOARD 2 fun\nLEADERBOARD 10 travel\nEXIT")
    add_case("09_edge_thresholds", "boundary", "Under, exact and over budget boundary sweep.",
             "BUDGET food 100\nREPORT food\nREGISTER a food 40\nREPORT food\n"
             "REGISTER b food 60\nREPORT food\nREGISTER c food 1\nREPORT food\nEXIT")
    add_case("10_func_alerts", "functional", "Alert creation, removal and rollback restoration.",
             "BUDGET food 100\nREGISTER a food 150\nUPDATE a food 100\n"
             "UPDATE a food 90\nBUDGET food 50\nROLLBACK 2\nREPORT food\nEXIT")
    add_case("11_edge_empty", "boundary", "Blank input plus empty reports and missing removal.",
             "\n\nREPORT\nLEADERBOARD 3\nREMOVE ghost\n")
    add_case("12_edge_thresholds", "boundary", "Zero limits, zero spends and exact one-unit edges.",
             "BUDGET a 0\nREPORT a\nREGISTER x a 0\nREPORT a\n"
             "REGISTER y a 0\nBUDGET b 10\nREGISTER z b 9\nREPORT b\n"
             "REGISTER w b 1\nREPORT b\nEXIT")
    add_case("13_edge_zero_neg_extremes", "boundary", "Maximum amount and invalid negative fields.",
             "REGISTER max maxcat 1000000000\nREGISTER zero zero 0\n"
             "REGISTER neg neg -1\nBUDGET b -5\nLEADERBOARD 0\n"
             "ROLLBACK -1\nREPORT\nLEADERBOARD 1\nEXIT")
    add_case("14_edge_single_and_ties", "boundary", "Single-entity stats and equal-amount ranking.",
             "BUDGET solo 1\nREGISTER one solo 1\nREPORT solo\nLEADERBOARD 9\n"
             "REGISTER two other 1\nLEADERBOARD 9\nEXIT")
    add_case("15_cf_early_exits", "control_flow", "EXIT short-circuits all trailing commands.",
             "BUDGET x 5\nEXIT\nREGISTER ghost x 9\nREPORT\n")
    add_case("16_cf_loop_continue_break", "control_flow", "Blank/unknown lines continue, QUIT breaks.",
             "REGISTER a x 1\nBOGUS\n\nREGISTER b y 2\nQUIT\nREGISTER c z 3\n")
    add_case("17_err_syntax_args", "error_handling", "Every malformed arity and scalar shape recovers.",
             "REGISTER\nREGISTER a x\nREGISTER a x 1 extra\nREGISTER a x -3\n"
             "REGISTER a-b x 10\nREGISTER a x! 10\nBUDGET food\n"
             "BUDGET food 100 extra\nROLLBACK\nLEADERBOARD\nREPORT food extra\n"
             "REMOVE\nEXIT extra\nEXIT")
    add_case("18_err_domain_recovery", "error_handling", "Missing ids and duplicates followed by recovery.",
             "UPDATE ghost x 1\nREMOVE ghost\nREPORT ghost\nREGISTER a x 1\n"
             "REGISTER a y 2\nREGISTER a z 3\nUPDATE a x 9\nROLLBACK 1\n"
             "REPORT\nREGISTER b q 5\nROLLBACK 3\nREPORT\nEXIT")
    add_case("19_stress_scale", "stress", "520 registrations, updates, removals and rollbacks.", "")
    add_case("20_stress_adversarial_churn", "stress", "120 interleaved mutation/query cycles.", "")
    add_case("21_func_rollback_budget", "functional", "Mixed entity and budget undo ordering.",
             "BUDGET food 100\nBUDGET fun 50\nREGISTER a food 20\n"
             "REGISTER b fun 30\nROLLBACK 3\nREPORT\nLEADERBOARD 3\nEXIT")
    add_case("22_edge_case_sensitivity", "functional", "Command casing and canonical lowercase keys.",
             "register lower groceries 10\nRegister MiXeD G012 999\n"
             "REPORT GROCERIES\nREPORT g012\nREGISTER ID1 x 1\n"
             "REGISTER id1 y 2\nLEADERBOARD 5\nEXIT")

    for entry in CASE_LIST:
        if entry["tag"] == "stress":
            path = os.path.join(CASES, entry["id"] + ".in")
            if entry["id"] == "19_stress_scale":
                text = build_stress_scale(rng)
            else:
                text = build_adversarial_churn(rng)
            with open(path, "w", encoding="utf-8") as handle:
                handle.write(text + "\n")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p443_expense_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_LIST,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASE_LIST))


if __name__ == "__main__":
    main()
