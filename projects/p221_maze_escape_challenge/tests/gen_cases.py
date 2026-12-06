"""Deterministic 20-case corpus for the maze engine."""

import json
import os
import random
import sys
from collections import deque

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "py", "src"))
from store import DELTAS, Maze  # noqa: E402

CASES_DIR = os.path.join(ROOT, "tests", "cases")
OPPOSITE = {"N": "S", "S": "N", "E": "W", "W": "E"}


def shortest_path(level):
    maze = Maze(level)
    queue = deque([maze.start])
    parent = {maze.start: None}
    while queue:
        row, col = queue.popleft()
        if (row, col) == maze.exit:
            break
        for name in ("N", "E", "S", "W"):
            dr, dc = DELTAS[name]
            nxt = (row + dr, col + dc)
            if nxt in parent or maze.grid[nxt[0]][nxt[1]] == "#":
                continue
            parent[nxt] = ((row, col), name)
            queue.append(nxt)
    path = []
    cell = maze.exit
    while parent[cell] is not None:
        prev, name = parent[cell]
        path.append(name)
        cell = prev
    path.reverse()
    return path


PATHS = {level: shortest_path(level) for level in range(1, 6)}


def run_level(level, prefix_ticks=0):
    lines = ["INIT %d" % level]
    path = PATHS[level]
    if prefix_ticks > 0:
        blocked = "N" if level != 3 else "E"
        for _ in range(prefix_ticks):
            lines.append("MOVE %s" % blocked)
            lines.append("UNDO")
    for direction in path:
        lines.append("MOVE %s" % direction)
    return lines


def tied_runs(level=1, count=3):
    lines = []
    for _ in range(count):
        lines.extend(run_level(level))
    return lines


