"""Deterministic generator for the Gravity Speedway semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p018_gravity_speedway"


def write_case(cid, tag, lines, desc):
    name = cid + ".in"
    path = os.path.join(CASES, name)
    with open(path, "w") as handle:
        handle.write("\n".join(lines) + "\n")
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    }


def smoke_basic():
    return [
        "INIT 120 60",
        "ADD falcon 55 45 30",
        "",
        "STEP falcon 60 10 0",
        "QUERY falcon",
        "STATS",
        "QUIT",
    ]


def smoke_workflow():
    return [
        "INIT 90 55",
        "ADD falcon 55 45 30",
        "ADD viper 80 30 70",
        "ADD nebula 40 90 20",
        "HAZARD 10 15",
        "HAZARD 25 30",
        "STEP falcon 50 5 0",
        "STEP viper 70 20 1",
        "STEP nebula 30 -10 0",
        "RANK 3",
        "LIST",
        "STATS",
        "UNDO",
        "TRACK",
        "QUIT",
    ]


def func_add_query():
    lines = ["INIT 150 70"]
    specs = [("alpha", 50, 40, 30), ("bravo", 60, 60, 40), ("charlie", 70, 20, 90)]
    for vid, acc, hnd, mass in specs:
        lines.append("ADD %s %d %d %d" % (vid, acc, hnd, mass))
    lines.append("ADD alpha 10 10 10")
    for vid, _, _, _ in specs:
        lines.append("QUERY " + vid)
    lines.append("ADD delta 100 100 1")
    lines.append("LIST")
    lines.append("QUERY delta")
    lines.append("QUIT")
    return lines


def func_step_physics():
    lines = ["INIT 300 120"]
    lines.append("ADD light 90 60 10")
    lines.append("ADD heavy 60 20 100")
    for tick in range(6):
        lines.append("STEP light %d %d 0" % (40 + tick * 10, tick * 5))
        lines.append("STEP heavy %d %d %d" % (80 - tick * 10, -tick * 3, tick % 2))
        lines.append("QUERY light")
        lines.append("QUERY heavy")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def func_hazard():
    lines = ["INIT 60 40", "HAZARD 2 20", "HAZARD 4 50", "HAZARD 4 60", "HAZARD 6 10"]
    lines.append("ADD runner 100 100 10")
    for _ in range(4):
        lines.append("STEP runner 100 0 0")
        lines.append("QUERY runner")
    lines.append("HAZARD 7 100")
    lines.append("STEP runner 100 0 1")
    lines.append("QUERY runner")
    lines.append("TRACK")
    lines.append("QUIT")
    return lines


def func_undo():
    lines = ["INIT 200 60", "ADD a 50 50 50", "ADD b 60 60 60"]
    for _ in range(3):
        lines.append("STEP a 70 0 0")
        lines.append("STEP b 80 10 1")
    lines.append("STATS")
    for _ in range(4):
        lines.append("UNDO")
    lines.append("LIST")
    lines.append("TRACK")
    for _ in range(4):
        lines.append("UNDO")
    lines.append("LIST")
    lines.append("QUIT")
    return lines


def func_rank_ties():
    lines = ["INIT 500 100"]
    for vid in ["zulu", "alpha", "mike"]:
        lines.append("ADD %s 50 50 30" % vid)
    for _ in range(3):
        for vid in ["zulu", "alpha", "mike"]:
            lines.append("STEP %s 60 0 0" % vid)
    lines.append("RANK 3")
    lines.append("RANK 2")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def func_score_finish():
    lines = ["INIT 12 50", "ADD sprinter 100 90 5", "ADD chaser 30 30 30"]
    for _ in range(4):
        lines.append("STEP sprinter 100 0 1")
        lines.append("QUERY sprinter")
    lines.append("STEP sprinter 100 0 0")
    lines.append("STEP chaser 50 0 0")
    lines.append("SCORE sprinter")
    lines.append("SCORE chaser")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def func_stats():
    lines = ["INIT 400 90"]
    pairs = [("a", 90, 10, 10), ("b", 70, 30, 40), ("c", 50, 50, 70), ("d", 30, 90, 100)]
    for vid, acc, hnd, mass in pairs:
        lines.append("ADD %s %d %d %d" % (vid, acc, hnd, mass))
    for k in range(5):
        for vid, _, _, _ in pairs:
            lines.append("STEP %s %d %d 0" % (vid, 30 + k * 12, k * 4))
        lines.append("STATS")
    lines.append("RANK 1000")
    lines.append("QUIT")
    return lines


def func_cross_state():
    lines = ["INIT 100 45", "ADD scout 65 55 25", "HAZARD 3 25", "STEP scout 80 0 0"]
    lines.append("UNDO")
    lines.append("ADD scout 65 55 25")
    lines.append("STEP scout 80 0 0")
    lines.append("STATS")
    lines.append("HAZARD 5 40")
    lines.append("STEP scout 90 -20 1")
    lines.append("QUERY scout")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("TRACK")
    lines.append("QUIT")
    return lines


def edge_empty():
    return ["", "   ", "\t", "", "   QUIT"]


def edge_thresholds():
    lines = ["INIT 1 1", "ADD tiny 1 1 100", "STEP tiny 0 0 0", "QUERY tiny"]
    lines.append("INIT 100000 100000")
    lines.append("ADD max 100 100 1")
    lines.append("STEP max 100 -100 1")
    lines.append("STEP max 0 100 1")
    lines.append("STEP max 100 100 0")
    lines.append("QUERY max")
    lines.append("RANK 1")
    lines.append("RANK 1000")
    lines.append("RANK 1001")
    lines.append("RANK 0")
    lines.append("QUIT")
    return lines


def edge_zero_neg():
    lines = ["INIT 30 20", "ADD zero 1 1 1", "STEP zero 0 0 0", "STEP zero -0 -0 0"]
    lines.append("QUERY zero")
    lines.append("ADD negtest 50 50 50")
    lines.append("STEP negtest 100 -100 1")
    lines.append("QUERY negtest")
    lines.append("ADD stamina 10 10 90")
    for _ in range(12):
        lines.append("STEP stamina 100 100 1")
    lines.append("QUERY stamina")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def edge_single_ties():
    lines = ["INIT 50 30", "ADD solo 40 40 40", "QUERY solo", "RANK 1", "STATS"]
    lines.append("STEP solo 50 0 0")
    lines.append("RANK 5")
    lines.append("QUERY solo")
    lines.append("HAZARD 0 10")
    lines.append("HAZARD 50 10")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def cf_early_exits():
    lines = ["ADD ghost 10 10 10", "STEP ghost 10 0 0", "STATS", "LIST"]
    lines.append("INIT 40 25")
    lines.append("ADD ghost 10 10 10")
    lines.append("STEP ghost 10 0 0")
    lines.append("QUERY ghost")
    lines.append("INIT 40 25")
    lines.append("QUERY ghost")
    lines.append("QUIT")
    lines.append("STEP ghost 10 0 0")
    return lines


def cf_loop_break():
    lines = ["INIT 80 30", "ADD loop 60 60 20", "ADD skip 20 20 20"]
    for k in range(14):
        if k % 4 == 0:
            lines.append("STEP missing 50 0 0")
            continue
        if k % 4 == 1:
            lines.append("STEP loop %d %d 0" % (k * 7, k))
        elif k % 4 == 2:
            lines.append("STEP skip 0 100 1")
        else:
            lines.append("QUERY loop")
            lines.append("STATS")
    lines.append("STEP loop 100 0 1")
    lines.append("QUERY loop")
    lines.append("QUIT")
    return lines


def err_syntax():
    lines = ["INIT 100 50", "ADD", "ADD ok 10 10", "ADD ok 10 10 10 10"]
    lines.append("ADD bad!id 10 10 10")
    lines.append("ADD 12345678901234567 10 10 10")
    lines.append("ADD ok abc 10 10")
    lines.append("STEP ok 50 0")
    lines.append("STEP ok 50 0 2")
    lines.append("STEP ok 101 0 0")
    lines.append("STEP ok -1 0 0")
    lines.append("STEP ok 50 101 0")
    lines.append("STEP ok 50 -101 0")
    lines.append("BOGUS 1 2")
    lines.append("RANK")
    lines.append("QUIT")
    return lines


def err_domain_recovery():
    lines = ["INIT 0 50", "INIT 100 0", "INIT 100 50"]
    lines.append("HAZARD 101 10")
    lines.append("HAZARD 5 0")
    lines.append("HAZARD 5 101")
    lines.append("ADD a 10 10 10")
    lines.append("ADD a 20 20 20")
    lines.append("QUERY nope")
    lines.append("SCORE nope")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("ADD reborn 70 70 30")
    lines.append("STEP reborn 60 0 0")
    lines.append("QUERY reborn")
    lines.append("RANK 3")
    lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 600 400"]
    vids = ["v%d" % i for i in range(8)]
    for i, vid in enumerate(vids):
        lines.append("ADD %s %d %d %d" % (vid, 20 + i * 10, 15 + i * 9, 10 + i * 11))
    for k in range(8):
        lines.append("HAZARD %d %d" % (30 + k * 40, 5 + k * 4))
    for step in range(560):
        vid = vids[rng.randrange(len(vids))]
        throttle = rng.randrange(0, 101)
        steer = rng.randrange(-100, 101)
        boost = 1 if rng.randrange(0, 4) == 0 else 0
        lines.append("STEP %s %d %d %d" % (vid, throttle, steer, boost))
        if step % 37 == 0:
            lines.append("QUERY " + vid)
        if step % 53 == 0:
            lines.append("STATS")
        if step % 71 == 0:
            lines.append("RANK 4")
        if step % 97 == 0:
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("RANK 8")
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = ["INIT 200 60"]
    vids = ["c%d" % i for i in range(6)]
    for vid in vids:
        lines.append("ADD %s %d %d %d" % (
            vid, rng.randrange(10, 101), rng.randrange(10, 101), rng.randrange(5, 101)))
    hazards = 0
    for k in range(300):
        pick = rng.randrange(0, 10)
        vid = vids[rng.randrange(len(vids))]
        if pick == 0:
            lines.append("ADD %s %d %d %d" % (
                "x%d" % k, rng.randrange(10, 101), rng.randrange(10, 101),
                rng.randrange(5, 101)))
        elif pick == 1:
            lines.append("HAZARD %d %d" % (rng.randrange(0, 201), rng.randrange(1, 80)))
            hazards += 1
        elif pick in (2, 3, 4, 5):
            lines.append("STEP %s %d %d %d" % (
                vid, rng.randrange(0, 101), rng.randrange(-100, 101),
                1 if rng.randrange(0, 3) == 0 else 0))
        elif pick in (6, 7):
            lines.append("UNDO")
        elif pick == 8:
            lines.append("QUERY " + vid)
        else:
            lines.append("RANK %d" % rng.randrange(1, 7))
    lines.append("STATS")
    lines.append("LIST")
    lines.append("TRACK")
    lines.append("QUIT")
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    plan = [
        ("01_smoke_basic", "smoke", smoke_basic(), "basic INIT/ADD/STEP/QUERY"),
        ("02_smoke_workflow", "smoke", smoke_workflow(), "full multi-vehicle workflow"),
        ("03_func_add_query_list", "functional", func_add_query(), "add, duplicate guard, list"),
        ("04_func_step_physics", "functional", func_step_physics(), "integer physics sweeps"),
        ("05_func_hazard_triggers", "functional", func_hazard(), "hazard upgrade and spin effects"),
        ("06_func_undo_rollback", "functional", func_undo(), "undo chain restores snapshots"),
        ("07_func_rank_tiebreak", "functional", func_rank_ties(), "score then pos then id ranking"),
        ("08_func_score_finish", "functional", func_score_finish(), "finish bonus and finished guard"),
        ("09_func_stats_aggregate", "functional", func_stats(), "mean, median, leader stats"),
        ("10_func_cross_state", "functional", func_cross_state(), "interleaved hazard/undo state"),
        ("11_edge_empty", "boundary", edge_empty(), "blank and tab-only input"),
        ("12_edge_thresholds", "boundary", edge_thresholds(), "exact range thresholds"),
        ("13_edge_zero_neg_extremes", "boundary", edge_zero_neg(), "zero, signed zero, depletion"),
        ("14_edge_single_and_ties", "boundary", edge_single_ties(), "single vehicle and ties"),
        ("15_cf_early_exits", "control_flow", cf_early_exits(), "guards, reset and early QUIT"),
        ("16_cf_loop_break", "control_flow", cf_loop_break(), "continue/break style interleaving"),
        ("17_err_syntax_args", "error_handling", err_syntax(), "arity, token and range errors"),
        ("18_err_domain_recovery", "error_handling", err_domain_recovery(), "domain errors then recovery"),
        ("19_stress_scale", "stress", stress_scale(), "560 deterministic physics ticks"),
        ("20_stress_adversarial_churn", "stress", stress_churn(), "interleaved churn with undo"),
    ]
    cases = []
    for cid, tag, lines, desc in plan:
        cases.append(write_case(cid, tag, lines, desc))
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
