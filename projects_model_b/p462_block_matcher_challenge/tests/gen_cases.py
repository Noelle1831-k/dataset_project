#!/usr/bin/env python3
"""Generate the deterministic Model-B case corpus and its manifest."""
import json
import random
import sys
from pathlib import Path

BASE = Path(__file__).resolve().parents[1]
(BASE / "tests" / "cases").mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(BASE / "py" / "src"))

from domain import Board  # noqa: E402
from lexer import CliError, tokenize  # noqa: E402
from ops import OperationEngine  # noqa: E402

RNG = random.Random(7777)
CASES = []
MANIFEST_CASES = []


def start(size, colors, moves, target, seed):
    """Build an initialized simulated engine plus its INIT line."""
    line = "INIT size={} colors={} moves={} target={} seed={}".format(
        size, colors, moves, target, seed
    )
    engine = OperationEngine()
    engine.initialize(tokenize(line))
    return engine, line


def matching_swap(engine):
    """Find the first current adjacent swap that creates a match."""
    board = engine.repository.board
    if board is None or engine.repository.status != "ACTIVE":
        return None
    for row in range(board.size):
        for col in range(board.size):
            for dr, dc in ((0, 1), (1, 0)):
                r2, c2 = row + dr, col + dc
                if r2 >= board.size or c2 >= board.size:
                    continue
                trial = board.clone()
                trial.swap(row, col, r2, c2)
                if trial.find_matches():
                    return "SWAP r1={} c1={} r2={} c2={}".format(row, col, r2, c2)
    return None


def apply_valid(engine, count):
    """Return several commands that the simulated engine accepts."""
    lines = []
    for _index in range(count):
        line = matching_swap(engine)
        if line is None:
            break
        engine.swap(tokenize(line))
        lines.append(line)
    return lines


def add_case(case_id, tag, description, lines):
    """Write one input file and queue its manifest record."""
    text = "\n".join(lines) + "\n"
    path = Path("cases") / (case_id + ".in")
    (BASE / "tests" / path).write_text(text, encoding="utf-8")
    CASES.append(text)
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": str(path),
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case(
    "01_smoke_basic", "smoke", "Initialize and inspect the empty journal.",
    [
        "INIT size=4 colors=3 moves=12 target=30 seed=42",
        "REPORT",
        "FILTER color=0",
        "HISTORY",
        "EXIT",
    ],
)

sim, init_line = start(5, 4, 20, 999, 7)
lines = [init_line] + apply_valid(sim, 4)
lines += ["REPORT", "FILTER color=2", "HISTORY", "EXIT"]
add_case("02_smoke_workflow", "smoke", "Several accepted swaps and summaries.", lines)