def make_case(case_id, tag, body, description):
    name = case_id
    if not isinstance(body, str):
        body = "\n".join(body) + "\n"
    with open(os.path.join(CASES_DIR, name + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    return {
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_cases():
    cases = []
    cases.append(make_case(
        "01_smoke_basic", "smoke",
        ["STATE", "INIT 1", "STATE", "MAP 0 0 2 2", "MOVE N", "QUIT"],
        "Idle inspection, level initialization, local map scan, and a wall bump."))
    workflow = ["INIT 1", "STATE"]
    workflow.extend("MOVE " + direction for direction in PATHS[1])
    workflow.extend(["STATE", "RANK 3", "STATS", "QUIT"])
    cases.append(make_case(
        "02_smoke_workflow", "smoke", workflow,
        "Complete the first level and inspect the resulting ranking and stats."))

    cases.append(make_case(
        "03_func_init_state", "functional",
        ["INIT 5", "STATE", "MAP 0 0 0 0", "MAP 9 9 9 9", "INIT 2", "STATE", "QUIT"],
        "Initialize distant levels and inspect state and exact corner scans."))
    cases.append(make_case(
        "04_func_move_map", "functional",
        ["INIT 3"] + ["MOVE " + PATHS[3][i] for i in range(4)] +
        ["STATE", "MAP 0 0 4 4", "MAP 4 4 8 8", "QUIT"],
        "Several moves followed by two overlapping window queries."))
    cases.append(make_case(
        "05_func_full_escape_path", "functional",
        run_level(4) + ["RANK 1", "STATS", "STATE", "QUIT"],
        "Traverse the full shortest path for level four and validate completion."))
    cases.append(make_case(
        "06_func_blocked_ticks_undo", "functional",
        ["INIT 2", "MOVE N", "STATE", "UNDO", "STATE", "MOVE W", "UNDO"] +
        ["MOVE " + d for d in PATHS[2][:5]] + ["STATE", "QUIT"],
        "Blocked attempts consume ticks but undo restores the prior clock."))
    cases.append(make_case(
        "07_func_undo_completion", "functional",
        ["INIT 1"] + ["MOVE " + d for d in PATHS[1]] +
        ["RANK 5", "STATS", "UNDO", "RANK 5", "STATS",
         "MOVE " + PATHS[1][-1], "QUIT"],
        "Undo the escape transition, remove the run, then recreate it."))
    cases.append(make_case(
        "08_func_rank_ties", "functional",
        tied_runs(1, 3) + ["RANK 5", "RANK 2", "STATS", "QUIT"],
        "Three equal-length runs exercise id tie-breaking and top-k truncation."))
    cases.append(make_case(
        "09_func_map_predicates", "functional",
        ["INIT 5", "MAP 0 0 4 4", "MAP 2 2 6 6", "MAP 23 23 26 26",
         "MAP 24 24 24 24", "MAP 26 26 26 26", "QUIT"],
        "Window scans around corners, walls, the start, and the exit."))
    cases.append(make_case(
        "10_func_stats_aggregate", "functional",
        run_level(1) + run_level(2) + run_level(1) +
        ["STATS", "RANK 10", "UNDO", "STATS", "QUIT"],
        "Mixed-level aggregation, ordering, undoing a completed run, and re-aggregation."))

    cases.append(make_case(
        "11_edge_empty", "boundary", "\n   \n\t\n\n",
        "Whitespace-only input produces no output and a clean EOF exit."))
    cases.append(make_case(
        "12_edge_thresholds", "boundary",
        ["INIT 1", "INIT 5", "INIT 0", "INIT 6", "MOVE N", "RANK 1",
         "RANK 100", "RANK 101", "MAP 0 0 0 0", "MAP 26 26 26 26",
         "MAP 27 27 27 27", "QUIT"],
        "Exact accepted and rejected limits for levels, ranks, and map bounds."))
    cases.append(make_case(
        "13_edge_zero_neg_extremes", "boundary",
        ["INIT -1", "INIT 0", "INIT +1", "RANK -5", "RANK 0",
         "MAP -1 0 1 1", "MOVE S", "UNDO", "STATE", "QUIT"],
        "Signed zero, negative, and plus-prefixed tokens at parser boundaries."))
    cases.append(make_case(
        "14_edge_single_and_ties", "boundary",
        ["INIT 1", "MOVE " + PATHS[1][0], "STATE"] + tied_runs(1, 2) +
        ["RANK 1", "RANK 2", "UNDO", "RANK 2", "QUIT"],
        "Single-step state plus repeated identical escapes and undo of a tie."))

    cases.append(make_case(
        "15_cf_early_exits", "control_flow",
        ["BADCMD", "INIT 3", "MOVE E", "QUIT", "INIT 1", "RANK 1"],
        "Invalid prefix and early QUIT stop all following commands."))
    cases.append(make_case(
        "16_cf_loop_continue_break", "control_flow",
        ["INIT 1"] + ["MOVE N", "MOVE S", "UNDO"] * 4 +
        ["MAP 0 0 3 3", "MOVE " + PATHS[1][0], "UNDO", "MOVE " + PATHS[1][0],
         "STATS", "STATE", "QUIT"],
        "Alternating blocked moves and undo exercise loop conditions and guards."))

    cases.append(make_case(
        "17_err_syntax_args", "error_handling",
        ["", "unknown", "INIT", "INIT 1 2", "MOVE", "MOVE N E", "UNDO now",
         "STATE x", "MAP 1 2 3", "MAP 1 2 3 4 5", "RANK", "STATS 1", "QUIT x"],
        "Unknown commands, wrong arity, and surplus arguments return syntax errors."))
    cases.append(make_case(
        "18_err_domain_recovery", "error_handling",
        ["MOVE N", "UNDO", "INIT 99", "INIT 1", "MOVE X", "MAP 0 0 99 99",
         "RANK 0", "UNDO", "MOVE N", "UNDO", "STATE", "MAP 0 0 2 2",
         "MOVE " + PATHS[1][0], "STATE", "QUIT"],
        "Domain failures followed by successful recovery and state inspection."))

    randomizer = random.Random(2026)
    stress = []
    for block in range(13):
        level = (block % 5) + 1
        stress.append("INIT %d" % level)
        for _ in range(15):
            stress.append("MOVE " + randomizer.choice(["N", "S", "E", "W"]))
        stress.extend(["STATE", "UNDO", "MAP 0 0 2 2", "RANK 3", "STATS"])
    stress.append("QUIT")
    cases.append(make_case(
        "19_stress_scale", "stress", stress,
        "Roughly 250 mixed commands across all five levels with periodic queries."))
    churn = []
    for step in range(110):
        action = step % 11
        if action == 0:
            churn.append("INIT %d" % (1 + (step % 5)))
        elif action <= 4:
            churn.append("MOVE " + randomizer.choice(["N", "S", "E", "W"]))
        elif action == 5:
            churn.append("UNDO")
        elif action == 6:
            churn.append("MAP 1 1 3 3")
        elif action == 7:
            churn.append("RANK 2")
        elif action == 8:
            churn.append("STATE")
        elif action == 9:
            churn.append("STATS")
        else:
            churn.append(randomizer.choice(["BOGUS", "INIT 7", "MOVE Q", "RANK -1"]))
    churn.append("QUIT")
    cases.append(make_case(
        "20_stress_adversarial_churn", "stress", churn,
        "Interleaved init, movement, undo, queries, stats, and recovery errors."))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p221_maze_escape_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
