"""Match detection, cascading clears, gravity, refill and move transitions."""

from store import in_bounds

EMPTY = -1


def collect_matches(game):
    """Return the union of all horizontal and vertical runs of length three."""
    board = game["board"]
    n = game["n"]
    found = set()
    for row in range(n):
        start = 0
        while start < n:
            value = board[row][start]
            end = start + 1
            while end < n and board[row][end] == value:
                end += 1
            if value != EMPTY and end - start >= 3:
                for col in range(start, end):
                    found.add((row, col))
            start = end
    for col in range(n):
        start = 0
        while start < n:
            value = board[start][col]
            end = start + 1
            while end < n and board[end][col] == value:
                end += 1
            if value != EMPTY and end - start >= 3:
                for row in range(start, end):
                    found.add((row, col))
            start = end
    return found


def next_color(game):
    """Advance the fixed 31-bit LCG and take one stable middle-range color."""
    state = (game["refill_state"] * 1103515245 + 12345) & 0x7FFFFFFF
    game["refill_state"] = state
    return (state >> 16) % game["colors"]


def collapse_and_refill(game):
    """Drop surviving blocks and fill column tops from a deterministic stream."""
    board = game["board"]
    n = game["n"]
    for col in range(n):
        write = n - 1
        for row in range(n - 1, -1, -1):
            value = board[row][col]
            if value != EMPTY:
                board[write][col] = value
                write -= 1
        for row in range(write, -1, -1):
            board[row][col] = next_color(game)


def resolve_cascades(game):
    """Clear alternating match sets until stable and return points/blocks/combo."""
    total = 0
    points = 0
    combo = 0
    while combo < 50:
        matches = collect_matches(game)
        if len(matches) == 0:
            break
        combo += 1
        gain = 10 * len(matches) * combo
        points += gain
        game["score"] += gain
        total += len(matches)
        game["cleared"] += len(matches)
        for row, col in matches:
            game["board"][row][col] = EMPTY
        collapse_and_refill(game)
    return combo, total, points


def apply_move(game, r1, c1, r2, c2):
    """Swap, reject non-matching moves, or resolve the resulting cascades."""
    if game["game_over"]:
        return ("ERR GAME_OVER", None)
    if not (in_bounds(game, r1, c1) and in_bounds(game, r2, c2)):
        return ("ERR BAD_CELL", None)
    if abs(r1 - r2) + abs(c1 - c2) != 1:
        return ("ERR NOT_ADJ", None)
    board = game["board"]
    board[r1][c1], board[r2][c2] = board[r2][c2], board[r1][c1]
    if len(collect_matches(game)) == 0:
        board[r1][c1], board[r2][c2] = board[r2][c2], board[r1][c1]
        return ("ERR NO_MATCH", None)
    combo, blocks, points = resolve_cascades(game)
    game["moves"] -= 1
    game["moves_used"] += 1
    game["last_combo"] = combo
    level_up = False
    if game["score"] >= game["target"]:
        game["level"] += 1
        game["target"] *= 2
        game["moves"] += 20
        level_up = True
    if game["moves"] <= 0:
        game["moves"] = 0
        game["game_over"] = True
    result = {
        "combo": combo,
        "blocks": blocks,
        "points": points,
        "level_up": level_up,
    }
    return ("OK", result)
