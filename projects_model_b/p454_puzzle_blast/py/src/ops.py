"""Stateful swap, cascade resolution, and undo policy for Puzzle Blast."""

from lexer import ParseError
from domain import GameState, find_matches, next_rand


def initial_state(width, height, colors, seed):
    """Build the deterministic starting board from the configured seed."""
    board = []
    rng = seed
    for _y in range(height):
        row = []
        for _x in range(width):
            rng = next_rand(rng)
            row.append((rng >> 8) % colors + 1)
        board.append(row)
    return GameState(width, height, colors, seed, rng, board)


def _validate_swap(state, x1, y1, x2, y2):
    """Apply adjacency and bounds policy before touching the board."""
    for x, y in ((x1, y1), (x2, y2)):
        if x < 0 or x >= state.width or y < 0 or y >= state.height:
            raise ParseError("ERR BOUNDS")
    if x1 == x2 and y1 == y2:
        raise ParseError("ERR SAME_CELL")
    if abs(x1 - x2) + abs(y1 - y2) != 1:
        raise ParseError("ERR NOT_ADJACENT")


def _refill(state):
    """Collapse occupied cells and pull deterministic colors from the LCG."""
    for x in range(state.width):
        write = state.height - 1
        for y in range(state.height - 1, -1, -1):
            value = state.board[y][x]
            if value != 0:
                state.board[write][x] = value
                write -= 1
        while write >= 0:
            state.rng = next_rand(state.rng)
            state.board[write][x] = (state.rng >> 8) % state.colors + 1
            write -= 1


def resolve(state):
    """Resolve match cascades and return removed cells, cascades, and gain."""
    cascades = 0
    removed_total = 0
    gain = 0
    while cascades < 64:
        marked = find_matches(state.board, state.width, state.height)
        if not marked:
            break
        cascades += 1
        colors = {}
        for x, y in marked:
            color = state.board[y][x]
            colors[color] = colors.get(color, 0) + 1
            state.board[y][x] = 0
        count = len(marked)
        removed_total += count
        gain += count * 10 + (cascades - 1) * 5
        for color, amount in colors.items():
            state.cleared[color] = state.cleared.get(color, 0) + amount
        _refill(state)
        state.total_cleared += count
        state.max_cascade = max(state.max_cascade, cascades)
    return removed_total, cascades, gain


def attempt_swap(state, coords, journal):
    """Validate, swap, resolve, and journal one successful player move."""
    x1, y1, x2, y2 = coords
    _validate_swap(state, x1, y1, x2, y2)
    before = state.clone()
    state.board[y1][x1], state.board[y2][x2] = (
        state.board[y2][x2], state.board[y1][x1],
    )
    if not find_matches(state.board, state.width, state.height):
        state.board = before.board
        return {"ok": False, "code": "ERR NO_MATCH"}
    journal.push(before)
    removed, cascades, gain = resolve(state)
    state.moves += 1
    state.score += gain
    state.gains.append(gain)
    return {
        "ok": True, "cleared": removed, "cascades": cascades, "gain": gain,
        "score": state.score, "level": state.score // 500 + 1,
    }


def undo(state, journal):
    """Pop the newest snapshot; return None when no move can be undone."""
    snapshot = journal.pop()
    return snapshot
