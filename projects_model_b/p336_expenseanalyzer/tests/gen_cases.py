#!/usr/bin/env python3
"""Generate the deterministic ExpenseAnalyzer conformance corpus."""

import json
import os
import random

SEED = random.Random(7777)
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
CASE_ROWS = []


def add_case(case_id, tag, lines, description):
    """Register one case, normalize its input, and append a manifest row."""
    if not lines:
        lines = []
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def basic_case():
    add_case("01_smoke_basic", "smoke", [
        "",
        "REGISTER coffee food 450 1",
        "REGISTER rent housing 500000 1",
        "  ",
        "INSPECT coffee",
        "REPORT",
        "EXIT",
    ], "Register two records, inspect one, and produce an empty-budget report.")


def workflow_case():
    add_case("02_smoke_workflow", "smoke", [
        "BUDGET 700000",
        "REGISTER coffee food 450 1",
        "REGISTER rent housing 500000 1",
        "REGISTER bus travel 9000 1",
        "REGISTER cinema fun 18000 0",
        "UPDATE cinema 15000",
        "LEADERBOARD 3",
        "REPORT",
        "REMOVE bus",
        "ROLLBACK 2",
        "REPORT",
        "QUIT",
        "REPORT",
    ], "Run the principal workflow and prove QUIT stops later commands.")


def register_case():
    add_case("03_func_register_inspect", "functional", [
        "REGISTER a1 food 100 1",
        "REGISTER a1 food 200 0",
        "REGISTER b2 travel 900 0",
        "INSPECT a1",
        "INSPECT b2",
        "INSPECT missing",
        "REGISTER c3 misc 300 1",
        "INSPECT c3",
        "EXIT",
    ], "Exercise registration, duplicate conflict, and inspect not-found handling.")


def update_case():
    add_case("04_func_update_remove", "functional", [
        "REGISTER a food 100 1",
        "REGISTER b rent 800 1",
        "UPDATE a 250",
        "UPDATE b 750",
        "UPDATE a 250",
        "INSPECT a",
        "REMOVE b",
        "REMOVE b",
        "REMOVE a",
        "FILTER * 0 1000",
        "EXIT",
    ], "Update records (including an equal-value update), remove twice, and query.")


def filter_case():
    add_case("05_func_filter_ranges", "functional", [
        "REGISTER z food 300 1",
        "REGISTER a food 300 0",
        "REGISTER m travel 200 0",
        "REGISTER q travel 450 1",
        "REGISTER x misc 700 0",
        "FILTER * 200 450",
        "FILTER food 0 1000",
        "FILTER travel 450 450",
        "FILTER travel 0 199",
        "FILTER misc 701 900",
        "EXIT",
    ], "Sweep inclusive filter bounds, wildcard selection, and amount/id tie ordering.")


def leaderboard_case():
    add_case("06_func_leaderboard_ties", "functional", [
        "REGISTER a1 alpha 500 1",
        "REGISTER a2 beta 300 1",
        "REGISTER b1 beta 200 0",
        "REGISTER g1 gamma 500 1",
        "REGISTER d1 delta 100 0",
        "LEADERBOARD 10",
        "LEADERBOARD 1",
        "LEADERBOARD 3",
        "UPDATE d1 600",
        "LEADERBOARD 2",
        "EXIT",
    ], "Rank equal totals by category lexical order and respect top-K truncation.")


def report_case():
    add_case("07_func_report_stats", "functional", [
        "REGISTER a food 100 1",
        "REGISTER b food 300 1",
        "REGISTER c fun 800 0",
        "REGISTER d rent 1200 0",
        "REPORT",
        "BUDGET 2400",
        "REPORT",
        "BUDGET 2401",
        "REPORT",
        "UPDATE a 300",
        "REPORT",
        "EXIT",
    ], "Verify even/odd medians, flooring means, essential counts, and budget states.")


def rollback_case():
    add_case("08_func_rollback_chain", "functional", [
        "REGISTER a food 100 1",
        "REGISTER b fun 200 0",
        "UPDATE a 150",
        "REMOVE b",
        "BUDGET 500",
        "ROLLBACK 1",
        "ROLLBACK 2",
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
        "ROLLBACK 1",
        "ROLLBACK 1",
        "ROLLBACK 1",
        "EXIT",
    ], "Walk a multi-step journal chain, including empty-history and over-range errors.")


