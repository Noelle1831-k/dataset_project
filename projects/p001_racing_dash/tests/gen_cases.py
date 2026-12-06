"""Deterministic generator for the Racing Dash semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
TASK_ID = "p001_racing_dash"


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 5000"]
    ids = []
    for i in range(40):
        cid = "car%02d" % i
        ids.append(cid)
        speed = rng.randint(40, 220)
        boost = rng.randint(0, 90)
        nos = rng.randint(0, 6)
        lane = rng.randint(0, 2)
        lines.append("ADD_CAR %s %d %d %d %d" % (cid, speed, boost, nos, lane))
    guard = 0
    while len(lines) < 660 and guard < 2000:
        guard += 1
        op = rng.randint(0, 7)
        if op == 0:
            lines.append("STEP %d" % rng.randint(1, 6))
        elif op == 1:
            lines.append("STATE %s" % rng.choice(ids))
        elif op == 2:
            lines.append("BOOST %s %d" % (rng.choice(ids), rng.randint(1, 40)))
        elif op == 3:
            lines.append("TRAFFIC %d %d" % (rng.randint(0, 2), rng.randint(1, 5)))
        elif op == 4:
            lines.append("STANDINGS")
        elif op == 5:
            lines.append("STATS")
        elif op == 6:
            lines.append("UNDO")
        else:
            lines.append("STEP %d" % rng.randint(7, 20))
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(4041)
    lines = ["INIT 1200"]
    known = []
    for i in range(60):
        cid = "hx%02d" % i
        known.append(cid)
        lines.append("ADD_CAR %s %d %d %d %d" % (
            cid, rng.randint(1, 90), rng.randint(0, 30),
            rng.randint(0, 4), rng.randint(0, 2)))
        pick = rng.randint(0, 9)
        if pick == 0:
            lines.append("STEP %d" % rng.randint(1, 4))
        elif pick == 1:
            lines.append("TRAFFIC %d 2" % rng.randint(0, 2))
        elif pick == 2:
            lines.append("BOOST %s %d" % (rng.choice(known), rng.randint(1, 20)))
        elif pick == 3:
            lines.append("STATE %s" % rng.choice(known))
        elif pick == 4:
            lines.append("STANDINGS")
        elif pick == 5:
            lines.append("UNDO")
        elif pick == 6:
            lines.append("ADD_CAR %s 0 0 0 0" % rng.choice(known))
        elif pick == 7:
            lines.append("STATE ghost%d" % i)
        elif pick == 8:
            lines.append("STEP %d" % rng.randint(5, 25))
        else:
            lines.append("STATS")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("STANDINGS")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke",
     "Basic init, roster, step, standings and stats",
     ["INIT 1000",
      "ADD_CAR falcon 120 40 3 0",
      "ADD_CAR viper 110 30 2 1",
      "STEP 2",
      "STANDINGS",
      "STATE falcon",
      "STATS",
      "QUIT"]),
    ("02_smoke_workflow", "smoke",
     "End-to-end race workflow with traffic and boost",
     ["INIT 500",
      "ADD_CAR alpha 100 50 2 0",
      "ADD_CAR beta 90 0 0 1",
      "ADD_CAR gamma 80 10 1 2",
      "STEP 3",
      "STANDINGS",
      "TRAFFIC 1 1",
      "BOOST alpha 2",
      "STEP 2",
      "STANDINGS",
      "STATS",
      "QUIT"]),
    ("03_func_init_add", "functional",
     "Roster construction, duplicate detection and state projection",
     ["INIT 300",
      "ADD_CAR zeta 150 25 4 0",
      "ADD_CAR alpha 140 20 0 1",
      "ADD_CAR zeta 100 0 0 2",
      "STATE zeta",
      "STANDINGS",
      "ADD_CAR beta 130 10 2 2",
      "STANDINGS",
      "STATS",
      "QUIT"]),
    ("04_func_step_finish", "functional",
     "Finish detection, position clamping and tick accounting",
     ["INIT 100",
      "ADD_CAR bolt 60 0 0 0",
      "ADD_CAR dash 40 0 0 1",
      "STEP 1",
      "STATE bolt",
      "STEP 1",
      "STATE bolt",
      "STEP 1",
      "STATE bolt",
      "STATE dash",
      "STANDINGS",
      "STATS",
      "QUIT"]),
    ("05_func_traffic_crash", "functional",
     "Traffic density thresholds, crash status and lane filtering",
     ["INIT 800",
      "ADD_CAR red 100 0 0 1",
      "ADD_CAR blue 100 0 0 1",
      "ADD_CAR green 100 0 0 2",
      "TRAFFIC 1 1",
      "STATE red",
      "TRAFFIC 1 2",
      "STATE red",
      "STATE blue",
      "STATE green",
      "TRAFFIC 2 9",
      "STATE green",
      "STANDINGS",
      "STATS",
      "QUIT"]),
    ("06_func_boost_nos", "functional",
     "Nitro stock consumption and per-tick boost arithmetic",
     ["INIT 900",
      "ADD_CAR nitro 100 50 2 0",
      "ADD_CAR plain 100 0 0 1",
      "STEP 1",
      "STATE nitro",
      "STATE plain",
      "BOOST nitro 3",
      "STATE nitro",
      "STEP 2",
      "STATE nitro",
      "STATS",
      "QUIT"]),
    ("07_func_standings_order", "functional",
     "Multi-key standings: finish ticks, position and id tie-breaks",
     ["INIT 60",
      "ADD_CAR b_car 30 0 0 0",
      "ADD_CAR a_car 30 0 0 1",
      "ADD_CAR c_car 25 5 1 2",
      "STEP 1",
      "STANDINGS",
      "STEP 1",
      "STANDINGS",
      "STATS",
      "QUIT"]),
    ("08_func_undo_basic", "functional",
     "Undo stack after step, add car and exhausted history",
     ["INIT 200",
      "ADD_CAR solo 50 0 0 0",
      "STEP 2",
      "STATE solo",
      "UNDO",
      "STATE solo",
      "STANDINGS",
      "UNDO",
      "STATE solo",
      "UNDO",
      "STATE solo",
      "STATS",
      "QUIT"]),
    ("09_func_undo_chain", "functional",
     "Chained undo of traffic, step and boost transitions",
     ["INIT 400",
      "ADD_CAR x 80 10 1 0",
      "BOOST x 2",
      "STEP 1",
      "TRAFFIC 0 1",
      "STATE x",
      "UNDO",
      "STATE x",
      "UNDO",
      "STATE x",
      "UNDO",
      "STATE x",
      "UNDO",
      "STATE x",
      "UNDO",
      "QUIT"]),
    ("10_func_cross_state", "functional",
     "Cross-command state interaction with crash and undo",
     ["INIT 250",
      "ADD_CAR racer1 45 15 3 0",
      "ADD_CAR racer2 50 0 0 1",
      "ADD_CAR racer3 40 20 2 2",
      "STEP 2",
      "TRAFFIC 2 2",
      "BOOST racer1 1",
      "STEP 2",
      "STANDINGS",
      "STATS",
      "STATE racer3",
      "UNDO",
      "STATE racer3",
      "STANDINGS",
      "STEP 4",
      "STANDINGS",
      "STATS",
      "QUIT"]),
    ("11_edge_empty", "boundary",
     "Empty and whitespace-only stdin yields no output",
     ["", "   ", "\t", "", "  \t  "]),
    ("12_edge_thresholds", "boundary",
     "Exact inclusive range boundaries for every numeric argument",
     ["INIT 1",
      "ADD_CAR low 1 0 0 0",
      "ADD_CAR high 999 999 999 2",
      "STATE low",
      "STEP 1",
      "STATE low",
      "STATE high",
      "INIT 100000",
      "ADD_CAR edge 999 999 999 2",
      "STEP 1000",
      "STATE edge",
      "STATS",
      "QUIT"]),
    ("13_edge_zero_neg_extremes", "boundary",
     "Zero and negative extremes rejected on every field",
     ["INIT 0",
      "INIT -5",
      "INIT 100",
      "ADD_CAR zero 0 0 0 0",
      "ADD_CAR neg -1 0 0 0",
      "ADD_CAR n1 10 -1 0 0",
      "ADD_CAR n2 10 0 -1 0",
      "ADD_CAR n3 10 0 0 -1",
      "ADD_CAR n4 10 0 0 3",
      "ADD_CAR ok 1 0 0 0",
      "STEP 0",
      "STEP -1",
      "TRAFFIC 0 0",
      "BOOST ok 0",
      "TRAFFIC 3 1",
      "STATE ok",
      "STATS",
      "QUIT"]),
    ("14_edge_single_and_ties", "boundary",
     "Single-car race plus three-way position ties",
     ["INIT 20",
      "ADD_CAR only 10 0 0 0",
      "STEP 3",
      "STATE only",
      "STANDINGS",
      "STATS",
      "INIT 100",
      "ADD_CAR t3 25 0 0 0",
      "ADD_CAR t1 25 0 0 1",
      "ADD_CAR t2 25 0 0 2",
      "STEP 2",
      "STANDINGS",
      "STATS",
      "QUIT"]),
    ("15_cf_early_exits", "control_flow",
     "QUIT exits immediately and EOF terminates cleanly",
     ["INIT 1",
      "QUIT",
      "ADD_CAR ghost 10 0 0 0",
      "STEP 1"]),
    ("16_cf_loop_continue_break", "control_flow",
     "Tick loop skips finished and crashed cars via continue",
     ["INIT 30",
      "ADD_CAR fast 30 0 0 0",
      "ADD_CAR slow 7 0 0 1",
      "ADD_CAR mid 5 3 2 0",
      "STEP 2",
      "TRAFFIC 0 3",
      "STEP 10",
      "STANDINGS",
      "STATE fast",
      "STATE slow",
      "STEP 5",
      "STATS",
      "QUIT"]),
    ("17_err_syntax_args", "error_handling",
     "Syntax, arity and unknown-command failures",
     ["INIT",
      "INIT abc",
      "INIT 1 2",
      "ADD_CAR",
      "ADD_CAR a",
      "ADD_CAR a 1 2 3",
      "ADD_CAR a 1 2 3 4 5",
      "STEP",
      "STEP x",
      "TRAFFIC 1",
      "STANDINGS 1",
      "STATE",
      "BOOST",
      "FOO",
      "UNDO",
      "STATS extra",
      "INIT 100",
      "ADD_CAR ok 10 0 0 0",
      "STATE ok extra",
      "QUIT"]),
    ("18_err_domain_recovery", "error_handling",
     "Domain errors followed by valid recovery commands",
     ["INIT 500",
      "STATE nope",
      "ADD_CAR ghost 10 0 0 0",
      "BOOST ghost 99",
      "STATE ghost",
      "TRAFFIC 5 2",
      "STEP -1",
      "STEP 1",
      "ADD_CAR ghost 20 0 0 1",
      "BOOST phantom 1",
      "UNDO",
      "STATE ghost",
      "UNDO",
      "STATE ghost",
      "STANDINGS",
      "QUIT"]),
    ("19_stress_scale", "stress",
     "Large deterministic 700-command mixed workload",
     stress_scale()),
    ("20_stress_adversarial_churn", "stress",
     "Adversarial churn with interleaved add, undo and query",
     stress_churn()),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for cid, tag, desc, lines in CASES:
        text = "\n".join(lines)
        if text:
            text += "\n"
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    target = os.path.join(ROOT, "tests", "manifest.json")
    with open(target, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    main()
