"""Deterministic generator for the Breakneck Racer semantic preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p012_breakneck_racer"

RNG = random.Random(2026)


def car_line(cid, speed, accel, handling, mass, owner="team"):
    return "CAR %s %d %d %d %d %s" % (cid, speed, accel, handling, mass, owner)


def track_line(tid, length, grip, corners):
    return "TRACK %s %d %d %d" % (tid, length, grip, corners)


def base_world(cars=4, tracks=2, races=1):
    """Build a reusable world preamble with deterministic entities."""
    lines = ["INIT 128"]
    for i in range(cars):
        lines.append(
            car_line("c%02d" % i, 120 + i * 30, 40 + i * 5, 85 - i * 10, 700 + i * 50)
        )
    for i in range(tracks):
        lines.append(track_line("t%d" % i, 4000 + i * 1500, 40 + i * 20, 20 + i * 30))
    for i in range(races):
        field = " ".join("c%02d" % i for i in range(min(cars, 3)))
        lines.append("RACE r%d t0 %d %s" % (i, min(cars, 3), field))
    return lines


def case_smoke_basic():
    lines = ["INIT 64"]
    lines.append(car_line("bolt", 260, 70, 90, 900, "red"))
    lines.append(track_line("spiral", 5000, 60, 35))
    lines.append("QUERY CARS")
    lines.append("RACE solo spiral 1 bolt")
    lines.append("TICK solo 2")
    lines.append("QUERY TRACKS")
    lines.append("STATS solo")
    lines.append("QUIT")
    return lines


def case_smoke_workflow():
    lines = ["INIT 128"]
    lines.append(car_line("alpha", 200, 50, 80, 800))
    lines.append(car_line("beta", 240, 30, 60, 1000))
    lines.append(track_line("ridge", 6000, 50, 40))
    lines.append("RACE grand t0 2 alpha beta")
    lines.append("TICK grand 5")
    lines.append("QUERY LEADER grand")
    lines.append("QUERY RACE grand")
    lines.append("STATS grand")
    lines.append("UNDO 1")
    lines.append("QUERY RACE grand")
    lines.append("QUIT")
    return lines


def case_func_car_replace():
    lines = ["INIT 32"]
    lines.append(car_line("n1", 180, 60, 70, 800, "one"))
    lines.append(car_line("n2", 300, 90, 95, 600, "two"))
    lines.append(car_line("n1", 400, 100, 100, 500, "three"))
    lines.append("QUERY CARS")
    lines.append("CAR n3 0 0 0 2000 slow")
    lines.append("QUERY CARS")
    lines.append("QUIT")
    return lines


def case_func_track_matrix():
    lines = ["INIT 64"]
    lines.append(track_line("hairpin", 900, 100, 200))
    lines.append(track_line("oval", 100000, 0, 0))
    lines.append(track_line("mixed", 12345, 55, 77))
    lines.append("QUERY TRACKS")
    lines.append("TRACK hairpin 1000 90 190")
    lines.append("QUERY TRACKS")
    lines.append("QUIT")
    return lines


def case_func_race_start():
    lines = base_world(5, 2, 0)
    lines.append("RACE opening t1 3 c00 c02 c04")
    lines.append("QUERY RACE opening")
    lines.append("RACE opening t0 3 c00 c02 c04")
    lines.append("QUERY RACE opening")
    lines.append("QUERY LEADER opening")
    lines.append("QUIT")
    return lines


def case_func_tick_physics():
    lines = ["INIT 64"]
    lines.append(car_line("fast", 400, 100, 100, 400))
    lines.append(car_line("grip", 250, 55, 80, 900))
    lines.append(track_line("twisty", 8000, 80, 60))
    lines.append("RACE dash twisty 2 fast grip")
    for k in (1, 2, 3, 7, 11):
        lines.append("TICK dash %d" % k)
    lines.append("QUERY RACE dash")
    lines.append("QUERY BEST dash 2")
    lines.append("STATS dash")
    lines.append("QUIT")
    return lines


def case_func_ranking_ties():
    lines = ["INIT 64"]
    for cid in ("zz", "aa", "mm", "bb"):
        lines.append(car_line(cid, 200, 50, 75, 800))
    lines.append(track_line("flat", 20000, 50, 0))
    lines.append("RACE tie flat 4 zz aa mm bb")
    lines.append("TICK tie 3")
    lines.append("QUERY BEST tie 4")
    lines.append("QUERY LEADER tie")
    lines.append("TICK tie 2")
    lines.append("QUERY BEST tie 2")
    lines.append("QUIT")
    return lines


def case_func_undo_replay():
    lines = base_world(3, 1, 1)
    lines.append("TICK r0 4")
    lines.append("QUERY RACE r0")
    lines.append("UNDO 1")
    lines.append("QUERY RACE r0")
    lines.append(car_line("c99", 300, 70, 90, 500))
    lines.append("RACE extra t0 2 c00 c99")
    lines.append("TICK extra 3")
    lines.append("UNDO 2")
    lines.append("QUERY CARS")
    lines.append("QUERY RACE r0")
    lines.append("QUIT")
    return lines


def case_func_cross_state():
    lines = base_world(4, 2, 1)
    lines.append("RACE second t1 4 c00 c01 c02 c03")
    lines.append("TICK r0 6")
    lines.append("TICK second 6")
    lines.append("QUERY BEST r0 3")
    lines.append("QUERY BEST second 3")
    lines.append("STATS r0")
    lines.append("STATS second")
    lines.append("UNDO 1")
    lines.append("STATS second")
    lines.append("QUERY CARS")
    lines.append("QUIT")
    return lines


def case_func_finish():
    lines = ["INIT 32"]
    lines.append(car_line("rocket", 400, 100, 95, 300))
    lines.append(track_line("sprint", 300, 100, 0))
    lines.append("RACE burn sprint 1 rocket")
    lines.append("TICK burn 1")
    lines.append("QUERY RACE burn")
    lines.append("TICK burn 4")
    lines.append("QUERY RACE burn")
    lines.append("STATS burn")
    lines.append("QUERY LEADER burn")
    lines.append("QUIT")
    return lines


def case_edge_empty():
    return ["", "   ", "\t", ""]


def case_edge_thresholds():
    lines = ["INIT 8"]
    lines.append(car_line("lo", 0, 0, 0, 100))
    lines.append(car_line("hi", 400, 100, 100, 2000))
    lines.append(track_line("tmin", 1, 0, 0))
    lines.append(track_line("tmax", 100000, 100, 200))
    lines.append("RACE rmin tmin 1 lo")
    lines.append("RACE rmax tmax 2 lo hi")
    lines.append("TICK rmin 1")
    lines.append("TICK rmax 50")
    lines.append("QUERY LEADER rmin")
    lines.append("QUERY BEST rmax 2")
    lines.append("STATS rmax")
    lines.append("UNDO 32")
    lines.append("QUERY RACE rmax")
    lines.append("QUIT")
    return lines


def case_edge_extremes():
    lines = ["INIT 16"]
    lines.append(car_line("neg", -1, 0, 0, 100))
    lines.append(car_line("big", 401, 0, 0, 100))
    lines.append(car_line("ok", 0, 0, 0, 100))
    lines.append(track_line("zero", 0, 0, 0))
    lines.append("TICK ghost 0")
    lines.append("TICK ghost -3")
    lines.append("TICK ghost 51")
    lines.append("UNDO 0")
    lines.append("UNDO -1")
    lines.append("QUERY ZZZ")
    lines.append("QUIT")
    return lines


def case_edge_single_ties():
    lines = ["INIT 8"]
    lines.append(car_line("solo", 150, 25, 50, 1200))
    lines.append(track_line("one", 1000, 25, 10))
    lines.append("RACE alone one 1 solo")
    lines.append("QUERY LEADER alone")
    lines.append("QUERY BEST alone 8")
    lines.append("STATS alone")
    lines.append(car_line("dup", 150, 25, 50, 1200))
    lines.append("RACE twins one 2 solo dup")
    lines.append("TICK twins 2")
    lines.append("QUERY BEST twins 2")
    lines.append("QUIT")
    return lines


def case_cf_early_exits():
    lines = ["INIT 16"]
    lines.append("QUERY CARS")
    lines.append("TICK nothing 2")
    lines.append("QUIT")
    lines.append("STATS nothing")
    lines.append("CAR late 100 10 10 500")
    return lines


def case_cf_loops():
    lines = ["INIT 64"]
    lines.append(car_line("a", 380, 90, 100, 400))
    lines.append(car_line("b", 120, 40, 30, 1800))
    lines.append(track_line("enduro", 50000, 10, 5))
    lines.append("RACE long enduro 2 a b")
    for _ in range(3):
        lines.append("TICK long 50")
        lines.append("QUERY LEADER long")
        lines.append("UNDO 1")
        lines.append("TICK long 10")
    lines.append("STATS long")
    lines.append("QUERY RACE long")
    lines.append("QUIT")
    return lines


def case_err_syntax():
    lines = ["INIT 16"]
    lines.append("CAR")
    lines.append("CAR a 1 2")
    lines.append("CAR a x 10 10 500")
    lines.append("TRACK t 100 50")
    lines.append("TRACK t 100 x 5")
    lines.append("RACE r t 0")
    lines.append("BOGUS 1 2 3")
    lines.append("QUERY")
    lines.append("QUERY BEST r")
    lines.append("QUIT")
    return lines


def case_err_domain_recovery():
    lines = ["INIT 16"]
    lines.append(car_line("bad id!", 100, 10, 10, 500))
    lines.append(car_line("ok1", 100, 10, 10, 500))
    lines.append(track_line("tr", 1000, 50, 10))
    lines.append("RACE r9 tr 2 ok1 ghost")
    lines.append("RACE r9 tr 2 ok1 ok1")
    lines.append("RACE r9 tr 5 ok1")
    lines.append("QUERY RACE r9")
    lines.append("TICK r9 2")
    lines.append("UNDO 9")
    lines.append("QUERY RACE missing")
    lines.append("STATS missing")
    lines.append("QUERY CARS")
    lines.append("QUIT")
    return lines


def case_stress_scale():
    lines = ["INIT 512"]
    for i in range(40):
        lines.append(car_line("s%02d" % i, 100 + i * 7, 20 + i % 40, 40 + i % 55, 400 + i * 30))
    for i in range(10):
        lines.append(track_line("k%d" % i, 5000 + i * 2500, i * 11, i * 9))
    for i in range(10):
        field = " ".join("s%02d" % ((i * 3 + j) % 40) for j in range(4))
        lines.append("RACE g%d k%d 4 %s" % (i, i, field))
    tick_count = 0
    while len(lines) < 600:
        rid = "g%d" % (tick_count % 10)
        choice = tick_count % 7
        if choice == 0:
            lines.append("TICK %s %d" % (rid, 1 + tick_count % 9))
        elif choice == 1:
            lines.append("QUERY BEST %s %d" % (rid, 1 + tick_count % 4))
        elif choice == 2:
            lines.append("STATS %s" % rid)
        elif choice == 3:
            lines.append("QUERY RACE %s" % rid)
        elif choice == 4:
            lines.append("QUERY LEADER %s" % rid)
        elif choice == 5:
            lines.append("UNDO 1")
        else:
            lines.append("TICK %s 25" % rid)
        tick_count += 1
    lines.append("QUERY CARS")
    lines.append("QUERY TRACKS")
    lines.append("QUIT")
    return lines


def case_stress_churn():
    lines = ["INIT 256"]
    for i in range(12):
        lines.append(car_line("x%02d" % i, 120 + i * 15, 20 + i * 4, 30 + i * 4, 500 + i * 60))
    lines.append(track_line("churn", 12000, 45, 55))
    for j in range(5):
        lines.append("RACE c%d churn 4 x00 x01 x02 x03" % j)
    lines.append("RACE c0 churn 4 x00 x01 x02 x03")
    for i in range(260):
        step = i % 11
        if step == 0:
            lines.append(car_line("x%02d" % (i % 12), 100 + i % 300, i % 100, i % 100, 300 + i % 1500))
        elif step == 1:
            lines.append("RACE c%d churn 3 x%02d x%02d x%02d" % (i % 5, i % 12, (i + 4) % 12, (i + 7) % 12))
        elif step == 2:
            lines.append("TICK c%d %d" % (i % 5, 1 + i % 6))
        elif step == 3:
            lines.append("UNDO %d" % (1 + i % 3))
        elif step == 4:
            lines.append("QUERY BEST c%d 3" % (i % 5))
        elif step == 5:
            lines.append("STATS c%d" % (i % 5))
        elif step == 6:
            lines.append("QUERY RACE c%d" % (i % 5))
        elif step == 7:
            lines.append("QUERY LEADER c%d" % (i % 5))
        elif step == 8:
            lines.append("TRACK churn %d %d %d" % (9000 + i, i % 101, i % 201))
        elif step == 9:
            lines.append("QUERY TRACKS")
        else:
            lines.append("TICK c%d 3" % ((i + 2) % 5))
    lines.append("QUERY CARS")
    lines.append("QUIT")
    return lines


def build_cases():
    specs = [
        ("01_smoke_basic", "smoke", case_smoke_basic, "basic registry and stats query"),
        ("02_smoke_workflow", "smoke", case_smoke_workflow, "race tick undo workflow"),
        ("03_func_car_replace", "functional", case_func_car_replace, "car create and replace semantics"),
        ("04_func_track_matrix", "functional", case_func_track_matrix, "track bounds and replacement"),
        ("05_func_race_start", "functional", case_func_race_start, "race start validation and rebind"),
        ("06_func_tick_physics", "functional", case_func_tick_physics, "integer physics and damage accumulation"),
        ("07_func_ranking_ties", "functional", case_func_ranking_ties, "multi-key ranking tie breaks"),
        ("08_func_undo_replay", "functional", case_func_undo_replay, "undo stack rollback of state"),
        ("09_func_cross_state", "functional", case_func_cross_state, "cross command shared state"),
        ("10_func_finish", "functional", case_func_finish, "finish line capping and leader"),
        ("11_edge_empty", "boundary", case_edge_empty, "empty and whitespace stdin"),
        ("12_edge_thresholds", "boundary", case_edge_thresholds, "min and max threshold sweeps"),
        ("13_edge_zero_neg_extremes", "boundary", case_edge_extremes, "zero negative and extreme args"),
        ("14_edge_single_and_ties", "boundary", case_edge_single_ties, "single car and tied field"),
        ("15_cf_early_exits", "control_flow", case_cf_early_exits, "early exit and guarded commands"),
        ("16_cf_loop_continue_break", "control_flow", case_cf_loops, "long tick loops and repeated undo"),
        ("17_err_syntax_args", "error_handling", case_err_syntax, "syntax arity and type errors"),
        ("18_err_domain_recovery", "error_handling", case_err_domain_recovery, "domain errors followed by recovery"),
        ("19_stress_scale", "stress", case_stress_scale, "600 command mixed scale stress"),
        ("20_stress_adversarial_churn", "stress", case_stress_churn, "churn with interleaved mutators and undo"),
    ]
    return specs


def main():
    os.makedirs(CASES, exist_ok=True)
    specs = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, builder, desc in specs:
        lines = builder()
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as fh:
            fh.write("\n".join(lines) + "\n")
        manifest["cases"].append(
            {
                "id": cid,
                "tag": tag,
                "in_file": "cases/" + cid + ".in",
                "out_file": "cases/" + cid + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": desc,
            }
        )
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
