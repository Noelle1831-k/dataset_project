#!/usr/bin/env python3
"""Generate the deterministic 20-case semantic-preservation corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []


def add_case(name, tag, description, lines):
    if isinstance(lines, list):
        body = "\n".join(lines).rstrip("\n") + "\n"
    else:
        body = lines
    CASES.append({
        "id": name,
        "tag": tag,
        "description": description,
        "body": body,
    })


add_case("01_smoke_basic", "smoke", "Minimal initialize, add, step, query, rank and stats flow.", [
    "INIT 400",
    "ADD scout 120 300 70",
    "STEP scout 60",
    "STEP scout 80",
    "QUERY scout",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("02_smoke_workflow", "smoke", "Two vehicles with undo and a truncated ranking.", [
    "INIT 700",
    "ADD alpha 140 500 65",
    "ADD beta 110 600 80",
    "STEP alpha 75",
    "STEP beta 50",
    "UNDO 1",
    "QUERY alpha",
    "QUERY beta",
    "STEP beta 90",
    "RANK 2",
    "STATS",
    "QUIT",
])
add_case("03_func_setup_query", "functional", "Vehicle setup, repeated query scans and default rank.", [
    "INIT 1200",
    "ADD alpha 180 700 72",
    "ADD bravo 210 650 58",
    "ADD charlie 150 900 91",
    "QUERY alpha",
    "QUERY bravo",
    "QUERY charlie",
    "RANK 2",
    "STATS",
    "QUIT",
])
add_case("04_func_terrain_steps", "functional", "Long stepping run crossing several terrain segments.", [
    "INIT 1400",
    "ADD rover 170 850 64",
    "STEP rover 85",
    "STEP rover 85",
    "STEP rover 85",
    "STEP rover 85",
    "STEP rover 85",
    "STEP rover 85",
    "STEP rover 85",
    "STEP rover 85",
    "QUERY rover",
    "UNDO 2",
    "QUERY rover",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("05_func_fuel_shortage", "functional", "Minimum fuel drains to empty and triggers crawling.", [
    "INIT 900",
    "ADD sip 160 10 80",
    "STEP sip 100",
    "STEP sip 100",
    "STEP sip 100",
    "STEP sip 100",
    "STEP sip 100",
    "STEP sip 100",
    "STEP sip 100",
    "STEP sip 50",
    "STEP sip 50",
    "STEP sip 50",
    "STEP sip 50",
    "QUERY sip",
    "STATS",
    "RANK",
    "QUIT",
])
add_case("06_func_damage_finish", "functional", "Fragile high-speed vehicle finishes then rejects more steps.", [
    "INIT 600",
    "ADD rock 300 900 1",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "STEP rock 100",
    "QUERY rock",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("07_func_undo_state", "functional", "Undo across add and step records, then rebuild state.", [
    "INIT 800",
    "ADD u1 120 400 70",
    "ADD u2 90 500 90",
    "STEP u1 50",
    "STEP u2 70",
    "STEP u1 80",
    "UNDO 3",
    "QUERY u1",
    "QUERY u2",
    "ADD u2 90 500 90",
    "STEP u2 65",
    "QUERY u1",
    "QUERY u2",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("08_func_rank_ties", "functional", "Identical progress ties resolve by id, then a finish tie resolves by time.", [
    "INIT 1000",
    "ADD zed 120 500 65",
    "ADD abe 120 500 65",
    "ADD mia 120 500 65",
    "ADD bob 120 500 65",
    "STEP abe 60",
    "STEP zed 60",
    "STEP abe 60",
    "STEP zed 60",
    "STEP mia 60",
    "STEP mia 60",
    "STEP mia 60",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("09_func_stats_mixed", "functional", "Finished and unfinished vehicles contribute to aggregate statistics.", [
    "INIT 500",
    "ADD fast 300 600 40",
    "ADD mid 150 700 70",
    "ADD slow 60 800 95",
    "STEP fast 100",
    "STEP fast 100",
    "STEP fast 100",
    "STEP mid 80",
    "STEP mid 80",
    "STEP slow 50",
    "QUERY fast",
    "QUERY mid",
    "QUERY slow",
    "RANK 3",
    "STATS",
    "QUIT",
])
add_case("10_func_cross_command", "functional", "Cross-command state checks before and after a multi-record undo.", [
    "INIT 600",
    "ADD one 130 450 60",
    "STEP one 90",
    "UNDO 1",
    "ADD two 100 550 85",
    "STEP one 70",
    "STEP two 75",
    "QUERY one",
    "QUERY two",
    "RANK",
    "UNDO 2",
    "QUERY one",
    "QUERY two",
    "STEP two 45",
    "STATS",
    "QUIT",
])
add_case("11_edge_empty", "boundary", "Whitespace-only input produces no protocol output.", "  \n\n\t\n")
add_case("12_edge_thresholds", "boundary", "Every inclusive vehicle boundary, throttle edge and undo zero.", [
    "INIT 100",
    "ADD spd_lo 9 100 50",
    "ADD spd_ok 10 10 1",
    "ADD spd_hi 300 1000 100",
    "ADD spd_over 301 100 50",
    "ADD grip_lo 100 100 0",
    "ADD grip_hi 100 100 100",
    "ADD fuel_lo 100 9 50",
    "ADD fuel_ok 100 10 50",
    "ADD fuel_over 100 1001 50",
    "STEP spd_lo 0",
    "STEP spd_ok -1",
    "STEP spd_ok 0",
    "STEP spd_ok 100",
    "STEP spd_ok 101",
    "UNDO 0",
    "UNDO 1",
    "QUERY spd_ok",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Zero throttle, signed input and numeric extremes at domain edges.", [
    "INIT +1",
    "ADD zero 10 10 1",
    "STEP zero 0",
    "STEP zero 0",
    "QUERY zero",
    "STEP zero -1",
    "STEP zero 100",
    "ADD neg -5 100 50",
    "ADD badnum 100 abc 50",
    "INIT -1",
    "QUERY zero",
    "STATS",
    "QUIT",
])
add_case("14_edge_single_and_ties", "boundary", "Single-vehicle race at the minimum track length and equal-key ties.", [
    "INIT 50",
    "ADD solo 300 100 100",
    "STEP solo 100",
    "QUERY solo",
    "RANK",
    "STATS",
    "INIT 100",
    "ADD b 100 100 50",
    "ADD a 100 100 50",
    "STEP b 100",
    "STEP a 100",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("15_cf_early_exits", "control_flow", "Guard clauses and early error exits do not disturb later valid state.", [
    "FOO",
    "ADD x 100 200 50",
    "STEP ghost 50",
    "INIT 300",
    "RANK 0",
    "STEP ghost 50",
    "QUERY ghost",
    "ADD !bad 100 200 50",
    "ADD good 100 300 50",
    "STEP good 100",
    "STEP good 100",
    "UNDO 5",
    "STATS extra",
    "QUERY good",
    "QUIT",
])
add_case("16_cf_loop_continue_break", "control_flow", "Alternating loop steps, a finish break point and undo replay.", [
    "INIT 450",
    "ADD car 140 500 60",
    "STEP car 100",
    "STEP car 80",
    "STEP car 100",
    "STEP car 80",
    "STEP car 100",
    "STEP car 80",
    "STEP car 100",
    "STEP car 80",
    "STEP car 100",
    "STEP car 80",
    "STEP car 100",
    "STEP car 80",
    "QUERY car",
    "UNDO 3",
    "QUERY car",
    "RANK",
    "STATS",
    "QUIT",
])
add_case("17_err_syntax_args", "error_handling", "Malformed arity, types and trailing arguments followed by a valid command.", [
    "INIT 200",
    "INIT",
    "INIT 10 20",
    "INIT abc",
    "INIT -3",
    "ADD",
    "ADD a 100 200",
    "ADD b 100 200 50 9",
    "ADD c abc 100 50",
    "STEP",
    "STEP a",
    "STEP a abc",
    "UNDO",
    "UNDO abc",
    "QUERY",
    "QUERY a b",
    "RANK 1 2",
    "RANK abc",
    "STATS x",
    "ADD d 100 200 50",
    "STEP d 5",
    "QUERY d",
    "QUIT",
])
add_case("18_err_domain_recovery", "error_handling", "Duplicate, missing, throttle and undo domain errors followed by recovery.", [
    "INIT 200",
    "ADD dup 100 200 50",
    "ADD dup 100 200 50",
    "QUERY ghost",
    "STEP ghost 50",
    "UNDO 5",
    "STEP dup 101",
    "UNDO 1",
    "STEP dup 100",
    "ADD recovery 80 300 75",
    "STEP recovery 70",
    "QUERY dup",
    "QUERY recovery",
    "RANK 2",
    "STATS",
    "QUIT",
])

rng = random.Random(2026)
stress_scale = ["INIT 120000"]
for index in range(12):
    stress_scale.append("ADD v%d %d %d %d" % (
        index, rng.randint(80, 280), rng.randint(500, 1000), rng.randint(30, 95),
    ))
for tick in range(560):
    vid = "v%d" % rng.randint(0, 11)
    throttle = rng.randint(0, 100)
    stress_scale.append("STEP %s %d" % (vid, throttle))
    if tick % 50 == 0:
        stress_scale.append("QUERY v%d" % rng.randint(0, 11))
    if tick % 80 == 0:
        stress_scale.append("RANK 4")
    if tick % 100 == 0:
        stress_scale.append("STATS")
stress_scale.extend(["RANK 6", "STATS", "QUIT"])
add_case("19_stress_scale", "stress", "Six hundred deterministic scale commands over twelve vehicles.", stress_scale)

churn = ["INIT 200000"]
for index in range(8):
    churn.append("ADD c%d %d %d %d" % (
        index, rng.randint(90, 260), rng.randint(400, 900), rng.randint(40, 99),
    ))
for tick in range(520):
    vid = "c%d" % rng.randint(0, 7)
    churn.append("STEP %s %d" % (vid, rng.randint(0, 100)))
    if tick % 17 == 0:
        churn.append("UNDO 1")
    if tick % 41 == 0:
        churn.append("QUERY c%d" % rng.randint(0, 7))
    if tick % 73 == 0:
        churn.append("RANK 3")
    if tick % 97 == 0:
        churn.append("STATS")
churn.extend(["UNDO 2", "RANK 8", "STATS", "QUIT"])
add_case("20_stress_adversarial_churn", "stress", "Interleaved add, step, undo, query, rank and stats churn.", churn)


def main():
    case_dir = ROOT / "cases"
    case_dir.mkdir(parents=True, exist_ok=True)
    for case in CASES:
        (case_dir / (case["id"] + ".in")).write_text(case["body"], encoding="utf-8")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p020_cross_country_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [{
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        } for case in CASES],
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
