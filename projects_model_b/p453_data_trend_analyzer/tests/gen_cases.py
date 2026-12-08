"""Deterministic test-corpus generator for the Data Trend Analyzer."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
SEED = 7777


def put_case(case_id, tag, description, lines):
    """Write one .in file and return its manifest entry."""
    name = case_id + ".in"
    text = "\n".join(lines)
    if text:
        text += "\n"
    with open(os.path.join(CASES, name), "w", encoding="utf-8") as handle:
        handle.write(text)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def fixed_cases():
    """All hand-designed smoke, functional, boundary and error scenarios."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Register, append and inspect a simple series", [
        "REGISTER temp Room_Temp",
        "APPEND temp 1 20",
        "APPEND temp 2 22",
        "APPEND temp 3 25",
        "TREND temp",
        "REPORT temp",
        "EXIT",
    ]))
    cases.append(("02_smoke_workflow", "smoke", "Two series, rank and a rollback", [
        "REGISTER alpha Alpha",
        "REGISTER beta Beta",
        "APPEND alpha 1 10",
        "APPEND beta 1 5",
        "APPEND alpha 2 12",
        "APPEND beta 2 9",
        "APPEND beta 3 7",
        "TREND alpha",
        "TREND beta",
        "RANK growth 5",
        "REPORT beta",
        "ROLLBACK 2",
        "REPORT beta",
        "EXIT",
    ]))
    cases.append(("03_func_crud", "functional", "Create, append, remove point and remove series", [
        "REGISTER a A",
        "APPEND a 1 5",
        "APPEND a 2 7",
        "REMOVE a 2",
        "TREND a",
        "REPORT a",
        "REGISTER b B",
        "REMOVE b",
        "REPORT b",
        "EXIT",
    ]))
    cases.append(("04_func_trend_windows", "functional", "Trailing windows and span arithmetic", [
        "REGISTER s S",
        "APPEND s 1 0",
        "APPEND s 2 10",
        "APPEND s 3 20",
        "APPEND s 4 30",
        "APPEND s 5 15",
        "APPEND s 6 45",
        "TREND s 3",
        "TREND s 2",
        "TREND s",
        "TREND s 64",
        "EXIT",
    ]))
    cases.append(("05_func_directions", "functional", "Up, down and flat trend classifications", [
        "REGISTER up Up",
        "REGISTER down Down",
        "REGISTER flat Flat",
        "APPEND up 1 5",
        "APPEND up 4 20",
        "APPEND down 1 30",
        "APPEND down 3 10",
        "APPEND flat 2 7",
        "APPEND flat 9 7",
        "TREND up",
        "TREND down",
        "TREND flat",
        "EXIT",
    ]))
    cases.append(("06_func_rank_ties", "functional", "Growth ranking with deterministic id ties", [
        "REGISTER c C",
        "REGISTER a A",
        "REGISTER b B",
        "REGISTER d D",
        "APPEND a 1 5",
        "APPEND a 3 15",
        "APPEND b 2 7",
        "APPEND b 4 17",
        "APPEND c 1 1",
        "APPEND c 2 6",
        "APPEND d 1 0",
        "APPEND d 2 20",
        "RANK growth 10",
        "RANK growth 2",
        "EXIT",
    ]))
    cases.append(("07_func_rank_metrics", "functional", "Volatility and mean leaderboards", [
        "REGISTER a A",
        "REGISTER b B",
        "REGISTER c C",
        "REGISTER d D",
        "APPEND a 1 10",
        "APPEND a 2 30",
        "APPEND a 3 20",
        "APPEND b 1 5",
        "APPEND b 2 5",
        "APPEND c 1 100",
        "APPEND c 2 -100",
        "APPEND d 1 7",
        "RANK volatility",
        "RANK mean",
        "RANK growth",
        "EXIT",
    ]))
    cases.append(("08_func_report_even", "functional", "Even-count median and percentile rules", [
        "REGISTER a A",
        "APPEND a 2 7",
        "APPEND a 4 1",
        "APPEND a 6 9",
        "APPEND a 8 3",
        "REPORT a",
        "TREND a",
        "EXIT",
    ]))
    cases.append(("09_func_rollback_chain", "functional", "Sequential rollback past the journal start", [
        "REGISTER a A",
        "REGISTER b B",
        "APPEND a 1 10",
        "APPEND b 1 20",
        "APPEND a 2 30",
        "ROLLBACK 1",
        "REPORT a",
        "ROLLBACK 5",
        "RANK mean",
        "ROLLBACK 0",
        "EXIT",
    ]))
    cases.append(("10_func_cross_state", "functional", "Remove, re-register and replay across rollback", [
        "REGISTER x Old",
        "APPEND x 1 4",
        "REMOVE x",
        "REGISTER x New",
        "APPEND x 2 8",
        "REPORT x",
        "ROLLBACK 2",
        "REPORT x",
        "ROLLBACK 1",
        "TREND x",
        "EXIT",
    ]))
    cases.append(("11_edge_empty", "boundary", "Queries against an empty series and empty rank", [
        "REGISTER empty Empty",
        "REPORT empty",
        "TREND empty",
        "RANK growth",
        "RANK mean",
        "REMOVE empty",
        "EXIT",
    ]))
    cases.append(("12_edge_thresholds", "boundary", "Numeric and command argument boundaries", [
        "REGISTER edge EdgeCase",
        "APPEND edge 1 -1000000000",
        "APPEND edge 1000000000 1000000000",
        "TREND edge",
        "REPORT edge",
        "RANK mean 1",
        "ROLLBACK 0",
        "EXIT",
    ]))
    cases.append(("13_edge_zero_neg", "boundary", "Negative means and zero-delta series", [
        "REGISTER neg Negative",
        "REGISTER zero ZeroLine",
        "APPEND neg 1 -5",
        "APPEND neg 2 -9",
        "APPEND neg 3 0",
        "APPEND zero 1 0",
        "APPEND zero 4 0",
        "REPORT neg",
        "TREND neg",
        "REPORT zero",
        "TREND zero",
        "EXIT",
    ]))
    cases.append(("14_edge_single_ties", "boundary", "Single-point series and identical means", [
        "REGISTER solo Solo",
        "REGISTER a A",
        "REGISTER b B",
        "APPEND solo 5 42",
        "APPEND a 2 42",
        "APPEND b 8 42",
        "REPORT solo",
        "RANK mean 2",
        "RANK growth",
        "EXIT",
    ]))
    cases.append(("15_cf_early_exit", "control_flow", "EXIT stops processing immediately", [
        "REGISTER a A",
        "APPEND a 1 4",
        "EXIT",
        "REGISTER ignored I",
        "REPORT a",
    ]))
    cases.append(("16_cf_continue_break", "control_flow", "Blank lines are skipped and later lines recover", [
        "",
        "   ",
        "REGISTER a A",
        "append a 1 2",
        "REGISTER",
        "",
        "APPEND a 2 6",
        "RANK growth",
        "QUIT",
        "APPEND a 3 99",
    ]))
    cases.append(("17_cf_guards", "control_flow", "Optional arguments and default top-k guards", [
        "REGISTER a A",
        "REGISTER b B",
        "APPEND a 1 10",
        "TREND a",
        "REMOVE a",
        "REMOVE b 3",
        "REPORT b",
        "RANK mean",
        "EXIT",
    ]))
    cases.append(("18_err_syntax_args", "error_handling", "Syntax, argument and duplicate errors", [
        "REGISTER",
        "REGISTER onlyid",
        "REGISTER a A extra",
        "REMOVE",
        "TREND",
        "RANK",
        "RANK bogus",
        "REPORT",
        "ROLLBACK",
        "ROLLBACK x",
        "APPEND a x 5",
        "APPEND a 1 y",
        "REGISTER a A",
        "REGISTER a A",
        "APPEND a 2 5",
        "APPEND a 2 6",
        "REMOVE a 9",
        "REPORT a",
        "EXIT",
    ]))
    cases.append(("19_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "REGISTER a A",
        "APPEND missing 1 2",
        "APPEND a 5 10",
        "APPEND a 3 2",
        "APPEND a 6 bad",
        "REMOVE a 5",
        "TREND a",
        "APPEND a 7 4",
        "REPORT a",
        "ROLLBACK 1",
        "REGISTER b B",
        "APPEND b 1 -2",
        "REMOVE b",
        "REPORT b",
        "REGISTER b B2",
        "ROLLBACK 0",
        "EXIT",
    ]))
    return cases


