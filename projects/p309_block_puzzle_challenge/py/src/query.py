"""Filtering and read-only views: grid dump, cell probe, piece extents."""

from parser import parse_int
from store import piece_cells


def mask_line(state, row):
    parts = []
    for c in range(state.size):
        if state.grid[row][c] != 0:
            parts.append("#")
        else:
            parts.append(".")
    return "".join(parts)


def cmd_state(state, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    if not state.has_game:
        return ["ERR NO_GAME"]
    lines = ["GRID %d" % state.size]
    for r in range(state.size):
        lines.append("ROW %d %s" % (r, mask_line(state, r)))
    filled = 0
    for r in range(state.size):
        for c in range(state.size):
            if state.grid[r][c] != 0:
                filled += 1
    active = 1 if state.active else 0
    lines.append(
        "STATE size=%d score=%d steps=%d filled=%d game=%d active=%d"
        % (state.size, state.score, state.steps, filled, state.game_id, active)
    )
    return lines


def cmd_cell(state, args):
    if not state.has_game:
        return ["ERR NO_GAME"]
    if len(args) != 2:
        return ["ERR ARGS"]
    row = parse_int(args[0])
    col = parse_int(args[1])
    if row is None or col is None:
        return ["ERR ARGS"]
    if row < 0 or col < 0 or row >= state.size or col >= state.size:
        return ["ERR RANGE"]
    value = 1 if state.grid[row][col] != 0 else 0
    return ["CELL %d %d %d" % (row, col, value)]


def piece_span(index):
    cells = piece_cells(index)
    height = 0
    width = 0
    for cell in cells:
        if cell[0] > height:
            height = cell[0]
        if cell[1] > width:
            width = cell[1]
    return height + 1, width + 1
