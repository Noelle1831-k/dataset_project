"""Deterministic generator for the 20-24 case semantic-preservation suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"

BASIC = """INIT 4 64
ADD 1 alpha 0 4000
ADD 2 beta 1 6000
ADD 3 gamma 2 5000
STATE 1
QUERY ALL 0 10000
STATS
QUIT
"""

WORKFLOW = """INIT 3 32
ADD 10 scout 0 5200
MOVE 10 1 -200 12
EVAL 10
MOVE 10 1 0 5
DEL 10
UNDO 1
STATE 10
STATS
QUIT
"""

FUNC_ADD_QUERY = """INIT 4 128
ADD 5 rook 1 3000
ADD 6 bishop 2 7000
ADD 7 knight 0 7000
QUERY 2 0 10000
QUERY 0 0 10000
QUERY ALL 6500 7000
STATS
QUIT
"""

FUNC_MOVE_WIN = """INIT 4 64
ADD 1 north 0 4800
MOVE 1 1 300 4
MOVE 1 1 500 4
MOVE 1 2 0 1
MOVE 1 3 -9000 2
EVAL 1
STATE 1
QUIT
"""

FUNC_EVAL_SCORE = """INIT 4 64
ADD 1 a 0 0
ADD 2 b 1 10000
EVAL 1
EVAL 2
MOVE 2 2 0 1000
MOVE 2 2 0 1000
EVAL 2
STATE 2
STATS
QUIT
"""

FUNC_STATE_STATS = """INIT 2 64
ADD 1 p 0 1000
ADD 2 q 1 2000
ADD 3 r 0 9000
MOVE 1 1 100 10
MOVE 3 0 0 90
STATE 3
STATS
STATS
QUIT
"""

FUNC_UNDO_MOVE = """INIT 4 64
ADD 1 u 0 6000
MOVE 1 1 0 10
MOVE 1 1 0 10
MOVE 1 2 -5000 7
UNDO 2
STATE 1
UNDO 5
STATE 1
STATS
QUIT
"""

FUNC_UNDO_ADD_DEL = """INIT 4 64
ADD 4 x 1 2222
ADD 5 y 2 3333
DEL 4
UNDO 2
QUERY ALL 0 10000
DEL 5
UNDO 1
UNDO 1
STATS
QUIT
"""

FUNC_QUERY_FILTER = """INIT 4 128
ADD 1 s1 0 100
ADD 2 s2 1 2500
ADD 3 s3 2 2500
ADD 4 s4 3 9999
QUERY ALL 2500 2500
QUERY 3 0 10000
QUERY ALL 9999 100
QUERY ALL 0 99
QUERY ALL -1 50
STATS
QUIT
"""

FUNC_TIE_ORDER = """INIT 4 128
ADD 9 tie 0 5000
ADD 3 tie 1 5000
ADD 7 tie 2 5000
ADD 1 tie 3 5000
QUERY ALL 0 10000
STATS
QUERY 0 5000 5000
QUIT
"""

EDGE_EMPTY = "\n   \n\t\n \n"

EDGE_THRESHOLDS = """INIT 4 64
ADD 1 t1 0 4999
ADD 2 t2 0 5000
ADD 3 t3 1 5000
MOVE 1 1 0 0
MOVE 2 1 0 0
MOVE 3 1 0 0
MOVE 3 0 0 0
EVAL 1
EVAL 2
STATE 3
QUERY ALL 4999 5000
STATS
QUIT
"""

EDGE_ZERO_NEG = """INIT 2 64
ADD 1 z 0 0
ADD 2 n 1 10000
MOVE 1 1 -10000 0
MOVE 2 0 10000 0
MOVE 2 1 -10000 3
EVAL 1
EVAL 2
STATS
QUIT
"""

EDGE_SINGLE_TIES = """INIT 1 8
ADD 1 only 0 4321
EVAL 1
STATE 1
STATS
MOVE 1 1 -1 2
STATS
QUERY 0 0 10000
QUIT
"""

CF_EARLY_EXITS = """INIT 4 16
ADD 1 e 0 1000
BOGUS 1 2 3
QUIT
ADD 2 late 1 2000
STATS
"""

CF_LOOP_CONTINUE = """INIT 4 16

ADD 1 a 0 1000
ADD 1 dup 1 2000
ADD 2 b 1 2000
MOVE 2 2 400 3

