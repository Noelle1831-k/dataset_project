"""Deterministic case generator for p019_speed_shift (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")


def build_fixed_cases():
    """Hand-authored cases covering every command and every algorithm branch."""
    cases = []

    def add(cid, tag, desc, lines):
        cases.append({"id": cid, "tag": tag, "description": desc, "lines": lines})

    add("01_smoke_basic", "smoke", "Register two cars, filter, and probe a missing race.", [
        "REGISTER apex 320 60 80",
        "REGISTER bolt 260 40 90",
        "FILTER 0 0",
        "STATS ghost",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Full single-lap race with shifts, board and stats.", [
        "REGISTER comet 300 50 70",
        "RACE sprint 1 300 comet",
        "SHIFT sprint comet 2",
        "SHIFT sprint comet 4",
        "LEADERBOARD sprint",
        "STATS sprint",
        "QUIT",
    ])
    add("03_func_register_filter", "functional", "Registration bounds, duplicates and ordered filtering.", [
        "REGISTER alpha 400 100 100",
        "REGISTER bravo 200 50 60",
        "REGISTER charlie 320 75 90",
        "REGISTER alpha 150 10 10",
        "FILTER 300 80",
        "FILTER 0 0",
        "FILTER 401 0",
        "FILTER 200 60",
    ])
    add("04_func_race_setup", "functional", "Race creation success and every setup rejection.", [
        "REGISTER a1 300 50 70",
        "REGISTER a2 280 45 65",
        "RACE gp 2 500 a1,a2",
        "RACE gp 2 500 a1",
        "RACE gp2 2 500 a1,a1",
        "RACE gp2 2 500 a1,zz",
        "RACE 9gp 2 500 a1",
        "RACE gp3 0 500 a1",
        "RACE gp4 21 500 a1",
        "RACE gp5 2 99 a1",
        "RACE gp6 2 5001 a1",
    ])
    add("05_func_shift_gears", "functional", "Walk one car up through all eight gears.", [
        "REGISTER rocket 400 100 100",
        "RACE run 5 2000 rocket",
        "SHIFT run rocket 1",
        "SHIFT run rocket 2",
        "SHIFT run rocket 3",
        "SHIFT run rocket 4",
        "SHIFT run rocket 5",
        "SHIFT run rocket 6",
        "SHIFT run rocket 7",
        "SHIFT run rocket 8",
        "STATS run",
    ])
    add("06_func_downshift_decay", "functional", "Grip-scaled decay after a compound downshift.", [
        "REGISTER heavy 360 90 30",
        "REGISTER light 360 90 95",
        "RACE dec 3 3000 heavy,light",
        "SHIFT dec heavy 6",
        "SHIFT dec heavy 7",
        "SHIFT dec light 6",
        "SHIFT dec light 7",
        "SHIFT dec heavy 1",
        "SHIFT dec light 1",
        "SHIFT dec heavy 2",
        "SHIFT dec light 2",
        "LEADERBOARD dec",
    ])
    add("07_func_leaderboard_ties", "functional", "Identical cars tie on distance and speed, broken by id.", [
        "REGISTER zed 300 60 80",
        "REGISTER amy 300 60 80",
        "REGISTER bob 300 60 80",
        "RACE tie 1 900 zed,amy,bob",
        "SHIFT tie zed 3",
        "SHIFT tie amy 3",
        "SHIFT tie bob 3",
        "LEADERBOARD tie",
        "LEADERBOARD tie 2",
        "LEADERBOARD tie 1",
    ])
    add("08_func_rollback_chain", "functional", "Three-deep undo chain plus exhausted history.", [
        "REGISTER one 340 70 85",
        "RACE chain 2 800 one",
        "SHIFT chain one 2",
        "SHIFT chain one 4",
        "SHIFT chain one 6",
        "ROLLBACK chain",
        "ROLLBACK chain",
        "ROLLBACK chain",
        "ROLLBACK chain",
        "SHIFT chain one 3",
        "STATS chain",
    ])
    add("09_func_stats_rollup", "functional", "Mean, upper median and spread across three speeds.", [
        "REGISTER s1 200 20 50",
        "REGISTER s2 300 60 75",
        "REGISTER s3 400 100 100",
        "RACE grid 2 1200 s1,s2",
        "SHIFT grid s1 1",
        "SHIFT grid s2 8",
        "SHIFT grid s1 1",
        "SHIFT grid s2 8",
        "STATS grid",
        "RACE grid2 2 1200 s3",
        "SHIFT grid2 s3 1",
        "SHIFT grid2 s3 2",
        "SHIFT grid2 s3 3",
        "STATS grid2",
    ])
    add("10_func_cross_command", "functional", "Interleaved verbs sharing one state store.", [
        "REGISTER x1 250 30 40",
        "RACE r1 1 700 x1",
        "SHIFT r1 x1 2",
        "REGISTER x2 350 80 90",
        "BOARD",
        "FILTER 300 80",
        "FILTER",
        "STATS",
        "LEADERBOARD r1",
        "STATS r1",
        "ROLLBACK r1",
    ])
    add("11_edge_empty", "boundary", "Blank lines, whitespace and an empty session.", [
        "",
        "   ",
        "\t",
        "",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact inclusive bounds versus one-off violations on every field.", [
        "REGISTER lo 100 1 1",
        "REGISTER hi 400 100 100",
        "REGISTER bad1 99 50 50",
        "REGISTER bad2 401 50 50",
        "REGISTER bad3 200 0 50",
        "REGISTER bad4 200 101 50",
        "REGISTER bad5 200 50 0",
        "REGISTER bad6 200 50 101",
        "FILTER 100 1",
        "FILTER 100 100",
        "RACE t1 1 100 lo",
        "RACE t2 20 5000 hi",
        "RACE t3 0 500 hi",
        "RACE t4 21 500 hi",
        "SHIFT t1 lo 1",
        "SHIFT t1 lo 8",
        "SHIFT t2 hi 9",
        "SHIFT t2 hi 0",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Negative, signed, zero-padded and oversized integers.", [
        "REGISTER neg 200 -5 50",
        "REGISTER pad 0200 050 050",
        "REGISTER plus +200 +50 +50",
        "REGISTER zero 0 0 0",
        "REGISTER giant 200 50 50x",
        "REGISTER huge 999999999999999999999 50 50",
        "RACE rz 1 100 zero",
        "SHIFT rz zero -1",
        "SHIFT rz zero 1000",
        "ROLLBACK rz",
        "STATS rz",
        "FILTER -1 -1",
    ])
    add("14_edge_single_and_ties", "boundary", "Single-car race finishing, then a k-limited board.", [
        "REGISTER solo 400 100 100",
        "RACE alone 1 300 solo",
        "SHIFT alone solo 8",
        "SHIFT alone solo 8",
        "SHIFT alone solo 8",
        "SHIFT alone solo 8",
        "LEADERBOARD alone",
        "SHIFT alone solo 8",
        "STATS alone",
        "LEADERBOARD alone 0",
        "LEADERBOARD alone 5",
    ])
    add("15_cf_early_exits", "control_flow", "EXIT stops the stream early; the trailing junk is ignored.", [
        "REGISTER early 300 50 70",
        "RACE e1 1 500 early",
        "SHIFT e1 early 3",
        "EXIT",
        "REGISTER never 300 50 70",
        "SHIFT e1 early 9",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Blank lines and soft errors must not break the loop.", [
        "",
        "register mix1 260 40 60",
        "",
        "REGISTER mix2 320 70 80",
        "   ",
        "SHIFT nope mix1 2",
        "",
        "RACE mixed 2 400 mix1,mix2",
        "SHIFT mixed mix1 1",
        "bogus verb here",
        "SHIFT mixed mix2 9",
        "SHIFT mixed mix1 3",
        "shift mixed mix2 2",
        "LEADERBOARD mixed",
        "",
        "STATS mixed",
        "",
        "quit",
        "STATS mixed",
    ])
    add("17_err_syntax_args", "error_handling", "Arity, type and identifier failures with no state change.", [
        "REGISTER",
        "REGISTER only_id",
        "REGISTER too many args 1 2 3",
        "REGISTER bad! 200 50 50",
        "REGISTER 200 50 50",
        "REGISTER averylongidentifier 200 50 50",
        "FILTER",
        "FILTER 200",
        "FILTER x y",
        "RACE",
        "RACE r",
        "LEADERBOARD",
        "SHIFT",
        "SHIFT r c",
        "ROLLBACK",
        "FROBNICATE r",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", [
        "REGISTER rec1 300 60 70",
        "REGISTER rec1 300 60 70",
        "RACE rr 1 400 rec1",
        "RACE rr 1 400 rec1",
        "SHIFT rr ghost 2",
        "SHIFT ghost rec1 2",
        "SHIFT rr rec1 0",
        "SHIFT rr rec1 9",
        "SHIFT rr rec1 8",
        "ROLLBACK rr",
        "SHIFT rr rec1 8",
        "SHIFT rr rec1 8",
        "SHIFT rr rec1 8",
        "ROLLBACK rr",
        "STATS rr",
        "LEADERBOARD rr",
        "REGISTER late 150 10 10",
        "RACE rr2 2 300 late,rec1",
        "SHIFT rr2 late 2",
        "STATS rr2",
    ])
    add("19_stress_scale", "stress", "600+ deterministic commands across 40 cars and 6 races.", [])
    add("20_stress_adversarial_churn", "stress", "Interleaved create, shift, undo and query churn.", [])
    return cases


def build_stress_scale(rng):
    """Wide fan-out: many cars, several races, hundreds of gear decisions."""
    lines = []
    cars = []
    for index in range(40):
        car_id = "car%02d" % index
        top = 100 + (index * 7) % 300
        accel = 1 + (index * 13) % 100
        grip = 1 + (index * 29) % 100
        lines.append("REGISTER %s %d %d %d" % (car_id, top, accel, grip))
        cars.append(car_id)
    for race_index in range(6):
        picked = cars[race_index * 6:race_index * 6 + 6]
        lines.append("RACE league%d %d %d %s" % (
            race_index, 1 + race_index % 3, 800 + race_index * 400, ",".join(picked)))
    race_ids = ["league%d" % i for i in range(6)]
    for step in range(620):
        race_id = race_ids[step % 6]
        car_id = cars[(step * 3 + step // 6) % 40]
        gear = 1 + (step * 5 + step // 7) % 8
        if step % 97 == 0:
            lines.append("ROLLBACK %s" % race_id)
        elif step % 89 == 0:
            lines.append("LEADERBOARD %s 3" % race_id)
        elif step % 83 == 0:
            lines.append("STATS %s" % race_id)
        elif step % 79 == 0:
            lines.append("FILTER %d %d" % (150 + step % 200, step % 100))
        lines.append("SHIFT %s %s %d" % (race_id, car_id, gear))
    lines.append("STATS league0")
    lines.append("LEADERBOARD league5")
    lines.append("EXIT")
    return lines


def build_churn(rng):
    """Adversarial churn: duplicate creates, undo storms and repeated queries."""
    lines = []
    for index in range(12):
        lines.append("REGISTER ch%02d %d %d %d" % (
            index, 100 + index * 20, 1 + index * 7, 1 + index * 9))
    race_ids = []
    for index in range(4):
        roster = ",".join("ch%02d" % i for i in range(index * 3, index * 3 + 3))
        race_id = "churn%d" % index
        lines.append("RACE %s 2 %d %s" % (race_id, 600 + index * 200, roster))
        race_ids.append(race_id)
    for step in range(480):
        kind = step % 11
        race_id = race_ids[step % 4]
        car_id = "ch%02d" % ((step * 5) % 12)
        if kind == 0:
            lines.append("ROLLBACK %s" % race_id)
        elif kind == 1:
            lines.append("ROLLBACK %s" % race_ids[(step + 1) % 4])
        elif kind == 2:
            lines.append("LEADERBOARD %s %d" % (race_id, 1 + step % 3))
        elif kind == 3:
            lines.append("STATS %s" % race_id)
        elif kind == 4:
            lines.append("FILTER %d %d" % (step % 400, step % 100))
        elif kind == 5:
            lines.append("REGISTER ch%02d 300 50 50" % (step % 12))
        elif kind == 6:
            lines.append("SHIFT %s ghost %d" % (race_id, 1 + step % 8))
        elif kind == 7:
            lines.append("SHIFT %s %s %d" % (race_id, car_id, 9))
        else:
            lines.append("SHIFT %s %s %d" % (race_id, car_id, 1 + (step * 3) % 8))
    lines.append("STATS churn0")
    lines.append("LEADERBOARD churn3 4")
    lines.append("QUIT")
    return lines


def write_cases():
    """Materialise .in files plus the manifest, and return the manifest."""
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    rng = random.Random(7777)
    cases = build_fixed_cases()
    for case in cases:
        if case["id"] == "19_stress_scale":
            case["lines"] = build_stress_scale(rng)
        elif case["id"] == "20_stress_adversarial_churn":
            case["lines"] = build_churn(rng)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p019_speed_shift",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        name = case["id"] + ".in"
        path = os.path.join(CASES, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return manifest


if __name__ == "__main__":
    result = write_cases()
    print("generated cases:", len(result["cases"]))
