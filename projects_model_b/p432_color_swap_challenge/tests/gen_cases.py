#!/usr/bin/env python3
"""Deterministically generate the 20-case Color Swap Challenge suite."""

import json
import random
from pathlib import Path

SEED = 7777
HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(SEED)


def match_mask(cells, width, height):
    """Mark all horizontal and vertical runs of three or more."""
    marked = [False] * (width * height)
    for y in range(height):
        x = 0
        while x < width:
            value = cells[y * width + x]
            end = x + 1
            while end < width and cells[y * width + end] == value:
                end += 1
            if value and end - x >= 3:
                for pos in range(x, end):
                    marked[y * width + pos] = True
            x = end
    for x in range(width):
        y = 0
        while y < height:
            value = cells[y * width + x]
            end = y + 1
            while end < height and cells[end * width + x] == value:
                end += 1
            if value and end - y >= 3:
                for pos in range(y, end):
                    marked[pos * width + x] = True
            y = end
    return marked


def simulate(cells, width, height, swap):
    """Apply one swap/cascade and return its final board and totals."""

    def clone():
        return list(cells)

    work = clone()
    x1, y1, x2, y2 = swap
    first = y1 * width + x1
    second = y2 * width + x2
    work[first], work[second] = work[second], work[first]
    if not any(match_mask(work, width, height)):
        return None
    chain = 0
    total = 0
    while True:
        mask = match_mask(work, width, height)
        if not any(mask):
            break
        chain += 1
        for index, hit in enumerate(mask):
            if hit:
                work[index] = 0
                total += 1
        for x in range(width):
            kept = [work[y * width + x] for y in range(height) if work[y * width + x]]
            for y in range(height):
                work[y * width + x] = 0 if y < height - len(kept) else kept[y - (height - len(kept))]
    return {"cells": work, "total": total, "chain": chain}


def make_board(width, height, colors=4):
    """Create a deterministic board with no pre-existing runs."""
    while True:
        cells = [RNG.randint(1, colors) for _ in range(width * height)]
        if not any(match_mask(cells, width, height)):
            return cells


def candidates(cells, width, height):
    """Enumerate adjacent distinct-colour swaps that create a match."""
    found = []
    for y in range(height):
        for x in range(width):
            for dx, dy in ((1, 0), (0, 1)):
                nx, ny = x + dx, y + dy
                if nx >= width or ny >= height:
                    continue
                if cells[y * width + x] == cells[ny * width + nx]:
                    continue
                result = simulate(cells, width, height, (x, y, nx, ny))
                if result is not None:
                    found.append(((x, y, nx, ny), result))
    return found


def best_swap(cells, width, height, deep=False):
    options = candidates(cells, width, height)
    if not options:
        return None
    if deep:
        return max(options, key=lambda item: (item[1]["total"], item[1]["chain"], -item[0][0], -item[0][1]))
    return options[0]


def board_tokens(cells):
    return " ".join(str(value) for value in cells)


def make_sequence(width, height, count, colors=4):
    """Repeat until the original board supports the requested swap chain."""
    while True:
        start = make_board(width, height, colors)
        cells = list(start)
        swaps = []
        for _ in range(count):
            choice = best_swap(cells, width, height)
            if choice is None:
                break
            swaps.append(choice[0])
            cells = choice[1]["cells"]
        if len(swaps) == count:
            return start, swaps


def swap_line(swap):
    return "SWAP " + " ".join(str(value) for value in swap)


CASES = []


def add(case_id, tag, lines, description, timeout=2000):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/{0}.in".format(case_id),
            "out_file": "cases/{0}.out".format(case_id),
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": description,
            "lines": lines,
        }
    )


# 01-02: smoke.
basic = make_board(4, 4, 4)
add("01_smoke_basic", "smoke",
    ["INIT 4 4 6 12 " + board_tokens(basic), "BOARD", "STATS", "QUIT"],
    "Initialize, render the board, print stats and quit.")