MOVE 9 0 0 0
MOVE 2 2 200 4
ADD 3 c 0 6000
MOVE 3 1 0 5
EVAL 3
QUERY ALL 0 10000
QUIT
"""

ERR_SYNTAX = """INIT 4 16
INIT
INIT 4
INIT four 16
ADD
ADD 1
ADD 1 name
ADD 1 name 0
ADD x name 0 100
ADD -2 name 0 100
ADD 1 bad_name! 0 100
ADD 1 ok 0 100
ADD 1 ok 4 100
MOVE 1 0 0
MOVE 1 0 x 1
STATS extra
QUERY ALL 0
DEL
EVAL
QUIT
"""

ERR_DOMAIN_RECOVERY = """INIT 2 3
ADD 1 a 0 4000
ADD 1 b 1 4000
ADD 2 c 0 10000
ADD 3 d 1 10001
ADD 4 e 2 100
ADD 5 f 1 -1
ADD 6 g 1 200
ADD 7 h 0 300
MOVE 6 1 0 1
MOVE 7 0 0 1
MOVE 6 5 0 1
DEL 99
UNDO 0
UNDO 65
UNDO 2
STATE 1
EVAL 1
STATS
QUIT
"""

REINIT = """INIT 2 8
ADD 1 a 0 1000
ADD 2 b 1 2000
STATS
INIT 6 32
QUERY ALL 0 10000
STATS
ADD 3 c 5 3000
STATE 3
QUIT
"""

CAPACITY = """INIT 4 3
ADD 1 a 0 100
ADD 2 b 1 200
ADD 3 c 2 300
ADD 4 d 3 400
DEL 2
UNDO 1
UNDO 1
ADD 5 e 1 500
ADD 6 f 1 600
QUERY ALL 0 10000
STATS
QUIT
"""


def stress_scale(rng):
    lines = ["INIT 4 512"]
    ids = []
    next_id = 1
    lanes = [0, 1, 2, 3]
    for _ in range(560):
        pick = rng.randrange(10)
        if pick < 4 and next_id <= 70:
            lines.append("ADD %d st%d %d %d" % (next_id, next_id, rng.choice(lanes), rng.randrange(0, 10001)))
            ids.append(next_id)
            next_id += 1
        elif pick < 7 and ids:
            sid = rng.choice(ids)
            delta = rng.randrange(-3000, 3001)
            lines.append("MOVE %d %d %d %d" % (sid, rng.choice(lanes), delta, rng.randrange(0, 41)))
        elif pick < 8 and ids:
            lines.append("DEL %d" % rng.choice(ids))
        elif pick < 9:
            lines.append("UNDO %d" % rng.randrange(1, 4))
        else:
            if ids:
                lines.append("EVAL %d" % rng.choice(ids))
            else:
                lines.append("STATS")
    lines.append("QUERY ALL 0 10000")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def stress_churn(rng):
    lines = ["INIT 3 256"]
    ids = []
    next_id = 1
    for _ in range(430):
        pick = rng.randrange(12)
        if pick < 5 and next_id <= 60:
            lines.append("ADD %d ch%d %d %d" % (next_id, next_id, rng.randrange(0, 3), rng.randrange(1000, 9000)))
            ids.append(next_id)
            next_id += 1
        elif pick < 9 and ids:
            sid = rng.choice(ids)
            lines.append("MOVE %d %d %d %d" % (sid, rng.randrange(0, 3), rng.randrange(-2000, 2001), rng.randrange(0, 25)))
            if sid in ids and rng.randrange(4) == 0:
                lines.append("UNDO 1")
            if rng.randrange(6) == 0:
                lines.append("QUERY %d 0 10000" % rng.randrange(0, 3))
        elif pick < 10 and ids:
            sid = rng.choice(ids)
            lines.append("DEL %d" % sid)
            ids.remove(sid)
            if rng.randrange(3) == 0:
                lines.append("UNDO 1")
                ids.append(sid)
        elif pick < 11:
            lines.append("STATE %d" % rng.choice(ids) if ids else "STATS")
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("UNDO 8")
    lines.append("QUERY ALL 0 10000")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def case_list():
    rng = random.Random(2026)
    cases = [
        ("01_smoke_basic", "smoke", BASIC, "INIT, ADD, STATE, QUERY, STATS happy path"),
        ("02_smoke_workflow", "smoke", WORKFLOW, "full ADD/MOVE/EVAL/DEL/UNDO cycle"),
        ("03_func_add_query", "functional", FUNC_ADD_QUERY, "lane and power band queries"),
        ("04_func_move_win", "functional", FUNC_MOVE_WIN, "win detection, clamping and same-lane loss"),
        ("05_func_eval_score", "functional", FUNC_EVAL_SCORE, "score and winrate over games/turns"),
        ("06_func_state_stats", "functional", FUNC_STATE_STATS, "STATE plus repeated STATS aggregates"),
        ("07_func_undo_move", "functional", FUNC_UNDO_MOVE, "undo of stacked MOVE actions"),
        ("08_func_undo_add_del", "functional", FUNC_UNDO_ADD_DEL, "undo of ADD and DEL inverses"),
        ("09_func_query_filter", "functional", FUNC_QUERY_FILTER, "inclusive range filters and rejects"),
        ("10_func_tie_order", "functional", FUNC_TIE_ORDER, "power tie-break order and median"),
        ("11_edge_empty", "boundary", EDGE_EMPTY, "empty and whitespace-only stdin"),
        ("12_edge_thresholds", "boundary", EDGE_THRESHOLDS, "4999/5000 power and lane equality"),
        ("13_edge_zero_neg_extremes", "boundary", EDGE_ZERO_NEG, "zero powers and negative deltas clamped"),
        ("14_edge_single_and_ties", "boundary", EDGE_SINGLE_TIES, "single record stats and one-lane board"),
        ("15_cf_early_exits", "control_flow", CF_EARLY_EXITS, "unknown command then QUIT stops reading"),
        ("16_cf_loop_continue_break", "control_flow", CF_LOOP_CONTINUE, "blank lines and invalid lines interleaved"),
        ("17_err_syntax_args", "error_handling", ERR_SYNTAX, "arity, numeric and name validation errors"),
        ("18_err_domain_recovery", "error_handling", ERR_DOMAIN_RECOVERY, "domain errors followed by recovery"),
        ("19_stress_scale", "stress", stress_scale(rng), "560 deterministic mixed commands"),
        ("20_stress_adversarial_churn", "stress", stress_churn(rng), "interleaved add/move/del/undo/query"),
        ("21_func_reinit_reset", "functional", REINIT, "INIT resets state, history and lanes"),
        ("22_edge_capacity", "functional", CAPACITY, "capacity limit with delete/undo cycles"),
    ]
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, body, description in case_list():
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        (CASES / in_name).write_text(body, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p174_board_game_strategy_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
