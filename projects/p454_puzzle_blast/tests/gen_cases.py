"""Generate 20 deterministic proposal-preserving cases for Puzzle Blast."""

import json
import random
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "py" / "src"))

from store import create_game, snapshot
from mutations import apply_move
from history import record, undo
from ranking import candidate_swaps

RNG = random.Random(2026)
CASES = []


def add(case_id, tag, commands, description):
    text = "\n".join(commands)
    if text:
        text += "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "input": text,
        "description": description,
    })


def fresh(n, k, moves, target):
    return create_game(n, k, moves, target)


def valid_pair(game):
    candidates = candidate_swaps(game)
    if not candidates:
        return None
    candidates.sort(key=lambda item: (-item[0], item[1], item[2], item[3], item[4]))
    top = candidates[:3]
    chosen = top[RNG.randrange(len(top))]
    return chosen[1], chosen[2], chosen[3], chosen[4]


def no_match_pair(game):
    n = game["n"]
    candidates = {(r1, c1, r2, c2) for _, r1, c1, r2, c2 in candidate_swaps(game)}
    for row in range(n):
        for col in range(n):
            if col + 1 < n and (row, col, row, col + 1) not in candidates:
                return row, col, row, col + 1
            if row + 1 < n and (row, col, row + 1, col) not in candidates:
                return row, col, row + 1, col
    return 0, 0, 0, 1


def sim_move(cmds, game, pair=None):
    if pair is None:
        pair = valid_pair(game)
    if pair is None:
        return False
    cmds.append("MOVE {} {} {} {}".format(*pair))
    saved = snapshot(game)
    status, info = apply_move(game, *pair)
    if status == "OK":
        record(game, saved)
        return info
    return False


def sim_undo(cmds, game):
    cmds.append("UNDO")
    return undo(game)


