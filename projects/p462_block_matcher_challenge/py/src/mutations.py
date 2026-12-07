"""Swap validation, match detection, gravity, refill, and cascade scoring."""

from history import discard_last, push_snapshot, record_cascade
from store import COLOR_COUNT, get_cell, in_bounds, is_active, set_cell

MAX_CASCADES = 64


def adjacent(r1, c1, r2, c2):
    distance = abs(r1 - r2) + abs(c1 - c2)
    return distance == 1


def detect_matches(game):
    marks = [[False for _ in range(game.cols)] for _ in range(game.rows)]
    for r in range(game.rows):
        c = 0
        while c < game.cols:
            start = c
            color = get_cell(game, r, c)
            while c + 1 < game.cols and get_cell(game, r, c + 1) == color:
                c += 1
            if c - start + 1 >= 3:
                for k in range(start, c + 1):
                    marks[r][k] = True
            c += 1
    for c in range(game.cols):
        r = 0
        while r < game.rows:
            start = r
            color = get_cell(game, r, c)
            while r + 1 < game.rows and get_cell(game, r + 1, c) == color:
                r += 1
            if r - start + 1 >= 3:
                for k in range(start, r + 1):
                    marks[k][c] = True
            r += 1
    count = 0
    for r in range(game.rows):
        for c in range(game.cols):
            if marks[r][c]:
                count += 1
    return marks, count


def remove_marked(game, marks, count):
    for r in range(game.rows):
        for c in range(game.cols):
            if marks[r][c]:
                color = get_cell(game, r, c)
                game.color_counts[color] += 1
                game.total_cleared += 1
                set_cell(game, r, c, -1)
    return count


def collapse_and_fill(game):
    for c in range(game.cols):
        write_row = game.rows - 1
        for read_row in range(game.rows - 1, -1, -1):
            color = get_cell(game, read_row, c)
            if color >= 0:
                if write_row != read_row:
                    set_cell(game, write_row, c, color)
                    set_cell(game, read_row, c, -1)
                write_row -= 1
        for r in range(write_row, -1, -1):
            game.fill_id += 1
            color = (game.seed + 7 * game.fill_id + 3 * r
                     + 5 * c + 2 * game.level) % COLOR_COUNT
            set_cell(game, r, c, color)


def resolve(game, move_no):
    combo = 0
    total_gain = 0
    total_removed = 0
    while combo < MAX_CASCADES:
        marks, count = detect_matches(game)
        if count == 0:
            break
        combo += 1
        removed = remove_marked(game, marks, count)
        gain = removed * 10 * combo
        game.score += gain
        game.max_combo = max(game.max_combo, combo)
        total_gain += gain
        total_removed += removed
        record_cascade(game, move_no, combo, removed, gain)
        collapse_and_fill(game)
    return total_gain, total_removed, combo


def apply_swap(game, r1, c1, r2, c2):
    if not is_active(game):
        return "ERR GAME_OVER", None
    if not in_bounds(game, r1, c1) or not in_bounds(game, r2, c2):
        return "ERR BOUNDS", None
    if not adjacent(r1, c1, r2, c2):
        return "ERR NOT_ADJACENT", None
    push_snapshot(game)
    first = get_cell(game, r1, c1)
    second = get_cell(game, r2, c2)
    set_cell(game, r1, c1, second)
    set_cell(game, r2, c2, first)
    marks, count = detect_matches(game)
    if count == 0:
        set_cell(game, r1, c1, first)
        set_cell(game, r2, c2, second)
        discard_last(game)
        game.invalid_swaps += 1
        return "ERR NO_MATCH", None
    game.moves -= 1
    game.valid_swaps += 1
    gain, removed, combo = resolve(game, game.valid_swaps)
    if game.score >= game.target:
        game.status = "WON"
    elif game.moves <= 0:
        game.status = "LOST"
    data = {
        "gain": gain,
        "score": game.score,
        "moves": game.moves,
        "combo": combo,
        "cleared": removed,
    }
    return "OK", data
