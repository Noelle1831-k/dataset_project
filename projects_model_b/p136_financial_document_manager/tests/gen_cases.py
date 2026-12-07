#!/usr/bin/env python3
"""Generate the deterministic Model-B protocol corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST_CASES = []


def add(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_handwritten():
    add("01_smoke_basic", "smoke", "Register, inspect, report, and exit.", [
        "REGISTER acme-01 invoices 125000 90 4",
        "INSPECT acme-01",
        "REPORT 30 3",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Multi-command treasury workflow.", [
        "REGISTER cash-01 treasury 500000 365 5",
        "REGISTER cash-02 treasury 250000 30 3",
        "UPDATE cash-01 510000 300 5",
        "FILTER treasury 0 1000000000000 3 amount_desc 0",
        "REPORT 40 2",
        "EXIT",
    ])
    add("03_func_register_inspect", "functional", "Zero-valued records and canonical inspection.", [
        "REGISTER a-1 audit 0 0 1",
        "REGISTER b-2 audit 999 1 2",
        "INSPECT a-1",
        "INSPECT b-2",
        "EXIT",
    ])
    add("04_func_update_versions", "functional", "Version increments across replacement policies.", [
        "REGISTER v-1 tax 100 10 2",
        "UPDATE v-1 200 20 3",
        "UPDATE v-1 0 0 1",
        "INSPECT v-1",
        "EXIT",
    ])
    add("05_func_remove_rollback", "functional", "Removal followed by one-step restore.", [
        "REGISTER r-1 claims 750 5 4",
        "REGISTER r-2 claims 1250 9 2",
        "REMOVE r-1",
        "INSPECT r-1",
        "ROLLBACK 1",
        "INSPECT r-1",
        "EXIT",
    ])
    add("06_func_filter_sort", "functional", "Every filter ordering branch and inclusive bounds.", [
        "REGISTER f-a alpha 100 10 1",
        "REGISTER f-b alpha 300 20 4",
        "REGISTER f-c beta 200 15 2",
        "REGISTER f-d beta 300 25 1",
        "FILTER alpha 0 1000000000000 1 amount_desc 0",
        "FILTER * 0 1000000000000 1 amount_desc 3",
        "FILTER * 100 300 2 security_desc 0",
        "FILTER * 0 1000000000000 1 amount_asc 2",
        "FILTER * 0 1000000000000 1 id_asc 0",
        "EXIT",
    ])
    add("07_func_report_stats", "functional", "Status partitions, category totals, and statistics.", [
        "REGISTER s-1 ledger 10 5 2",
        "REGISTER s-2 ledger 20 10 3",
        "REGISTER s-3 ledger 30 15 4",
        "REGISTER s-4 ledger 40 20 5",
        "REGISTER s-5 ledger 50 25 1",
        "REPORT 10 5",
        "REPORT 15 2",
        "EXIT",
    ])
    add("08_func_rollback_chain", "functional", "Nested journal replay and over-deep rollback.", [
        "REGISTER a alpha 100 10 1",
        "REGISTER b beta 200 20 2",
        "REGISTER c gamma 300 30 3",
        "UPDATE b 222 22 2",
        "UPDATE b 333 33 3",
        "REMOVE c",
        "ROLLBACK 2",
        "INSPECT b",
        "INSPECT c",
        "ROLLBACK 100",
        "INSPECT a",
        "EXIT",
    ])
    add("09_func_cross_state", "functional", "Queries reflect mutations and rollback restores indexes.", [
        "REGISTER x-1 sales 400 40 2",
        "REGISTER x-2 sales 600 60 4",
        "UPDATE x-2 650 70 5",
        "FILTER sales 500 1000 4 amount_asc 0",
        "REMOVE x-1",
        "FILTER * 0 1000000000000 1 id_asc 0",
        "ROLLBACK 2",
        "FILTER * 0 1000000000000 1 id_asc 0",
        "EXIT",
    ])
    add("10_func_category_ranking_ties", "functional", "Alphabetical category tie-break and top-K cut.", [
        "REGISTER k-1 zebra 500 100 2",
        "REGISTER k-2 alpha 500 100 2",
        "REGISTER k-3 delta 500 100 2",
        "REGISTER k-4 alpha 100 100 2",
        "REPORT 50 2",
        "REPORT 50 9",
        "EXIT",
    ])
    add("11_edge_empty", "boundary", "Blank and whitespace-only lines are ignored.", [
        "",
        "    ",
        "\t",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact retention and security boundaries.", [
        "REGISTER t-low risk 100 9 1",
        "REGISTER t-eq risk 100 10 5",
        "REGISTER t-high risk 100 11 3",
        "REPORT 10 4",
        "FILTER * 0 1000000000000 5 amount_desc 1",
        "FILTER * 0 1000000000000 1 amount_desc 1",
        "EXIT",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Zero and maximum supported numeric values.", [
        "REGISTER z-zero none 0 0 1",
        "REGISTER z-max vault 1000000000000 36500 5",
        "REPORT 0 5",
        "REPORT 36500 5",
        "ROLLBACK 0",
        "UPDATE z-zero 0 36500 1",
        "REPORT 36499 2",
        "EXIT",
    ])
    add("14_edge_single_and_ties", "boundary", "Single-row limit and complete tie ordering.", [
        "REGISTER tie-b one 50 5 2",
        "REGISTER tie-a one 50 5 2",
        "REGISTER tie-c one 50 5 2",
        "FILTER one 0 1000000000000 1 amount_asc 1",
        "FILTER one 0 1000000000000 1 amount_desc 2",
        "REPORT 1 1",
        "EXIT",
    ])
    add("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining input.", [
        "REGISTER e-1 early 10 10 1",
        "EXIT",
        "REGISTER e-2 ignored 20 20 2",
        "REPORT 0 2",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Guarded invalid lines continue, QUIT breaks.", [
        "NOTACOMMAND",
        "REGISTER c-1 flow 10 10 1",
        "FILTER",
        "UPDATE c-1 20 20 2",
        "ROLLBACK nope",
        "FILTER flow 0 999 1 amount_desc 0",
        "QUIT",
        "REPORT 0 2",
    ])
    add("17_err_syntax_args", "error_handling", "Argument-shape and bound failures.", [
        "REGISTER",
        "REGISTER only-id",
        "UPDATE absent 10 10",
        "REMOVE a b",
        "ROLLBACK 0",
        "ROLLBACK -1",
        "ROLLBACK many",
        "INSPECT a b",
        "FILTER * 0 10 1 amount_desc",
        "FILTER * 0 10 1 sideways 0",
        "FILTER * 20 10 1 amount_desc 0",
        "REPORT 0",
        "REPORT 0 0",
        "EXIT",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", [
        "REGISTER Bad-ID audit 100 10 2",
        "REGISTER good-1 UPPER 100 10 2",
        "REGISTER good-1 audit 100 10 2",
        "REGISTER good-1 audit 100 10 2",
        "UPDATE missing 200 20 2",
        "REMOVE missing",
        "INSPECT missing",
        "ROLLBACK 1",
        "UPDATE good-1 250 30 3",
        "INSPECT good-1",
        "EXIT",
    ])


def stress_scale():
    lines = []
    ids = [f"scale-{i:03d}" for i in range(120)]
    for i, doc_id in enumerate(ids):
        amount = RNG.randint(0, 900000) * 100
        lines.append(f"REGISTER {doc_id} cat{i % 7} {amount} {RNG.randint(0, 400)} {RNG.randint(1, 5)}")
    for i in range(160):
        doc_id = ids[RNG.randrange(len(ids))]
        lines.append(f"UPDATE {doc_id} {RNG.randint(0, 900000) * 100} {RNG.randint(0, 400)} {RNG.randint(1, 5)}")
    for i in range(90):
        lines.append(f"FILTER cat{i % 7} 0 1000000000000 1 amount_desc {RNG.randint(0, 8)}")
    for i in range(60):
        lines.append(f"REPORT {RNG.randint(0, 450)} {RNG.randint(1, 7)}")
    for i in range(70):
        lines.append(f"INSPECT {ids[RNG.randrange(len(ids))]}")
    for i in range(40):
        doc_id = ids[RNG.randrange(len(ids))]
        lines.append(f"REMOVE {doc_id}")
    for i in range(30):
        lines.append(f"ROLLBACK {RNG.randint(1, 12)}")
    for i in range(30):
        lines.append(f"FILTER * 0 1000000000000 1 amount_asc {RNG.randint(1, 5)}")
    lines.append("REPORT 100 7")
    lines.append("EXIT")
    return lines[:600] + ["EXIT"]


def stress_churn():
    lines = []
    ids = [f"churn-{i:02d}" for i in range(50)]
    for cycle in range(90):
        doc_id = ids[RNG.randrange(len(ids))]
        action = cycle % 6
        if action == 0:
            lines.append(f"REGISTER {doc_id} bucket{cycle % 5} {RNG.randint(0, 500000)} {RNG.randint(0, 200)} {RNG.randint(1, 5)}")
        elif action == 1:
            lines.append(f"UPDATE {doc_id} {RNG.randint(0, 500000)} {RNG.randint(0, 200)} {RNG.randint(1, 5)}")
        elif action == 2:
            lines.append(f"REMOVE {doc_id}")
        elif action == 3:
            lines.append(f"ROLLBACK {RNG.randint(1, 8)}")
        elif action == 4:
            lines.append(f"FILTER bucket{cycle % 5} 0 500000 1 amount_desc {RNG.randint(0, 5)}")
        else:
            lines.append(f"REPORT {RNG.randint(0, 220)} {RNG.randint(1, 5)}")
    lines.append("REPORT 0 5")
    lines.append("EXIT")
    return lines


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    build_handwritten()
    add("19_stress_scale", "stress", "Large deterministic register/update/query workload.", stress_scale())
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query cycles.", stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p136_financial_document_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST_CASES,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(MANIFEST_CASES)} cases")


if __name__ == "__main__":
    main()