work = make_board(5, 5, 4)
pick = best_swap(work, 5, 5, deep=True)
add("02_smoke_workflow", "smoke",
    ["INIT 5 5 10 20 " + board_tokens(work), swap_line(pick[0]), "BOARD", "STATS", "QUIT"],
    "A complete initialization and one successful swap workflow.")

# 03-10: functional coverage.
cascade_cells = None
cascade_pick = None
for _ in range(200):
    trial = make_board(6, 6, 4)
    choice = best_swap(trial, 6, 6, deep=True)
    if choice is not None and choice[1]["chain"] >= 2:
        cascade_cells, cascade_pick = trial, choice
        break
if cascade_cells is None:
    cascade_cells = make_board(6, 6, 4)
    cascade_pick = best_swap(cascade_cells, 6, 6, deep=True)
add("03_func_swap_cascade", "functional",
    ["INIT 6 6 12 100 " + board_tokens(cascade_cells), swap_line(cascade_pick[0]),
     "BOARD", "STATS", "QUIT"],
    "Deep cascade clear, gravity and chained score multiplier.")

undo_start, undo_swaps = make_sequence(5, 5, 2)
add("04_func_undo_chain", "functional",
    ["INIT 5 5 12 100 " + board_tokens(undo_start), swap_line(undo_swaps[0]),
     "STATS", swap_line(undo_swaps[1]), "UNDO", "UNDO", "STATS", "BOARD", "QUIT"],
    "Two successful swaps followed by a two-step rollback chain.")

filter_board = make_board(5, 5, 4)
add("05_func_filter", "functional",
    ["INIT 5 5 8 20 " + board_tokens(filter_board), "FILTER 1", "FILTER 2",
     "FILTER 4", "FILTER 6", "STATS", "QUIT"],
    "Colour filters including an absent colour and count rollups.")

format_board = make_board(4, 4, 4)
format_pick = best_swap(format_board, 4, 4, deep=True)
add("06_func_board_after_swap", "functional",
    ["INIT 4 4 8 20 " + board_tokens(format_board), swap_line(format_pick[0]),
     "BOARD", "FILTER 6", "BOARD", "STATS", "QUIT"],
    "Board rendering before/after gravity and absent-colour filtering.")

stats_start, stats_swaps = make_sequence(5, 5, 2)
add("07_func_stats_rollup", "functional",
    ["INIT 5 5 10 50 " + board_tokens(stats_start), swap_line(stats_swaps[0]),
     "STATS", swap_line(stats_swaps[1]), "STATS", "FILTER 3", "QUIT"],
    "Statistical rollups and top-colour leaderboard after two swaps.")

multi_start, multi_swaps = make_sequence(6, 6, 4, 5)
add("08_func_multi_swap", "functional",
    ["INIT 6 6 14 100 " + board_tokens(multi_start),
     swap_line(multi_swaps[0]), swap_line(multi_swaps[1]), "STATS",
     swap_line(multi_swaps[2]), swap_line(multi_swaps[3]), "BOARD", "STATS", "QUIT"],
    "Four sequential valid swaps with interleaved state inspection.")

complete_board = make_board(4, 4, 4)
complete_pick = None
for choice in candidates(complete_board, 4, 4):
    complete_pick = choice
    break
complete_total = complete_pick[1]["total"]
add("09_func_game_completion", "functional",
    ["INIT 4 4 1 {} ".format(complete_total) + board_tokens(complete_board),
     swap_line(complete_pick[0]), "BOARD", "STATS", "SWAP 0 0 1 0", "UNDO",
     "BOARD", "STATS", "QUIT"],
    "Move/target completion gates, GAME_OVER guard and undo reactivation.")

reset_board = make_board(4, 4, 4)
reset_pick = best_swap(reset_board, 4, 4)
second_board = make_board(5, 5, 4)
second_pick = best_swap(second_board, 5, 5)
add("10_func_new_game_reset", "functional",
    ["INIT 4 4 8 20 " + board_tokens(reset_board), swap_line(reset_pick[0]),
     "INIT 5 5 9 30 " + board_tokens(second_board), "STATS", "UNDO",
     swap_line(second_pick[0]), "FILTER 2", "BOARD", "QUIT"],
    "A second INIT replaces state, clears journal history and preserves game counters.")

