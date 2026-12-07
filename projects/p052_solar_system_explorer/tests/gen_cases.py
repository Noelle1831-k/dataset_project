"""Deterministic generator for the Solar System Explorer case suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
BODIES = ["SOL", "MER", "VEN", "EAR", "LUN", "MAR", "JUP", "EUR", "SAT", "TIT", "NEP"]
FILTERS = ["all", "scanned", "unscanned", "hazard", "reachable"]


def build_stress(rng):
    lines = []
    ships = ["s%02d" % i for i in range(12)]
    for i in range(650):
        pick = rng.randrange(100)
        ship = ships[rng.randrange(len(ships))]
        if pick < 6:
            fuel = rng.randrange(600, 2501)
            hull = rng.randrange(15, 101)
            lines.append("INIT %s %d %d" % (ship, fuel, hull))
        elif pick < 40:
            lines.append("VISIT %s %s" % (ship, BODIES[rng.randrange(len(BODIES))]))
        elif pick < 58:
            lines.append("SCAN %s" % ship)
        elif pick < 70:
            lines.append("REPAIR %s %d" % (ship, rng.randrange(1, 51)))
        elif pick < 78:
            lines.append("UNDO %d" % rng.randrange(1, 9))
        elif pick < 86:
            lines.append("CATALOG %s %s" % (ship, FILTERS[rng.randrange(len(FILTERS))]))
        elif pick < 92:
            lines.append("RANK %d" % rng.randrange(1, 21))
        elif pick < 96:
            lines.append("REPORT %s" % ship)
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_churn(rng):
    lines = []
    ships = ["a1", "b2", "c3", "d4", "e5", "f6"]
    for ship in ships:
        lines.append("INIT %s 1200 90" % ship)
    for i in range(380):
        pick = rng.randrange(100)
        ship = ships[rng.randrange(len(ships))]
        if pick < 9:
            tag = "n%02d" % (i % 25)
            lines.append("INIT %s %d %d" % (tag, rng.randrange(300, 1800), rng.randrange(20, 101)))
        elif pick < 38:
            lines.append("VISIT %s %s" % (ship, BODIES[rng.randrange(len(BODIES))]))
        elif pick < 55:
            lines.append("SCAN %s" % ship)
        elif pick < 65:
            lines.append("REPAIR %s %d" % (ship, rng.randrange(1, 30)))
        elif pick < 78:
            lines.append("UNDO %d" % rng.randrange(1, 4))
        elif pick < 86:
            lines.append("REPORT %s" % ship)
        elif pick < 92:
            lines.append("CATALOG %s %s" % (ship, FILTERS[rng.randrange(len(FILTERS))]))
        elif pick < 97:
            lines.append("RANK %d" % rng.randrange(1, 21))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Basic init, report, travel and scan.", [
        "INIT a1 500 90", "REPORT a1", "STATS", "VISIT a1 MER", "SCAN a1", "REPORT a1", "QUIT"]))
    cases.append(("02_smoke_workflow", "smoke", "Full workflow with repair, rank and undo.", [
        "INIT scout 900 100", "VISIT scout EAR", "SCAN scout", "VISIT scout LUN", "SCAN scout",
        "REPAIR scout 10", "CATALOG scout scanned", "RANK 5", "UNDO 2", "REPORT scout", "STATS"]))
    cases.append(("03_func_init_visit", "functional", "Fleet creation, duplicate ids and travel costs.", [
        "INIT a 1000 100", "INIT b 500 80", "INIT a 10 10", "VISIT a MER", "VISIT a VEN",
        "VISIT a EAR", "VISIT a LUN", "VISIT b JUP", "REPORT a", "CATALOG b reachable",
        "RANK 3", "STATS"]))
    cases.append(("04_func_scan_science", "functional", "Scan gains, sun rejection and duplicate scans.", [
        "INIT sc 800 100", "SCAN sc", "VISIT sc EAR", "SCAN sc", "SCAN sc", "VISIT sc LUN",
        "SCAN sc", "VISIT sc MAR", "SCAN sc", "VISIT sc TIT", "SCAN sc", "REPORT sc", "STATS"]))
    cases.append(("05_func_repair_budget", "functional", "Repair clipping by hull space and fuel budget.", [
        "INIT r1 20 50", "REPAIR r1 50", "REPAIR r1 10", "INIT r2 500 99", "REPAIR r2 1",
        "REPAIR r2 50", "INIT r3 0 10", "REPAIR r3 5", "INIT r4 500 100", "REPAIR r4 1",
        "REPAIR r4 0", "REPAIR r4 -3", "REPAIR r4 51", "STATS"]))
    cases.append(("06_func_undo_replay", "functional", "Snapshot replay through multiple undo depths.", [
        "INIT u 900 100", "VISIT u JUP", "SCAN u", "REPAIR u 5", "REPORT u", "UNDO 1",
        "REPORT u", "UNDO 2", "REPORT u", "UNDO 200", "STATS", "UNDO 1", "CATALOG u all"]))
    cases.append(("07_func_catalog_filters", "functional", "Every catalog filter branch.", [
        "INIT c 2000 100", "VISIT c SAT", "SCAN c", "VISIT c NEP", "CATALOG c all",
        "CATALOG c scanned", "CATALOG c unscanned", "CATALOG c hazard", "CATALOG c reachable",
        "CATALOG c bogus", "CATALOG c ALL"]))
    cases.append(("08_func_rank_ties", "functional", "Score ties broken by ascending ship id.", [
        "INIT aa 300 100", "INIT ab 300 100", "INIT ac 300 99", "RANK 20", "RANK 1",
        "INIT aa 1 1", "RANK 0", "RANK 21", "RANK -1", "STATS"]))
    cases.append(("09_func_report_stats", "functional", "Report rendering and global aggregates.", [
        "INIT s1 100 40", "INIT s2 0 1", "REPORT s1", "REPORT s2", "STATS", "VISIT s1 MER",
        "SCAN s1", "VISIT s2 MER", "REPAIR s2 1", "STATS", "REPORT ghost", "STATS"]))
    cases.append(("10_func_cross_state", "functional", "Multi-ship state and partial rollback.", [
        "INIT x 2000 100", "INIT y 2000 30", "VISIT y NEP", "VISIT y MER", "SCAN y",
        "VISIT y LUN", "SCAN y", "REPORT x", "CATALOG x all", "UNDO 3", "REPORT y",
        "STATS", "VISIT x JUP", "SCAN x", "RANK 5"]))
    cases.append(("11_edge_empty", "boundary", "Whitespace-only input produces no output.", [
        "   ", "", "\t", "  "]))
    cases.append(("12_edge_thresholds", "boundary", "Exact command numeric boundaries.", [
        "INIT t0 0 1", "INIT t1 9999 100", "INIT t2 10000 100", "INIT t3 5 0",
        "INIT t4 5 101", "REPAIR t0 1", "REPAIR t0 50", "REPAIR t1 50", "VISIT t0 MER",
        "VISIT t0 SOL", "VISIT t1 SOL", "VISIT t1 MER", "REPAIR t1 50", "REPAIR t1 1",
        "UNDO 200", "UNDO 1", "RANK 1", "STATS"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero, negative and malformed scalars.", [
        "INIT z 0 1", "INIT zz 00 10", "INIT z2 +5 10", "INIT z3 -1 10", "INIT z4 10 -1",
        "INIT z5 10 001", "VISIT z MER", "VISIT z SOL", "CATALOG z reachable",
        "REPAIR z 50", "SCAN z", "REPORT z", "RANK 1", "STATS", "UNDO 0", "UNDO -2",
        "UNDO 201"]))
    cases.append(("14_edge_single_and_ties", "boundary", "Single-ship fleet and identical-score ties.", [
        "INIT solo 42 7", "RANK 1", "RANK 20", "REPORT solo", "CATALOG solo all", "STATS",
        "INIT twin 42 7", "RANK 2", "UNDO 1", "RANK 1", "STATS"]))
    cases.append(("15_cf_early_exits", "control_flow", "Quit and early guard exits.", [
        "INIT q 100 50", "QUIT", "INIT q 1 1", "STATS", "VISIT", "VISIT q",
        "VISIT q MER extra", "REPORT", "CATALOG", "RANK", "SCAN q MER", "UNDO 1 2",
        "BOGUS q", "", "STATS q", "REPORT nosuch"]))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Hazard loop break and recovery.", [
        "INIT frail 500 1", "VISIT frail MER", "SCAN frail", "REPAIR frail 5",
        "CATALOG frail all", "REPORT frail", "INIT tough 500 3", "VISIT tough MER",
        "VISIT tough VEN", "VISIT tough EAR", "UNDO 1", "REPAIR tough 5", "REPORT tough",
        "STATS", "INIT h 1000 1", "VISIT h NEP", "REPORT h"]))
    cases.append(("17_err_syntax_args", "error_handling", "Malformed commands and identifiers.", [
        "BOGUS", "init a 1 1", "INIT", "INIT a 100", "INIT a 100 50 1", "INIT A 100 50",
        "INIT 1a 100 50", "INIT abcdefghi 100 50", "INIT a-1 100 50", "INIT a 1e3 50",
        'INIT a "10" 50', "VISIT a", "VISIT a MER X", "SCAN", "SCAN a b", "REPAIR a",
        "REPAIR a 1 2", "UNDO", "UNDO 1 2", "REPORT", "REPORT a b", "CATALOG",
        "CATALOG a all x", "CATALOG a ALL", "RANK", "RANK 1 2", "RANK abc", "STATS x",
        "INIT good 100 50", "REPORT good", "STATS"]))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by recovery.", [
        "VISIT no MER", "SCAN no", "REPAIR no 5", "REPORT no", "CATALOG no", "INIT r 100 50",
        "VISIT r XXX", "VISIT r SOL", "SCAN r", "INIT r 1 1", "VISIT r JUP", "SCAN r",
        "REPAIR r 5", "SCAN r", "UNDO 1", "REPORT r", "INIT lost 10 1", "VISIT lost NEP",
        "REPAIR lost 5", "SCAN lost", "REPORT lost", "UNDO 2", "REPORT lost", "STATS"]))
    cases.append(("21_edge_capacity", "boundary", "Forty-ship capacity boundary.", 
        ["INIT v%02d 10 10" % i for i in range(40)] + [
        "INIT v40 10 10", "RANK 20", "STATS", "CATALOG v00 all", "UNDO 200", "RANK 20", "STATS"]))
    rng = random.Random(2026)
    cases.append(("19_stress_scale", "stress", "650 deterministic mixed operations.", build_stress(rng)))
    rng2 = random.Random(2026)
    cases.append(("20_stress_adversarial_churn", "stress", "380 interleaved churn operations.", build_churn(rng2)))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, desc, lines in build_cases():
        text = "\n".join(lines)
        if text:
            text += "\n"
        in_name = case_id + ".in"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    entries.sort(key=lambda item: item["id"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p052_solar_system_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