def cross_state_case():
    add_case("09_func_cross_state", "functional", [
        "REGISTER a food 100 1",
        "REGISTER b fun 200 0",
        "BUDGET 1000",
        "UPDATE a 400",
        "REMOVE a",
        "INSPECT a",
        "ROLLBACK 3",
        "INSPECT a",
        "REPORT",
        "REGISTER b fun 900 1",
        "REGISTER c travel 50 0",
        "FILTER * 0 1000",
        "LEADERBOARD 4",
        "EXIT",
    ], "Cross command boundaries after rollback, re-registration conflict, and re-query.")


def filter_ties_case():
    add_case("10_func_filter_ties", "functional", [
        "REGISTER b2 food 250 0",
        "REGISTER A1 food 250 1",
        "REGISTER a1 travel 250 0",
        "REGISTER z9 food 250 1",
        "REGISTER m5 misc 250 1",
        "FILTER * 250 250",
        "FILTER food 250 250",
        "REGISTER b0 food 100 0",
        "FILTER food 100 250",
        "EXIT",
    ], "Check case-sensitive ids and deterministic amount-then-id ordering.")


def edge_empty_case():
    add_case("11_edge_empty", "boundary", [
        "REPORT",
        "FILTER * 0 0",
        "FILTER food 100 200",
        "LEADERBOARD 1",
        "ROLLBACK 1",
        "INSPECT none",
        "BUDGET 0",
        "REPORT",
        "EXIT",
    ], "Exercise every query against an empty registry and empty journal.")


def edge_threshold_case():
    add_case("12_edge_thresholds", "boundary", [
        "REGISTER low food 1 0",
        "REGISTER high food 100000000 1",
        "REGISTER mid rent 500 1",
        "FILTER * 0 1",
        "FILTER * 100000000 100000000",
        "FILTER * 501 499",
        "BUDGET 100000000",
        "REPORT",
        "UPDATE high 100000001",
        "UPDATE low 0",
        "UPDATE mid 500",
        "BUDGET 1000000000",
        "REPORT",
        "EXIT",
    ], "Probe exact amount and budget limits, inclusive filters, and invalid extremes.")


def edge_extremes_case():
    add_case("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER a food 0 1",
        "REGISTER b food -1 1",
        "REGISTER c food +7 1",
        "REGISTER d food 999999999999999999999 0",
        "UPDATE ghost -4",
        "BUDGET -1",
        "BUDGET +3",
        "FILTER * -10 10",
        "REPORT",
        "EXIT",
    ], "Reject zero, negative, explicit-plus, and overflowing integers without aborting.")


def edge_single_case():
    add_case("14_edge_single_and_ties", "boundary", [
        "REGISTER solo only 777 1",
        "REPORT",
        "FILTER only 777 777",
        "LEADERBOARD 1",
        "REGISTER twin food 200 0",
        "REGISTER zeta fun 200 0",
        "LEADERBOARD 1",
        "ROLLBACK 0",
        "ROLLBACK 99999",
        "EXIT",
    ], "Single-record median, one-row ranking tie, duplicate sums, and rollback bounds.")


def early_exit_case():
    add_case("15_cf_early_exits", "control_flow", [
        "REGISTER a food 100 1",
        "EXIT extra",
        "REPORT",
        "INSPECT absent",
        "QUIT now",
        "REGISTER b fun 200 0",
        "QUIT",
        "REPORT",
        "REGISTER ignored misc 300 1",
    ], "Invalid EXIT/QUIT forms recover; a clean QUIT short-circuits the trailing stream.")


def loop_flow_case():
    add_case("16_cf_loop_continue_break", "control_flow", [
        "FILTER * 0 0",
        "REGISTER a food 100 1",
        "BADCOMMAND here",
        "REGISTER b food 100 1",
        "UPDATE a 150",
        "REGISTER a food 300 0",
        "REMOVE b",
        "FILTER * 100 150",
        "REGISTER c fun 50 0",
        "FILTER * 0 300",
        "LEADERBOARD 2",
        "EXIT",
    ], "Alternate guarded failures and successes so the loop continues through every branch.")


def syntax_error_case():
    add_case("17_err_syntax_args", "error_handling", [
        "UNKNOWN",
        "REGISTER",
        "REGISTER a food 100",
        "REGISTER a food 100 1 extra",
        "REGISTER a food nope 1",
        "REGISTER a food 100 1",
        "UPDATE a",
        "UPDATE a 2 3",
        "REMOVE",
        "FILTER * 1",
        "LEADERBOARD",
        "REPORT now",
        "BUDGET 1 2",
        "ROLLBACK",
        "REGISTER b fun 200 0",
        "REPORT",
        "EXIT",
    ], "Malformed arity and typed tokens must emit ERR lines followed by a valid recovery.")


