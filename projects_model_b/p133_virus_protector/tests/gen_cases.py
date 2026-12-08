"""Deterministic generator for the Virus Protector conformance suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description):
    """Register a case and materialize its input; outputs are oracle-recorded."""
    text = "\n".join(lines) + "\n"
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    (CASES_DIR / f"{case_id}.in").write_text(text, encoding="utf-8")
    (CASES_DIR / f"{case_id}.out").write_text("", encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "REGISTER alpha WEST 1200", "SCAN alpha 400", "REPORT", "EXIT",
    "SCAN alpha 1000",
], "Register, scan and report before an early exit.")

add("02_smoke_workflow", "smoke", [
    "REGISTER gate01 NORTH 4200", "REGISTER gate02 EAST 9100",
    "SCAN gate01 3600", "QUARANTINE gate02 ON", "FILTER STATUS QUARANTINED",
    "LEADERBOARD 2", "REPORT",
], "Small end-to-end protection workflow across all primary states.")

add("03_func_register_scan", "functional", [
    "REGISTER alpha WEST 0", "REGISTER beta EAST 3000",
    "SCAN alpha 499", "SCAN alpha 500", "SCAN beta 2500",
    "FILTER RISK 0 2000", "REPORT",
], "Threat accrual at the 500-unit floor and risk movement.")

add("04_func_quarantine_policy", "functional", [
    "REGISTER a1 WEST 8500", "SCAN a1 100", "QUARANTINE a1 OFF",
    "QUARANTINE a1 ON", "QUARANTINE a1 OFF", "FILTER STATUS QUARANTINED",
], "Automatic threshold isolation and explicit release policy.")

add("05_func_filters", "functional", [
    "REGISTER z9 WEST 1200", "REGISTER a2 EAST 7001",
    "REGISTER m5 NORTH 7000", "SCAN a2 999",
    "FILTER ZONE WEST", "FILTER STATUS ACTIVE", "FILTER RISK 7000 10000",
], "Each filter mode, ordering and bounded range semantics.")

add("06_func_leaderboard_ties", "functional", [
    "REGISTER d4 WEST 5000", "REGISTER c3 EAST 5000",
    "REGISTER b2 NORTH 5000", "SCAN b2 2000", "SCAN c3 1000",
    "LEADERBOARD 3", "LEADERBOARD 1",
], "Risk, threat and id tie-breaks in top-K selection.")

add("07_func_report_stats", "functional", [
    "REGISTER r1 WEST 100", "REGISTER r2 EAST 300", "REGISTER r3 NORTH 500",
    "REGISTER r4 SOUTH 9000", "QUARANTINE r4 ON", "SCAN r1 2500",
    "REPORT",
], "Mean, even median, p90, extremes and high-risk aggregation.")

add("08_func_rollback_chain", "functional", [
    "REGISTER one WEST 1000", "SCAN one 500", "REGISTER two EAST 2000",
    "SCAN two 500", "QUARANTINE two ON", "ROLLBACK 3",
    "FILTER STATUS ACTIVE", "ROLLBACK 2", "REPORT",
], "Reverse replay across scans, registration and isolation.")

add("09_func_cross_state", "functional", [
    "REGISTER alpha WEST 7000", "SCAN alpha 1500", "REGISTER beta EAST 4000",
    "QUARANTINE alpha OFF", "QUARANTINE beta ON", "SCAN beta 500",
    "FILTER STATUS QUARANTINED", "LEADERBOARD 5", "REPORT",
], "Policy decisions fed by state produced in earlier commands.")

add("10_func_scan_edges", "functional", [
    "REGISTER low WEST 0", "REGISTER high EAST 9999",
    "SCAN low 5000", "SCAN high 1", "SCAN high 5000",
    "SCAN low 1", "REPORT",
], "Risk cap, repeated scans, alerts and zero-floor threat accrual.")

add("11_edge_empty", "edge", [
    "FILTER STATUS ACTIVE", "FILTER RISK 0 10000", "LEADERBOARD 5",
    "ROLLBACK 1", "REPORT", "",
], "Queries and rollback against a completely empty registry.")

# Case generation is deterministic: zones deliberately avoid digits because
# the lexical contract admits uppercase letters only.

add("12_edge_thresholds", "edge", [
    "REGISTER t6999 WEST 6999", "REGISTER t7000 EAST 7000",
    "REGISTER t7001 NORTH 7001", "REGISTER t8499 SOUTH 8499",
    "REGISTER t8500 CORE 8500", "REGISTER t9000 EDGE 9000",
    "QUARANTINE t7000 ON", "QUARANTINE t7000 OFF",
    "QUARANTINE t7001 ON", "QUARANTINE t7001 OFF",
    "SCAN t8499 1", "SCAN t9000 1", "REPORT",
], "Exact equality and neighbor values for every policy threshold.")

add("13_edge_zero_neg_extremes", "edge", [
    "REGISTER zero WEST 0", "REGISTER tiny EAST 1",
    "REGISTER max NORTH 10000", "SCAN zero 1", "SCAN tiny 499",
    "SCAN max 5000", "QUARANTINE max OFF", "FILTER RISK 0 0",
    "REPORT",
], "Zero, one, maximum risk and rejected negative-style arguments.")

add("14_edge_single_and_ties", "edge", [
    "REGISTER only WEST 4500", "LEADERBOARD 1", "REPORT",
    "SCAN only 5000", "REGISTER peer EAST 9500", "SCAN peer 5000",
    "LEADERBOARD 2", "REPORT",
], "Single-entity statistics followed by equal high-risk leaders.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER first WEST 1000", "SCAN first 500",
    "EXIT", "REGISTER unreachable EAST 1000", "SCAN first 5000",
], "EXIT short-circuits the remaining route immediately.")

add("16_cf_loop_continue_break", "control_flow", [
    "", "REGISTER loop1 WEST 10", "BOGUS COMMAND", "",
    "SCAN loop1 20", "REPORT", "", "FILTER STATUS ACTIVE",
    "QUIT", "REPORT",
], "Blank-line continue, error recovery and QUIT loop termination.")

add("17_err_syntax_args", "error_handling", [
    "register", "REGISTER a WEST", "REGISTER a west 100",
    "REGISTER a b 100", "REGISTER ok WEST -1", "SCAN", "SCAN ok",
    "FILTER", "FILTER STATUS UNKNOWN", "FILTER RISK 10 1",
    "LEADERBOARD 0", "ROLLBACK nope", "REPORT extra", "NONSENSE",
], "Syntax, arity, token and numeric failures across the router.")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER rec WEST 100", "REGISTER rec EAST 200",
    "SCAN missing 500", "QUARANTINE missing ON",
    "QUARANTINE rec OFF", "SCAN rec 300",
    "QUARANTINE rec ON", "QUARANTINE rec ON",
    "ROLLBACK 0", "ROLLBACK 1", "FILTER STATUS ACTIVE", "REPORT",
], "Domain errors followed by successful state-mutating recovery.")

stress = []
for i in range(40):
    stress.append(f"REGISTER host{i:03d} ZONE{chr(65 + i % 6)} {RNG.randrange(0, 9001)}")
for i in range(560):
    pick = RNG.randrange(100)
    ident = f"host{RNG.randrange(40):03d}"
    if pick < 48:
        stress.append(f"SCAN {ident} {RNG.randrange(1, 5001)}")
    elif pick < 57:
        stress.append(f"QUARANTINE {ident} ON")
    elif pick < 64:
        stress.append(f"QUARANTINE {ident} OFF")
    elif pick < 72:
        stress.append(f"FILTER RISK {RNG.randrange(0, 5000)} {RNG.randrange(5000, 10001)}")
    elif pick < 79:
        stress.append("LEADERBOARD 7")
    elif pick < 85:
        stress.append(f"ROLLBACK {RNG.randrange(1, 8)}")
    elif pick < 91:
        stress.append("REPORT")
    elif pick < 96:
        stress.append(f"FILTER ZONE ZONE{chr(65 + RNG.randrange(6))}")
    else:
        stress.append(f"SCAN host{RNG.randrange(40):03d} {RNG.randrange(1, 5001)}")
add("19_stress_scale", "stress", stress,
    "600 mixed commands exercising indexes, scans and aggregates at scale.")

churn = []
for i in range(24):
    churn.append(f"REGISTER node{i:02d} ZONE{chr(65 + i % 4)} {RNG.randrange(0, 10001)}")
for i in range(330):
    ident = f"node{RNG.randrange(24):02d}"
    phase = i % 4
    if phase == 0:
        churn.append(f"SCAN {ident} {RNG.randrange(1, 5001)}")
    elif phase == 1:
        churn.append(f"QUARANTINE {ident} ON")
    elif phase == 2:
        churn.append(f"ROLLBACK {RNG.randrange(1, 5)}")
    else:
        churn.append(f"FILTER RISK {RNG.randrange(0, 3000)} 10000")
        churn.append(f"LEADERBOARD {RNG.randrange(1, 6)}")
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create, update, isolate and rollback churn cycles.")

add("21_edge_rollback_depth", "edge", [
    "REGISTER r1 WEST 100", "SCAN r1 500", "SCAN r1 500",
    "REGISTER r2 EAST 200", "ROLLBACK 50", "REPORT", "ROLLBACK 1",
], "Rollback exceeding depth is clamped; a drained journal is empty.")

add("22_func_filter_ranges", "functional", [
    "REGISTER a WEST 1000", "REGISTER b EAST 4000",
    "REGISTER c NORTH 8000", "SCAN b 1000",
    "FILTER RISK 1000 5000", "FILTER ZONE NORTH",
    "FILTER STATUS QUARANTINED", "COUNT ignored",
], "Inclusive range boundaries and a final syntax error branch.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p133_virus_protector",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(BASE / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES)} cases")
