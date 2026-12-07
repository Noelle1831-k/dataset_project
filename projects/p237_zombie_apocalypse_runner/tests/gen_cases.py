"""Deterministic semantic-preservation case generator for the runner CLI."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
CHARS = ("RUNNER", "SNIPER", "TANK", "SCOUT")
ACTIONS = ("ATTACK", "EVADE", "SCAVENGE", "REST")
CASES = []


def emit(case_id, tag, lines, description):
    """Write one .in file and append its manifest entry."""
    os.makedirs(CASE_DIR, exist_ok=True)
    body = "\n".join(lines)
    if body:
        body = body + "\n"
    with open(os.path.join(CASE_DIR, case_id + ".in"), "w", encoding="utf-8") as fh:
        fh.write(body)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_basic():
    return [
        "INIT runner RUNNER 5",
        "INIT sniper SNIPER 5",
        "ACT runner SCAVENGE",
        "ACT sniper ATTACK",
        "STATE runner",
        "STATS",
        "RANK 2",
    ]


def smoke_workflow():
    return [
        "INIT a RUNNER 0",
        "INIT b TANK 0",
        "MOVE a 3",
        "STEP",
        "MOVE b 2",
        "ACT a ATTACK",
        "STEP",
        "QUERY 3 0",
        "UNDO",
        "STATE a",
        "STATS",
    ]


def func_init_state():
    lines = []
    for idx, char in enumerate(CHARS):
        lines.append("INIT c%d %s %d" % (idx, char, idx * 3))
        lines.append("STATE c%d" % idx)
    lines += ["QUERY 9 0", "RANK 4", "STATS"]
    return lines


def func_move_supply():
    return [
        "INIT r RUNNER 0",
        "INIT t TANK 0",
        "MOVE r 3",
        "MOVE t 3",
        "MOVE r 3",
        "MOVE t 2",
        "STATE r",
        "STATE t",
        "QUERY 3 0",
        "QUERY 2 0",
        "STATS",
    ]


def func_attack():
    lines = ["INIT sniper SNIPER 1"]
    for _ in range(6):
        lines.append("ACT sniper SCAVENGE")
    lines += ["ACT sniper ATTACK", "STATE sniper",
              "INIT tank TANK 23", "ACT tank ATTACK", "STATE tank",
              "QUERY 1 0", "STATS"]
    return lines


def func_evade_scavenge():
    return [
        "INIT run RUNNER 7",
        "INIT scout SCOUT 7",
        "ACT run EVADE",
        "ACT scout SCAVENGE",
        "ACT scout SCAVENGE",
        "ACT run REST",
        "ACT run REST",
        "STATE run",
        "STATE scout",
        "QUERY 7 0",
        "RANK 2",
    ]


def func_step_threat():
    lines = ["INIT s SNIPER 22"]
    for _ in range(10):
        lines.append("STEP")
    lines += ["STATE s", "STATS"]
    for _ in range(6):
        lines.append("STEP")
    lines += ["STATE s", "RANK 3", "STATS"]
    return lines


def func_undo_chain():
    return [
        "INIT a RUNNER 4",
        "INIT b SCOUT 4",
        "MOVE a 6",
        "ACT a SCAVENGE",
        "ACT b ATTACK",
        "STEP",
        "STATS",
        "UNDO",
        "STATS",
        "STATE a",
        "UNDO",
        "UNDO",
        "STATE b",
        "STATS",
    ]


def func_extract():
    return [
        "INIT e1 RUNNER 2",
        "INIT e2 SNIPER 2",
        "ACT e1 SCAVENGE",
        "ACT e2 ATTACK",
        "STATS",
        "EXTRACT e1",
        "STATS",
        "INIT e1 TANK 2",
        "STATE e1",
        "QUERY 2 0",
        "RANK 5",
        "STATS",
    ]


def func_query_filter():
    return [
        "INIT a RUNNER 9",
        "INIT b SNIPER 9",
        "INIT c TANK 9",
        "INIT d SCOUT 9",
        "ACT a SCAVENGE",
        "ACT a SCAVENGE",
        "ACT b ATTACK",
        "ACT c EVADE",
        "ACT d SCAVENGE",
        "QUERY 9 0",
        "QUERY 9 1",
        "QUERY 9 3",
        "QUERY 9 40",
        "QUERY 8 0",
        "STATE d",
    ]


def func_rank_tiebreak():
    return [
        "INIT t1 TANK 6",
        "INIT t2 TANK 6",
        "INIT t3 TANK 6",
        "ACT t1 EVADE",
        "ACT t2 EVADE",
        "ACT t3 EVADE",
        "RANK 3",
        "RANK 2",
        "RANK 1",
        "INIT t4 TANK 6",
        "ACT t4 EVADE",
        "RANK 10",
        "STATS",
    ]


def edge_empty():
    return ["   ", "\t", ""]


def edge_thresholds():
    return [
        "INIT t TANK 0",
        "MOVE t 1",
        "MOVE t 2",
        "MOVE t 0",
        "MOVE t 1",
        "MOVE t 0",
        "MOVE t 1",
        "MOVE t 0",
        "MOVE t 1",
        "RANK 1",
        "QUERY 0 0",
        "INIT r RUNNER 23",
        "MOVE r 22",
        "MOVE r 20",
        "MOVE r 17",
        "QUERY 17 0",
        "STATS",
    ]


def edge_extremes():
    return [
        "INIT z0 RUNNER 0",
        "INIT z23 SCOUT 23",
        "MOVE z0 23",
        "MOVE z23 24",
        "QUERY 0 -5",
        "QUERY 23 0",
        "RANK 999",
        "RANK 0",
        "STATE z0",
        "STATS",
    ]


def edge_single_and_ties():
    return [
        "INIT solo RUNNER 0",
        "STATE solo",
        "QUERY 0 0",
        "QUERY 0 1",
        "RANK 1",
        "RANK 5",
        "STATS",
        "INIT a TANK 1",
        "INIT b TANK 1",
        "INIT c TANK 1",
        "RANK 3",
        "STATS",
    ]


def cf_early_exits():
    return [
        "STATS extra",
        "INIT q RUNNER 2",
        "STATE q",
        "NOPE",
        "QUIT",
        "STEP",
        "STATS",
    ]


def cf_loop_control():
    lines = []
    for i in range(5):
        lines.append("INIT m%d %s %d" % (i, CHARS[i % 4], i))
    for _ in range(8):
        lines.append("STEP")
    lines += ["STATE m0", "STATE m2", "RANK 5", "STATS"]
    for _ in range(12):
        lines.append("STEP")
    lines += ["STATS", "RANK 5", "MOVE m0 4", "STATE m0", "STEP", "STATS"]
    return lines


def err_syntax_args():
    return [
        "INIT",
        "INIT a",
        "INIT a RUNNER",
        "INIT a RUNNER 1 extra",
        "INIT 1a RUNNER x",
        "MOVE a",
        "STATE",
        "QUERY 0",
        "QUERY x 0",
        "QUERY 0 abc",
        "RANK",
        "RANK abc",
        "ACT a",
        "EXTRACT",
        "STATS 1",
        "ZZZ",
        "ACT a JUMP",
        "INIT good TANK 0",
        "STATE good",
    ]


def err_domain_recovery():
    lines = ["UNDO", "INIT a RUNNER 0", "INIT a TANK 1", "STATE ghost",
             "INIT b ZOMBIE 0", "MOVE a 24", "MOVE a 20", "ACT a ATTACK",
             "INIT c SNIPER 23"]
    for _ in range(20):
        lines.append("STEP")
    lines += ["MOVE c 22", "STATE c", "INIT d SCOUT 5",
              "ACT d SCAVENGE", "STATS", "RANK 2", "MOVE d 7"]
    return lines


def stress_scale():
    rnd = random.Random(2026)
    lines = []
    pool = []
    for i in range(8):
        sid = "s%02d" % i
        lines.append("INIT %s %s %d" % (sid, CHARS[i % 4], i % 24))
        pool.append(sid)
    for i in range(592):
        k = i % 11
        if k == 0 and len(pool) < 40:
            sid = "x%03d" % i
            lines.append("INIT %s %s %d" % (sid, CHARS[i % 4], (i * 7) % 24))
            pool.append(sid)
        elif k in (1, 2):
            lines.append("MOVE %s %d" % (rnd.choice(pool), rnd.randrange(24)))
        elif k in (3, 4):
            lines.append("ACT %s %s" % (rnd.choice(pool), rnd.choice(ACTIONS)))
        elif k == 5:
            lines.append("STEP")
        elif k == 6:
            lines.append("STATE %s" % rnd.choice(pool))
        elif k == 7:
            lines.append("QUERY %d %d" % (rnd.randrange(24), rnd.randrange(0, 80)))
        elif k == 8:
            lines.append("RANK %d" % rnd.randrange(1, 8))
        elif k == 9:
            lines.append("STATS")
        else:
            if rnd.randrange(3) == 0:
                lines.append("UNDO")
            else:
                lines.append("MOVE %s %d" % (rnd.choice(pool), rnd.randrange(24)))
    lines.append("STATS")
    return lines


def stress_churn():
    rnd = random.Random(2026)
    lines = []
    pool = []
    serial = 0
    for i in range(360):
        k = i % 9
        if k in (0, 1):
            sid = "z%03d" % serial
            serial += 1
            lines.append("INIT %s %s %d" % (sid, CHARS[serial % 4], (serial * 5) % 24))
            pool.append(sid)
        elif k == 2:
            lines.append("ACT %s %s" % (rnd.choice(pool), rnd.choice(ACTIONS)))
        elif k == 3:
            lines.append("MOVE %s %d" % (rnd.choice(pool), (serial * 3) % 24))
        elif k == 4:
            lines.append("STEP")
        elif k == 5:
            lines.append("EXTRACT %s" % rnd.choice(pool))
        elif k == 6:
            lines.append("UNDO")
        elif k == 7:
            lines.append("QUERY %d %d" % (rnd.randrange(24), rnd.randrange(0, 40)))
        else:
            lines.append("RANK %d" % rnd.randrange(1, 6))
    lines.append("STATS")
    return lines


def cap_pressure():
    lines = []
    for i in range(64):
        lines.append("INIT c%02d TANK 0" % i)
    lines += ["INIT c64 SCOUT 0", "STATS"]
    for _ in range(40):
        lines.append("STEP")
    for _ in range(33):
        lines.append("UNDO")
    lines += ["STATS", "QUERY 0 0", "RANK 4"]
    return lines


emit("01_smoke_basic", "smoke", smoke_basic(), "basic init, act, state and rank")
emit("02_smoke_workflow", "smoke", smoke_workflow(), "move, step, query and undo workflow")
emit("03_func_init_state", "functional", func_init_state(), "all character templates init and state")
emit("04_func_move_supply", "functional", func_move_supply(), "movement cost and supply yield")
emit("05_func_act_attack", "functional", func_attack(), "attack win and loss branches")
emit("06_func_act_evade_scavenge", "functional", func_evade_scavenge(), "evade bonus and scout salvage")
emit("07_func_step_threat", "functional", func_step_threat(), "tick threat growth and deaths")
emit("08_func_undo_chain", "functional", func_undo_chain(), "stacked undo restores every field")
emit("09_func_extract", "functional", func_extract(), "extract banking and id reuse")
emit("10_func_query_filter", "functional", func_query_filter(), "zone filter and score threshold")
emit("11_func_rank_tiebreak", "functional", func_rank_tiebreak(), "rank tie breaking and k clamp")
emit("12_edge_empty", "boundary", edge_empty(), "whitespace only stdin")
emit("13_edge_thresholds", "boundary", edge_thresholds(), "stamina cost exact boundaries")
emit("14_edge_zero_neg_extremes", "boundary", edge_extremes(), "zone extremes and negative filters")
emit("15_edge_single_and_ties", "boundary", edge_single_and_ties(), "single survivor and full ties")
emit("16_cf_early_exits", "control_flow", cf_early_exits(), "quit short circuit and arity guards")
emit("17_cf_loop_control", "control_flow", cf_loop_control(), "step loop skips downed runners")
emit("18_err_syntax_args", "error_handling", err_syntax_args(), "syntax and arity errors then recovery")
emit("19_err_domain_recovery", "error_handling", err_domain_recovery(), "domain errors followed by valid work")
emit("20_stress_scale", "stress", stress_scale(), "600 mixed deterministic commands")
emit("21_stress_adversarial_churn", "stress", stress_churn(), "interleaved add extract undo churn")
emit("22_edge_cap_pressure", "boundary", cap_pressure(), "survivor capacity and undo depth limits")

manifest = {
    "schema_version": "2.0",
    "task_id": "p237_zombie_apocalypse_runner",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as fh:
    json.dump(manifest, fh, indent=2)
    fh.write("\n")
print("cases", len(CASES))