# 11-14: boundary coverage.
edge_board = make_board(3, 3, 4)
add("11_edge_empty", "boundary",
    ["BOARD", "STATS", "FILTER 1", "UNDO", "SWAP 0 0 0 1",
     "INIT 3 3 5 10 " + board_tokens(edge_board), "FILTER 6", "BOARD", "STATS", "QUIT"],
    "All commands before a game and an empty-colour filter at minimum size.")

threshold_board = make_board(4, 4, 4)
threshold_pick = candidates(threshold_board, 4, 4)[0]
threshold_total = threshold_pick[1]["total"]
add("12_edge_thresholds", "boundary",
    ["INIT 4 4 1 {} ".format(threshold_total) + board_tokens(threshold_board),
     swap_line(threshold_pick[0]), "STATS", "SWAP 2 0 2 1", "UNDO", "STATS",
     "INIT 4 4 2 {} ".format(threshold_total + 1) + board_tokens(threshold_board),
     swap_line(threshold_pick[0]), "STATS", "BOARD", "QUIT"],
    "Equality, one-over and one-under sweeps for target and move limits.")

neg_board = [
    1, 2, 3,
    4, 5, 6,
    3, 2, 1,
]
add("13_edge_zero_neg_extremes", "boundary",
    ["INIT 3 3 0 3 " + board_tokens(neg_board),
     "INIT 3 3 1 2 " + board_tokens(neg_board),
     "INIT 0 3 1 3 " + board_tokens(neg_board),
     "INIT 11 11 1 3 " + board_tokens(neg_board),
     "SWAP -1 0 0 0", "FILTER -1",
     "INIT 3 3 5 10 " + board_tokens(neg_board),
     "FILTER 0", "FILTER 7", "SWAP -1 0 0 0", "SWAP 0 0 0 0", "SWAP 0 0 9 9",
     "STATS", "QUIT"],
    "Zero, negative and out-of-range legal values with later recovery.")

tie_board = [
    1, 2, 3,
    2, 3, 1,
    3, 1, 2,
]
add("14_edge_single_and_ties", "boundary",
    ["INIT 3 3 3 9 " + board_tokens(tie_board), "FILTER 1", "FILTER 2",
     "FILTER 3", "STATS", "SWAP 0 0 0 1", "STATS", "BOARD", "QUIT"],
    "A single minimum board, equal colour counts and deterministic tie ordering.")

# 15-16: control flow.
exit_board = make_board(3, 3, 4)
add("15_cf_early_exits", "control_flow",
    ["INIT 3 3 5 10 " + board_tokens(exit_board), "STATS", "EXIT",
     "SWAP 0 0 0 1", "BOARD", "QUIT"],
    "EXIT stops consumption immediately, leaving trailing commands unread.")

loop_board = make_board(4, 4, 4)
loop_pick = best_swap(loop_board, 4, 4)
add("16_cf_loop_continue_break", "control_flow",
    ["", "HELLO", "SWAP 0 0 0", "INIT 4 4 5 10",
     "INIT 4 4 8 20 " + board_tokens(loop_board), "", "FILTER 6",
     "SWAP 0 0 1 0", swap_line(loop_pick[0]), "FILTER 2", "STATS", "QUIT", "BOARD"],
    "Blank, unknown and malformed lines continue; QUIT breaks the loop.")

