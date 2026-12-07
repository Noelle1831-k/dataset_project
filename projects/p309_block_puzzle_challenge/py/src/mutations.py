"""Create / place / finish state transitions with invariant checks."""

from parser import parse_int
from query import piece_span
from store import begin_game, offer_index, piece_cells, piece_name


def finish_game(state):
    if state.active and state.steps > 0:
        state.leaderboard.append(
            {"game": state.game_id, "score": state.score, "steps": state.steps}
        )
    state.active = False


def cmd_init(state, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    size = parse_int(args[0])
    if size is None:
        return ["ERR ARGS"]
    if size < 6 or size > 10:
        return ["ERR RANGE"]
    if state.has_game:
        finish_game(state)
    begin_game(state, size)
    return ["INIT size=%d game=%d" % (state.size, state.game_id)]


def cmd_offer(state, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    if not state.has_game or not state.active:
        return ["ERR NO_GAME"]
    lines = []
    for slot in range(3):
        index = offer_index(state, slot)
        cells = piece_cells(index)
        parts = []
        for cell in cells:
            parts.append("%d,%d" % (cell[0], cell[1]))
        lines.append("PIECE %d %s %s" % (slot, piece_name(index), ";".join(parts)))
    lines.append("END OFFERS")
    return lines


def clear_lines(state):
    size = state.size
    rows_full = []
    for r in range(size):
        filled = True
        for c in range(size):
            if state.grid[r][c] == 0:
                filled = False
                break
        if filled:
            rows_full.append(r)
    cols_full = []
    for c in range(size):
        filled = True
        for r in range(size):
            if state.grid[r][c] == 0:
                filled = False
                break
        if filled:
            cols_full.append(c)
    removed = 0
    for r in rows_full:
        for c in range(size):
            if state.grid[r][c] != 0:
                state.grid[r][c] = 0
                removed += 1
    for c in cols_full:
        for r in range(size):
            if state.grid[r][c] != 0:
                state.grid[r][c] = 0
                removed += 1
    return rows_full, cols_full, removed


def cmd_place(state, args, snapshot):
    if not state.has_game or not state.active:
        return ["ERR NO_GAME"]
    if len(args) != 3:
        return ["ERR ARGS"]
    slot = parse_int(args[0])
    row = parse_int(args[1])
    col = parse_int(args[2])
    if slot is None or row is None or col is None:
        return ["ERR ARGS"]
    if slot < 0 or slot >= 3:
        return ["ERR NO_OFFER"]
    index = offer_index(state, slot)
    cells = piece_cells(index)
    height, width = piece_span(index)
    if row < 0 or col < 0 or row + height > state.size or col + width > state.size:
        return ["ERR RANGE"]
    for cell in cells:
        if state.grid[row + cell[0]][col + cell[1]] != 0:
            return ["ERR OVERLAP"]
    snapshot(state)
    for cell in cells:
        state.grid[row + cell[0]][col + cell[1]] = 1
    rows_full, cols_full, removed = clear_lines(state)
    lines = len(rows_full) + len(cols_full)
    gain = len(cells) + lines * (10 * state.size) + lines * lines * 3
    state.score += gain
    state.steps += 1
    state.seq_pos += 1
    out = [
        "PLACED rows=%d cols=%d gain=%d score=%d steps=%d"
        % (len(rows_full), len(cols_full), gain, state.score, state.steps)
    ]
    filled = 0
    for r in range(state.size):
        for c in range(state.size):
            if state.grid[r][c] != 0:
                filled += 1
    if filled >= state.size * state.size:
        finish_game(state)
        out.append("GAMEOVER game=%d score=%d" % (state.game_id, state.score))
    return out