def domain_error_case():
    add_case("18_err_domain_recovery", "error_handling", [
        "REGISTER bad!id food 100 1",
        "REGISTER ok bad?cat 100 1",
        "REGISTER ok food 0 1",
        "REGISTER ok food 100 2",
        "REGISTER ok food 100 -1",
        "REGISTER ok food 100 1",
        "REGISTER ok food 100 1",
        "UPDATE ok 100000001",
        "REMOVE absent",
        "FILTER * 9 3",
        "BUDGET 1000000001",
        "INSPECT ok",
        "BUDGET 100",
        "REPORT",
        "ROLLBACK 1",
        "REPORT",
        "EXIT",
    ], "Domain-invalid names, flags, ranges, and values recover into a valid ledger.")


def stress_scale_case():
    lines = []
    ids = []
    for index in range(320):
        record_id = "e%04d" % index
        ids.append(record_id)
        lines.append("REGISTER %s c%d %d %d" % (
            record_id, index % 10, 100 + (index * 37) % 9900, index % 2))
    for index in range(100):
        lines.append("UPDATE %s %d" % (ids[index * 3], 120 + (index * 91) % 8000))
    for index in range(25):
        low = 100 + index * 40
        lines.append("FILTER c%d %d %d" % (index % 10, low, low + 500))
    for index in range(25):
        lines.append("LEADERBOARD %d" % (1 + index % 9))
    for index in range(20):
        lines.append("INSPECT %s" % ids[(index * 17) % len(ids)])
    for index in range(10):
        lines.append("REMOVE %s" % ids[(index * 29) % len(ids)])
    for index in range(10):
        lines.append("BUDGET %d" % (1000 + index * 700))
    for index in range(10):
        lines.append("REPORT")
    for index in range(10):
        lines.append("ROLLBACK %d" % (1 + index % 5))
    lines.append("EXIT")
    add_case("19_stress_scale", "stress", lines,
             "Scale batch with 320 registrations, updates, filters, rankings, and churn.")


def stress_churn_case():
    lines = []
    for cycle in range(7):
        ids = []
        for offset in range(30):
            record_id = "q%d_%02d" % (cycle, offset)
            ids.append(record_id)
            lines.append("REGISTER %s cat%d %d %d" % (
                record_id, (cycle + offset) % 7, 200 + (cycle * 17 + offset * 13) % 4000,
                offset % 2))
        for offset in range(20):
            lines.append("UPDATE %s %d" % (ids[offset], 150 + (cycle + offset) % 900))
        for offset in range(10):
            lines.append("REMOVE %s" % ids[offset + 20])
        for offset in range(5):
            lines.append("FILTER cat%d 0 1000" % ((cycle + offset) % 7))
        for offset in range(5):
            lines.append("LEADERBOARD %d" % (1 + offset))
        for offset in range(3):
            lines.append("BUDGET %d" % (2000 + cycle * 300 + offset))
        for offset in range(2):
            lines.append("REPORT")
        for offset in range(3):
            lines.append("ROLLBACK %d" % (1 + offset % 2))
        lines.append("INSPECT q%d_00" % cycle)
        lines.append("UPDATE absent%d 10" % cycle)
        lines.append("REMOVE absent%d" % cycle)
    lines.append("FILTER * 0 99999")
    lines.append("LEADERBOARD 7")
    lines.append("REPORT")
    lines.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress", lines,
             "Seven interleaved create/update/remove/rollback/query cycles plus errors.")


os.makedirs(CASES, exist_ok=True)
basic_case()
workflow_case()
register_case()
update_case()
filter_case()
leaderboard_case()
report_case()
rollback_case()
cross_state_case()
filter_ties_case()
edge_empty_case()
edge_threshold_case()
edge_extremes_case()
edge_single_case()
early_exit_case()
loop_flow_case()
syntax_error_case()
domain_error_case()
stress_scale_case()
stress_churn_case()
manifest = {
    "schema_version": "2.0",
    "task_id": "p336_expenseanalyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASE_ROWS,
}
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8", newline="\n") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASE_ROWS))