def stress_scale(rng):
    """Build 500-800 valid commands with broad but deterministic coverage."""
    lines = []
    periods = {}
    for index in range(20):
        ident = "s{0:02d}".format(index)
        lines.append("REGISTER {0} Scale_{1}".format(ident, index))
        periods[ident] = 1
    for index in range(20):
        ident = "s{0:02d}".format(index)
        for step in range(30):
            period = periods[ident]
            value = rng.randint(-1000, 1000)
            lines.append("APPEND {0} {1} {2}".format(ident, period, value))
            periods[ident] = period + 1
    for index in range(12):
        ident = "s{0:02d}".format(index)
        lines.append("TREND {0} {1}".format(ident, (index % 8) + 2))
        lines.append("REPORT {0}".format(ident))
    for metric in ("growth", "volatility", "mean"):
        lines.append("RANK {0} 7".format(metric))
    lines.append("ROLLBACK 3")
    lines.append("RANK growth 5")
    for index in range(10):
        ident = "s{0:02d}".format(index)
        lines.append("APPEND {0} {1} {2}".format(
            ident, periods[ident], rng.randint(-1000, 1000)))
        periods[ident] += 1
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800
    return lines


def stress_churn(rng):
    """Interleave appends, rollback, reports and ranks across 45 rounds."""
    lines = []
    periods = {}
    for index in range(10):
        ident = "c{0:02d}".format(index)
        lines.append("REGISTER {0} Churn_{1}".format(ident, index))
        periods[ident] = 1
    for cycle in range(45):
        for index in range(10):
            ident = "c{0:02d}".format(index)
            lines.append("APPEND {0} {1} {2}".format(
                ident, periods[ident], rng.randint(-50, 50)))
            periods[ident] += 1
        lines.append("ROLLBACK 2")
        if cycle % 5 == 4:
            for offset in range(3):
                ident = "c{0:02d}".format((cycle + offset) % 10)
                lines.append("REPORT {0}".format(ident))
        if cycle % 9 == 8:
            lines.append("RANK volatility 4")
        if cycle % 13 == 12:
            lines.append("TREND c00 5")
        if cycle % 17 == 16:
            lines.append("APPEND ghost {0} 1".format(cycle + 1))
    lines.append("ROLLBACK 4")
    lines.append("RANK mean 6")
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800
    return lines


def main():
    """Generate all .in files and the manifest atomically."""
    os.makedirs(CASES, exist_ok=True)
    rng = random.Random(SEED)
    entries = []
    for case_id, tag, description, lines in fixed_cases():
        entries.append(put_case(case_id, tag, description, lines))
    entries.append(put_case(
        "20_stress_scale", "stress", "600+ deterministic appends and queries",
        stress_scale(rng)))
    entries.append(put_case(
        "21_stress_adversarial_churn", "stress", "Repeated append/rollback/query cycles",
        stress_churn(rng)))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p453_data_trend_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {0} cases".format(len(entries)))


if __name__ == "__main__":
    main()