def make_cases():
    g = fresh(5, 4, 20, 500)
    cmds = ["INIT 5 4 20 500", "STATE", "QUERY COUNT 1"]
    sim_move(cmds, g)
    cmds += ["STATE", "QUERY ROW 0", "STATS", "BEST 2", "QUIT"]
    add("01_smoke_basic", "smoke", cmds, "Initialize, inspect, move once and summarize.")

    g = fresh(5, 5, 20, 500)
    cmds = ["INIT 5 5 20 500", "STATE"]
    sim_move(cmds, g)
    sim_move(cmds, g)
    sim_undo(cmds, g)
    cmds += ["STATE", "BEST 3", "QUERY CELL 2 2", "STATS", "QUIT"]
    add("02_smoke_workflow", "smoke", cmds, "Moves, rollback, hint and statistics workflow.")

    g = fresh(4, 5, 10, 400)
    cmds = [
        "INIT 4 5 10 400", "QUERY ROW 0", "QUERY COL 3",
        "QUERY CELL 2 2", "QUERY COUNT 2", "QUERY FIND 3",
        "QUERY ROW 3", "STATS", "QUIT",
    ]
    add("03_func_queries", "functional", cmds, "Every read-only query form on one board.")

    g = fresh(6, 4, 30, 1000)
    cmds = ["INIT 6 4 30 1000", "STATE"]
    for _ in range(12):
        sim_move(cmds, g)
    cmds += ["STATS", "QUERY COL 2", "STATE", "BEST 5", "QUIT"]
    add("04_func_cascades", "functional", cmds, "Repeated legal moves exercise gravity and refill cascades.")

    g = fresh(5, 4, 20, 10)
    cmds = ["INIT 5 4 20 10", "STATE"]
    for _ in range(4):
        sim_move(cmds, g)
    cmds += ["STATE", "STATS", "UNDO", "STATE", "QUIT"]
    add("05_func_scoring_level", "functional", cmds, "Low target forces target crossing, bonus moves and level growth.")

    g = fresh(5, 4, 30, 800)
    cmds = ["INIT 5 4 30 800"]
    for _ in range(5):
        sim_move(cmds, g)
    for _ in range(3):
        sim_undo(cmds, g)
    cmds += ["STATE", "BEST 2", "QUERY ROW 1", "MOVE 0 0 0 1", "STATS", "QUIT"]
    add("06_func_undo_stack", "functional", cmds, "Nested snapshots restore board, counters and score together.")

    g = fresh(7, 5, 50, 2000)
    cmds = ["INIT 7 5 50 2000", "BEST 1", "BEST 10", "BEST 3"]
    sim_move(cmds, g)
    cmds += ["BEST 5", "STATE", "QUIT"]
    add("07_func_best_ranking", "functional", cmds, "Top-K candidate ranking with deterministic coordinate ties.")

    g = fresh(6, 6, 10, 500)
    cmds = ["INIT 6 6 10 500"]
    sim_move(cmds, g)
    cmds += ["STATS", "INIT 4 3 5 200", "STATE", "UNDO",
             "QUERY ROW 0", "STATS", "QUIT"]
    add("08_func_reinit_reset", "functional", cmds, "Reinitialization resets score and undo history.")

    g = fresh(8, 6, 20, 1200)
    cmds = ["INIT 8 6 20 1200"]
    for row in range(4):
        sim_move(cmds, g)
        cmds += ["QUERY ROW {}".format(row), "QUERY COL {}".format(7 - row),
                 "QUERY COUNT {}".format(row % 6), "STATE"]
    sim_undo(cmds, g)
    cmds += ["QUERY FIND 2", "STATS", "QUIT"]
    add("09_func_query_after_moves", "functional", cmds, "Queries track a changing board; undo re-exposes prior cells.")

    g = fresh(5, 4, 1, 500)
    cmds = ["INIT 5 4 1 500"]
    sim_move(cmds, g)
    cmds += ["STATE", "MOVE 0 0 0 1", "UNDO", "STATE", "BEST 1", "QUIT"]
    add("10_func_state_transitions", "functional", cmds, "Exhaust one move into OVER, reject play, then undo back to PLAY.")

    add("11_edge_empty", "boundary", ["", "   ", "\t", "QUIT", "STATE"],
        "Empty and whitespace-only lines produce no output.")

    g = fresh(3, 3, 1, 1)
    cmds = ["INIT 3 3 1 1", "STATE", "BEST 10"]
    sim_move(cmds, g)
    cmds += ["STATE", "INIT 9 6 200 100000", "STATE", "STATS", "BEST 1", "QUIT"]
    add("12_edge_thresholds", "boundary", cmds, "Minimum and maximum legal dimensions, colors, moves and targets.")

    g = fresh(3, 3, 5, 100)
    cmds = ["INIT 3 3 5 100", "QUERY ROW -1", "MOVE -1 0 0 0",
            "BEST 0", "BEST 11", "QUERY COUNT 0", "INIT 0 3 5 10",
            "INIT 3 3 0 10", "INIT 3 3 5 0", "INIT 4 4 5 100",
            "QUERY CELL 0 0", "STATE", "QUIT"]
    add("13_edge_zero_neg_extremes", "boundary", cmds, "Zero, negative and out-of-range numeric arguments recover cleanly.")

    g = fresh(3, 3, 10, 500)
    cmds = ["INIT 3 3 10 500", "BEST 10", "BEST 1", "STATE"]
    sim_move(cmds, g)
    cmds += ["BEST 10", "STATS", "QUERY ROW 0", "QUIT"]
    add("14_edge_single_and_ties", "boundary", cmds, "A tiny board stresses tied rankings and one surviving path.")

    g = fresh(4, 4, 8, 300)
    cmds = ["INIT 4 4 8 300", "STATE", "STATE extra", "BEST 2 extra",
            "QUIT", "STATE", "MOVE 0 0 0 1", "STATS"]
    add("15_cf_early_exits", "control_flow", cmds, "QUIT stops the stream immediately; trailing commands are ignored.")

    g = fresh(5, 4, 18, 600)
    cmds = ["INIT 5 4 18 600"]
    for i in range(12):
        pair = no_match_pair(g)
        cmds.append("MOVE {} {} {} {}".format(*pair))
        if i % 2 == 0:
            sim_undo(cmds, g)
        sim_move(cmds, g)
        if i % 3 == 0:
            cmds += ["STATE", "QUERY COUNT {}".format(i % 4)]
    cmds += ["UNDO", "BEST 3", "QUIT"]
    add("16_cf_loop_recovery", "control_flow", cmds, "Alternating rejected and accepted swaps with rollback and guards.")

    cmds = ["INIT 5", "INIT 5 4 x 100", "INIT 5 4 0 100",
            "MOVE 1 2 3", "QUERY", "QUERY ROW x", "BEST x",
            "STATS extra", "UNDO extra", "NOPE 1", "INIT 4 4 8 300",
            "STATE", "BEST 2", "QUIT"]
    add("17_err_syntax_args", "error_handling", cmds, "Malformed verbs and argument counts are followed by valid recovery.")

    g = fresh(5, 4, 8, 500)
    cmds = ["INIT 5 4 8 500", "MOVE 0 0 0 0", "MOVE 9 9 0 0",
            "MOVE 0 0 0 1", "QUERY ROW 9", "QUERY COUNT 9",
            "UNDO", "STATE"]
    sim_move(cmds, g)
    cmds += ["QUERY CELL 1 1", "UNDO", "STATE", "QUIT"]
    add("18_err_domain_recovery", "error_handling", cmds, "Bad cells, bad colors, no-match and empty undo then recovery.")

    cmds = []
    for epoch in range(4):
        g = fresh(8, 6, 200, 100000)
        cmds.append("INIT 8 6 200 100000")
        for step in range(100):
            sim_move(cmds, g)
            if step % 5 == 0:
                cmds.append("STATE")
            if step % 10 == 0:
                cmds.append("QUERY ROW {}".format(step % 8))
            if step % 20 == 0:
                cmds.append("STATS")
            if step % 25 == 0:
                cmds.append("BEST 3")
    cmds.append("QUIT")
    add("19_stress_scale", "stress", cmds, "Four large-board epochs with hundreds of moves, scans and reports.")

    cmds = []
    for cycle in range(50):
        g = fresh(6, 5, 20, 1000)
        cmds.append("INIT 6 5 20 1000")
        sim_move(cmds, g)
        cmds.append("QUERY ROW {}".format(cycle % 6))
        sim_move(cmds, g)
        sim_undo(cmds, g)
        cmds.append("QUERY COUNT {}".format(cycle % 5))
        cmds.append("MOVE {} {} {} {}".format(*no_match_pair(g)))
        cmds.append("STATE")
        cmds.append("BEST 5")
        sim_undo(cmds, g)
        cmds.append("STATS")
        cmds.append("QUERY FIND {}".format(cycle % 5))
    cmds.append("QUIT")
    add("20_stress_adversarial_churn", "stress", cmds, "Fifty reinitializations interleave moves, rejected swaps, undos and queries.")


def write_cases():
    tests = ROOT / "tests"
    cases = tests / "cases"
    cases.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for item in CASES:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        (cases / in_name).write_text(item["input"], encoding="utf-8")
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p454_puzzle_blast",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (tests / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    make_cases()
    write_cases()