add_case(
    "03_func_swap_match", "functional", "One exact three-block match and undo.",
    [
        "INIT size=4 colors=3 moves=12 target=30 seed=42",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "REPORT",
        "FILTER color=2",
        "HISTORY",
        "UNDO",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "04_func_cascade_combo", "functional", "Long refill cascade with rising combo.",
    [
        "INIT size=5 colors=3 moves=10 target=200 seed=19",
        "SWAP r1=0 c1=1 r2=1 c2=1",
        "REPORT",
        "FILTER color=1",
        "HISTORY",
        "EXIT",
    ],
)

add_case(
    "05_func_filter_scan", "functional", "Filter every palette color after a match.",
    [
        "INIT size=4 colors=3 moves=12 target=30 seed=42",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "FILTER color=0",
        "FILTER color=1",
        "FILTER color=2",
        "REPORT",
        "EXIT",
    ],
)

sim, init_line = start(5, 4, 30, 999, 11)
first_two = apply_valid(sim, 2)
lines = [init_line] + first_two
lines += ["UNDO", "UNDO", "UNDO", first_two[0], "HISTORY", "REPORT", "EXIT"]
add_case("06_func_undo_chain", "functional", "Two-step undo chain then replay.", lines)

sim, init_line = start(5, 3, 20, 999, 28)
first_three = apply_valid(sim, 3)
sim.undo(tokenize("UNDO"))
replay = matching_swap(sim)
lines = [init_line] + first_three
lines += ["UNDO", "HISTORY", "REPORT", replay, "HISTORY", "EXIT"]
add_case("07_func_history", "functional", "History reflects undo and replayed turn.", lines)

add_case(
    "08_func_report_metrics", "functional", "Integer mean, median, p90 and ranking.",
    [
        "INIT size=5 colors=3 moves=10 target=200 seed=19",
        "SWAP r1=0 c1=1 r2=1 c2=1",
        "FILTER color=0",
        "REPORT",
        "HISTORY",
        "EXIT",
    ],
)

add_case(
    "09_func_win_goal", "functional", "Target reached exactly by a single turn.",
    [
        "INIT size=4 colors=3 moves=1 target=3 seed=42",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "REPORT",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "UNDO",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "10_func_loss_moves", "functional", "Moves exhausted before the target.",
    [
        "INIT size=4 colors=3 moves=1 target=999 seed=42",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "REPORT",
        "HISTORY",
        "FILTER color=1",
        "EXIT",
    ],
)

add_case(
    "11_func_reset_state", "functional", "A new INIT resets board and journal.",
    [
        "INIT size=4 colors=3 moves=12 target=30 seed=42",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "HISTORY",
        "INIT size=3 colors=5 moves=7 target=20 seed=1",
        "REPORT",
        "FILTER color=4",
        "HISTORY",
        "EXIT",
    ],
)

sim, init_line = start(4, 4, 20, 999, 6)
valid = apply_valid(sim, 3)
lines = [init_line, valid[0], "FILTER color=1", valid[1]]
lines += ["HISTORY", valid[2], "REPORT", "UNDO", "FILTER color=3", "EXIT"]
add_case("12_func_interleaved", "functional", "Queries and swaps share one state.", lines)

add_case(
    "13_edge_empty", "boundary", "Commands against the uninitialized state.",
    [
        "REPORT",
        "FILTER color=0",
        "UNDO",
        "HISTORY",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "UNDO",
        "EXIT",
    ],
)

add_case(
    "14_edge_thresholds", "boundary", "Exact target equality and move-zero status.",
    [
        "INIT size=5 colors=3 moves=1 target=88 seed=19",
        "SWAP r1=0 c1=1 r2=1 c2=1",
        "REPORT",
        "UNDO",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "15_edge_zero_neg_extremes", "boundary", "Zero seed, negatives and maximum fields.",
    [
        "INIT size=-3 colors=3 moves=4 target=8 seed=0",
        "INIT size=3 colors=-2 moves=4 target=8 seed=0",
        "INIT size=3 colors=2 moves=4 target=8 seed=-1",
        "INIT size=10 colors=2 moves=4 target=8 seed=0",
        "INIT size=3 colors=2 moves=1 target=9 seed=0",
        "SWAP r1=1 c1=0 r2=2 c2=0",
        "REPORT",
        "FILTER color=1",
        "UNDO",
        "EXIT",
    ],
)

add_case(
    "16_edge_single_ties", "boundary", "Smallest board, tied counts, absent color.",
    [
        "INIT size=3 colors=6 moves=1 target=333 seed=0",
        "REPORT",
        "FILTER color=3",
        "FILTER color=5",
        "SWAP r1=1 c1=0 r2=2 c2=0",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "17_cf_early_exits", "control_flow", "EXIT short-circuits all trailing input.",
    [
        "",
        "INIT size=4 colors=3 moves=2 target=3 seed=42",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "REPORT",
        "EXIT",
        "THIS COMMAND MUST NOT RUN",
        "SWAP r1=9 c1=9 r2=8 c2=9",
    ],
)

add_case(
    "18_cf_loop_continue_break", "control_flow", "Errors continue; loops stop on EXIT.",
    [
        "INIT size=5 colors=4 moves=30 target=999 seed=11",
        "SWAP r1=0",
        "SWAP r1=0 c1=0 r2=0 c2=0",
        "FILTER",
        "HISTORY x=1",
        "REPORT extra=9",
        "BOGUS a=1",
        "FILTER color=2",
        "UNDO",
        "HISTORY",
        "QUIT",
        "FILTER color=3",
    ],
)

add_case(
    "19_cf_guard_shortcircuit", "control_flow", "Terminal guards, recovery and alternate branches.",
    [
        "INIT size=4 colors=3 moves=1 target=3 seed=42",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "REPORT",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "FILTER color=2",
        "HISTORY",
        "UNDO",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "REPORT",
        "UNDO",
        "REPORT",
        "EXIT",
    ],
)

add_case(
    "20_err_syntax_args", "error_handling", "Malformed syntax followed by valid recovery.",
    [
        "INIT size=4 colors=3 moves=8 target=30 seed=42 extra=1",
        "INIT size=4 colors=3 moves=8 target=30 seed=42",
        "SWAP r1=0 c1=0 r2=0",
        "SWAP r1=x c1=0 r2=0 c2=1",
        "SWAP r1=0 c1=0 r2=0 c2=1 junk",
        "FILTER color=1x",
        "FILTER color=2 color=3",
        "NOPE key=value",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "FILTER color=1",
        "HISTORY",
        "EXIT",
    ],
)

add_case(
    "21_err_domain_recovery", "error_handling", "Bounds, adjacency, no-match and undo recovery.",
    [
        "INIT size=4 colors=3 moves=8 target=30 seed=42",
        "SWAP r1=-1 c1=0 r2=1 c2=0",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "SWAP r1=0 c1=0 r2=2 c2=0",
        "SWAP r1=0 c1=0 r2=0 c2=1",
        "UNDO",
        "UNDO",
        "UNDO",
        "FILTER color=2",
        "HISTORY",
        "SWAP r1=9 c1=0 r2=9 c2=1",
        "REPORT",
        "EXIT",
    ],
)

stress = ["INIT size=9 colors=6 moves=99 target=999 seed=123"]
for index in range(600):
    branch = RNG.randrange(100)
    if index and index % 97 == 0:
        stress.append("INIT size=8 colors=5 moves=60 target=500 seed={}".format(RNG.randrange(65536)))
    elif branch < 57:
        row = RNG.randrange(8)
        col = RNG.randrange(8)
        if RNG.randrange(2) == 0 and col < 7:
            stress.append("SWAP r1={} c1={} r2={} c2={}".format(row, col, row, col + 1))
        elif row < 7:
            stress.append("SWAP r1={} c1={} r2={} c2={}".format(row, col, row + 1, col))
        else:
            stress.append("SWAP r1={} c1={} r2={} c2={}".format(row, col, row, max(0, col - 1)))
    elif branch < 71:
        stress.append("FILTER color={}".format(RNG.randrange(6)))
    elif branch < 83:
        stress.append("REPORT")
    elif branch < 93:
        stress.append("HISTORY")
    else:
        stress.append("UNDO")
stress.append("REPORT")
stress.append("EXIT")
add_case("22_stress_scale", "stress", "600-command deterministic scale sweep.", stress)

sim, init_line = start(6, 4, 99, 999, 5)
churn = [init_line]
for index in range(560):
    branch = RNG.randrange(100)
    try:
        if index and index % 90 == 0:
            line = "INIT size=6 colors=4 moves=99 target=999 seed={}".format(RNG.randrange(65536))
            sim.initialize(tokenize(line))
            churn.append(line)
        elif branch < 52:
            line = matching_swap(sim)
            if line is None:
                line = "SWAP r1=0 c1=0 r2=0 c2=1"
            else:
                sim.swap(tokenize(line))
            churn.append(line)
        elif branch < 66:
            churn.append("UNDO")
            sim.undo(tokenize("UNDO"))
        elif branch < 80:
            color = RNG.randrange(4)
            churn.append("FILTER color={}".format(color))
            sim.filter_color(tokenize("FILTER color={}".format(color)))
        elif branch < 90:
            churn.append("REPORT")
        else:
            churn.append("HISTORY")
    except CliError:
        churn.append("HISTORY")
churn.append("REPORT")
churn.append("EXIT")
add_case("23_stress_adversarial_churn", "stress", "Interleaved create/update/undo/query cycles.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p462_block_matcher_challenge",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST_CASES,
}
(BASE / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated cases={}".format(len(CASES)))
