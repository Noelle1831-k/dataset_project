"""Deterministic generator for the Maze Runner semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
SEED = 2026

RECORDS = []


def emit(case_id, tag, description, lines):
    path = os.path.join(CASES, case_id + ".in")
    text = "\n".join(lines)
    if lines:
        text += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    RECORDS.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def basic_cases():
    emit(
        "01_smoke_basic",
        "smoke",
        "Initialise a 3x3 board, walk two steps and read state plus stats.",
        [
            "INIT 3 3",
            "STATE",
            "MOVE D",
            "MOVE R",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        "Collect two stars, bump a wall, finish the level and advance.",
        [
            "INIT 4 4",
            "SET 0 1 star",
            "SET 0 2 star",
            "SET 0 3 wall",
            "MOVE R",
            "MOVE R",
            "MOVE R",
            "MOVE D",
            "MOVE D",
            "MOVE D",
            "MOVE R",
            "STATE",
            "NEXT",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )


def functional_cases():
    emit(
        "03_func_init_set",
        "functional",
        "SET before INIT is an error; after INIT every cell kind is editable.",
        [
            "SET 0 0 star",
            "INIT 2 3",
            "SET 0 0 wall",
            "SET 0 1 star",
            "SET 1 1 exit",
            "SET 1 2 open",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "04_func_move_blocked",
        "functional",
        "Walls around the start block movement and keep the blocked counter honest.",
        [
            "INIT 3 3",
            "SET 0 1 wall",
            "SET 1 0 wall",
            "MOVE R",
            "MOVE D",
            "MOVE L",
            "MOVE U",
            "STATE",
            "PATH 2 2",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "05_func_star_scoring",
        "functional",
        "Stars add ten points each and UNDO restores a consumed star.",
        [
            "INIT 4 4",
            "SET 0 1 star",
            "SET 0 2 star",
            "SET 1 2 star",
            "MOVE R",
            "MOVE R",
            "MOVE D",
            "STATE",
            "UNDO",
            "STATE",
            "MOVE D",
            "MOVE D",
            "STATE",
            "QUIT",
        ],
    )
    emit(
        "06_func_win_levels",
        "functional",
        "A WIN adds the tick bonus, freezes the board and NEXT grows the grid.",
        [
            "INIT 2 2",
            "MOVE D",
            "MOVE R",
            "STATE",
            "NEXT",
            "STATE",
            "MOVE D",
            "MOVE D",
            "MOVE R",
            "MOVE R",
            "STATE",
            "NEXT",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "07_func_undo_sequence",
        "functional",
        "Deep undo chain replays position, score, ticks and star cells.",
        [
            "INIT 4 5",
            "SET 0 1 star",
            "SET 0 2 wall",
            "SET 1 2 star",
            "MOVE R",
            "MOVE D",
            "MOVE R",
            "MOVE R",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATE",
            "MOVE R",
            "MOVE D",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "08_func_path_bfs",
        "functional",
        "BFS distances across a walled corridor, including NOPATH and zero distance.",
        [
            "INIT 5 5",
            "SET 0 2 wall",
            "SET 1 2 wall",
            "SET 2 2 wall",
            "SET 3 2 wall",
            "PATH 0 0",
            "PATH 0 4",
            "PATH 4 4",
            "PATH 2 1",
            "PATH 0 2",
            "PATH 4 4",
            "QUIT",
        ],
    )
    emit(
        "09_func_nearest_ties",
        "functional",
        "Nearest stars rank by distance then row then column, with k truncation.",
        [
            "INIT 5 5",
            "SET 0 1 star",
            "SET 1 0 star",
            "SET 0 3 star",
            "SET 3 0 star",
            "SET 4 4 star",
            "NEAREST 1",
            "NEAREST 2",
            "NEAREST 3",
            "NEAREST 10",
            "MOVE R",
            "NEAREST 2",
            "QUIT",
        ],
    )
    emit(
        "10_func_stats_aggregates",
        "functional",
        "Three completed levels keep cumulative totals and floor-divided averages.",
        [
            "INIT 2 2",
            "MOVE D",
            "MOVE R",
            "NEXT",
            "MOVE D",
            "MOVE D",
            "MOVE R",
            "MOVE R",
            "NEXT",
            "MOVE D",
            "MOVE R",
            "MOVE D",
            "MOVE R",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "21_func_mixed_protocol",
        "functional",
        "PATH, NEAREST, UNDO and STATS interleave with movement on one board.",
        [
            "INIT 5 5",
            "SET 0 1 star",
            "SET 1 1 star",
            "SET 2 3 star",
            "SET 3 3 wall",
            "SET 1 3 wall",
            "PATH 4 4",
            "NEAREST 4",
            "MOVE R",
            "MOVE D",
            "UNDO",
            "PATH 4 4",
            "MOVE D",
            "MOVE D",
            "MOVE R",
            "NEAREST 2",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )


def boundary_cases():
    emit("11_edge_empty", "boundary", "Empty and whitespace-only stdin still exits zero.", [])
    emit(
        "12_edge_thresholds",
        "boundary",
        "Dimension and k limits: 1x1, 60x60, k=1, k=200 and k=201.",
        [
            "INIT 1 1",
            "STATE",
            "PATH 0 0",
            "MOVE D",
            "MOVE R",
            "NEAREST 1",
            "INIT 60 60",
            "STATE",
            "PATH 59 59",
            "NEAREST 1",
            "NEAREST 200",
            "NEAREST 201",
            "INIT 61 61",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero, negative and out-of-range coordinates are rejected without dying.",
        [
            "INIT 0 5",
            "INIT -1 3",
            "INIT +2 +2",
            "SET -1 0 wall",
            "SET 0 -1 wall",
            "SET 2 0 wall",
            "PATH -1 0",
            "PATH 0 2",
            "NEAREST 0",
            "NEAREST -5",
            "MOVE L",
            "MOVE U",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        "A lone cell board blocks every direction; ties resolve to ascending row.",
        [
            "INIT 1 1",
            "MOVE U",
            "MOVE D",
            "MOVE L",
            "MOVE R",
            "STATE",
            "INIT 2 2",
            "SET 1 0 star",
            "SET 0 1 star",
            "NEAREST 5",
            "PATH 1 1",
            "STATS",
            "QUIT",
        ],
    )


def control_cases():
    emit(
        "15_cf_early_exits",
        "control_flow",
        "Blank lines, guard clauses, an early QUIT and trailing garbage.",
        [
            "",
            "   ",
            "STATE",
            "INIT 3 3",
            "",
            "STATE",
            "QUIT",
            "MOVE R",
            "STATS",
        ],
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        "A 60 step corridor sweep with blocked detours and a star backtrack.",
        ["INIT 1 60"]
        + ["SET 0 %d star" % col for col in (5, 9, 13, 21)]
        + ["MOVE R" for _ in range(30)]
        + ["MOVE U", "MOVE D", "UNDO", "MOVE R"]
        + ["MOVE R" for _ in range(20)]
        + ["UNDO", "UNDO", "STATE", "PATH 0 59", "NEAREST 3", "STATS", "QUIT"],
    )
    emit(
        "22_cf_alternating",
        "control_flow",
        "Alternating legal and illegal moves, then valid queries recover the session.",
        [
            "INIT 3 4",
            "SET 1 1 wall",
            "MOVE R",
            "MOVE R",
            "MOVE X",
            "MOVE D",
            "MOVE D",
            "MOVE L",
            "MOVE R",
            "STATE",
            "UNDO",
            "UNDO",
            "MOVE R",
            "MOVE R",
            "MOVE D",
            "PATH 2 3",
            "NEAREST 2",
            "STATS",
            "QUIT",
        ],
    )


def error_cases():
    emit(
        "17_err_syntax_args",
        "error_handling",
        "Non-integers, floats, missing arguments and unknown verbs.",
        [
            "INIT abc 3",
            "INIT 3",
            "INIT 3 3 3",
            "INIT 3.0 3",
            "INIT 3 3",
            "SET 0 0",
            "SET 0 zero star",
            "SET x 1 wall",
            "SET 0 0 tree",
            "MOVE",
            "MOVE up",
            "MOVE R R",
            "PATH 0",
            "PATH 0 x",
            "NEAREST",
            "NEAREST 1 2",
            "STATE 1",
            "STATS x",
            "FROBNICATE 1",
            "UNDO",
            "QUIT",
        ],
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        "Domain errors are followed by valid recovery commands on the same board.",
        [
            "INIT 4 4",
            "SET 4 0 wall",
            "SET 0 4 wall",
            "PATH 4 0",
            "PATH 0 4",
            "MOVE D",
            "MOVE D",
            "MOVE D",
            "MOVE R",
            "MOVE R",
            "MOVE R",
            "STATE",
            "MOVE R",
            "UNDO",
            "STATE",
            "NEXT",
            "SET 0 0 star",
            "NEAREST 2",
            "STATS",
            "QUIT",
        ],
    )


def stress_scale():
    rng = random.Random(SEED)
    lines = ["INIT 8 8"]
    stars = [(1, 1), (1, 3), (2, 5), (3, 2), (4, 4), (5, 1), (6, 6), (0, 7)]
    for row, col in stars:
        lines.append("SET %d %d star" % (row, col))
    for row, col in [(2, 2), (2, 3), (4, 1), (5, 5), (6, 3), (3, 6)]:
        lines.append("SET %d %d wall" % (row, col))
    dirs = ["U", "D", "L", "R"]

    def churn(count):
        for _ in range(count):
            pick = rng.randrange(100)
            if pick < 55:
                lines.append("MOVE " + dirs[rng.randrange(4)])
            elif pick < 66:
                lines.append("UNDO")
            elif pick < 76:
                lines.append("PATH %d %d" % (rng.randrange(8), rng.randrange(8)))
            elif pick < 86:
                lines.append("NEAREST %d" % (rng.randrange(1, 9)))
            elif pick < 94:
                lines.append("STATE")
            else:
                lines.append("STATS")

    churn(300)
    lines.append("INIT 6 6")
    for row, col in [(1, 0), (2, 0), (3, 1), (4, 2)]:
        lines.append("SET %d %d star" % (row, col))
    churn(120)
    lines.append("INIT 5 5")
    lines.append("MOVE D")
    lines.append("MOVE D")
    lines.append("MOVE R")
    lines.append("MOVE D")
    lines.append("MOVE R")
    lines.append("MOVE D")
    lines.append("MOVE R")
    lines.append("MOVE D")
    lines.append("MOVE R")
    lines.append("NEXT")
    churn(150)
    lines.append("QUIT")
    assert 500 <= len(lines) <= 800, len(lines)
    return lines


def stress_churn():
    rng = random.Random(SEED + 1)
    lines = []
    dirs = ["U", "D", "L", "R"]
    for cycle in range(40):
        rows = 3 + cycle % 4
        cols = 3 + (cycle + 1) % 4
        lines.append("INIT %d %d" % (rows, cols))
        lines.append("SET 0 1 %s" % ("star" if cycle % 3 else "wall"))
        lines.append("SET 1 1 star")
        lines.append("MOVE " + dirs[rng.randrange(4)])
        lines.append("MOVE " + dirs[rng.randrange(4)])
        lines.append("UNDO")
        lines.append("MOVE R")
        lines.append("PATH %d %d" % (rows - 1, cols - 1))
        lines.append("NEAREST %d" % (1 + cycle % 5))
        lines.append("STATE")
        lines.append("STATS")
        if cycle % 5 == 4:
            lines.append("NEXT")
            lines.append("UNDO")
    lines.append("QUIT")
    assert 400 <= len(lines) <= 520, len(lines)
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    emit(
        "19_stress_scale",
        "stress",
        "Six hundred mixed commands over growing boards with cumulative stats.",
        stress_scale(),
    )
    emit(
        "20_stress_adversarial_churn",
        "stress",
        "Interleaved INIT, SET, MOVE, UNDO, PATH, NEXT and invalid verbs.",
        stress_churn(),
    )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p222_maze_runner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": RECORDS,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(RECORDS))


if __name__ == "__main__":
    main()