# 17-18: error handling and recovery.
syntax_board = make_board(4, 4, 4)
syntax_pick = best_swap(syntax_board, 4, 4)
add("17_err_syntax_args", "error_handling",
    ["INIT x 3 5 10 " + board_tokens(syntax_board),
     "SWAP 1 0 1", "FILTER one", "BOGUS", "STATS 1 2", "UNDO 4",
     "INIT 4 4 5 10 " + board_tokens(syntax_board[:8]),
     "INIT 4 4 5 10 " + board_tokens(syntax_board) + " 1",
     "INIT 4 4 5 10 " + board_tokens(syntax_board),
     "INIT 4 4 8 20 " + board_tokens(syntax_board), swap_line(syntax_pick[0]),
     "STATS", "QUIT"],
    "Malformed tokens, arities and payload sizes followed by valid recovery.")

while True:
    domain_board = make_board(4, 4, 4)
    same_pair = None
    for y in range(4):
        for x in range(3):
            if domain_board[y * 4 + x] == domain_board[y * 4 + x + 1]:
                same_pair = (x, y, x + 1, y)
                break
        if same_pair is not None:
            break
    if same_pair is not None:
        break
domain_pick = best_swap(domain_board, 4, 4)
no_match_pair = (0, 0, 1, 0)
for y in range(4):
    for x in range(3):
        if simulate(domain_board, 4, 4, (x, y, x + 1, y)) is None:
            no_match_pair = (x, y, x + 1, y)
            break
add("18_err_domain_recovery", "error_handling",
    ["UNDO", "BOARD", "FILTER 1",
     "INIT 4 4 5 10 " + board_tokens(domain_board),
     "SWAP 0 0 9 9", "SWAP 0 0 2 2", swap_line(same_pair),
     swap_line(no_match_pair), "UNDO", "SWAP 4 4 3 4",
     "UNDO", swap_line(domain_pick[0]), "UNDO", swap_line(domain_pick[0]),
     "BOARD", "STATS", "QUIT"],
    "NO_GAME, bounds, adjacency, same-colour, NO_MATCH and empty-history recovery.")

# 19: scale stress.
stress_board = make_board(10, 10, 5)
stress_lines = ["INIT 10 10 500 1000 " + board_tokens(stress_board)]
for index in range(680):
    x = RNG.randint(0, 9)
    y = RNG.randint(0, 9)
    dx = RNG.choice((-1, 0, 1))
    dy = RNG.choice((-1, 0, 1))
    stress_lines.append("SWAP {} {} {} {}".format(x, y, x + dx, y + dy))
    if index % 85 == 84:
        stress_lines.append("STATS")
for color in (1, 2, 3, 4, 5, 6):
    stress_lines.append("FILTER {}".format(color))
stress_lines.extend(["BOARD", "STATS", "QUIT"])
add("19_stress_scale", "stress", stress_lines,
    "About 700 interleaved swaps, filters, stats and board scans at maximum size.", 4000)

# 20: adversarial churn.
churn_lines = []
for cycle in range(17):
    churn_board = make_board(5, 5, 4)
    churn_lines.append("INIT 5 5 10 40 " + board_tokens(churn_board))
    for _ in range(14):
        x = RNG.randint(0, 4)
        y = RNG.randint(0, 4)
        churn_lines.append("SWAP {} {} {} {}".format(x, y, min(4, x + 1), y))
    for _ in range(12):
        churn_lines.append("UNDO")
    churn_lines.append("STATS")
    churn_lines.append("FILTER {}".format(RNG.randint(1, 6)))
    churn_lines.append("BOARD")
    if cycle % 4 == 0:
        churn_lines.extend(["", "UNDO", ""])
churn_lines.append("QUIT")
add("20_stress_adversarial_churn", "stress", churn_lines,
    "Repeated new-game, swap, rollback, query and overwrite churn cycles.", 4000)

case_dir = HERE / "cases"
case_dir.mkdir(parents=True, exist_ok=True)
for case in CASES:
    (HERE / case["in_file"]).write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
for old in case_dir.glob("*.out"):
    old.unlink()
manifest = {
    "schema_version": "2.0",
    "task_id": "p432_color_swap_challenge",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [{key: value for key, value in case.items() if key != "lines"} for case in CASES],
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {0} cases".format(len(CASES)))
