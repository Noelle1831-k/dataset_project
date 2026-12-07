"""Board state transitions: token placement and energy-budgeted movement."""

from parser import in_board
from parser import valid_value


def validate_place(board, r, c, value):
    """Return an error code for an illegal placement, or None when valid."""
    if not in_board(board.rows, board.cols, r, c):
        return "ERR RANGE"
    if not valid_value(value):
        return "ERR RANGE"
    if board.tok[r][c] != 0:
        return "ERR OCCUPIED"
    return None


def do_place(board, hist, r, c, value):
    """Place a collectible token on an empty in-bounds cell."""
    err = validate_place(board, r, c, value)
    if err is not None:
        return err
    hist.push(board)
    board.tok[r][c] = value
    board.placed += 1
    return "OK PLACE %d %d %d" % (r, c, value)


def validate_move(board, dr, dc):
    """Return an error code for an illegal step, or None when valid."""
    if dr < -1 or dr > 1 or dc < -1 or dc > 1:
        return "ERR STEP"
    span = abs(dr) + abs(dc)
    if span != 1:
        return "ERR STEP"
    nr = board.pr + dr
    nc = board.pc + dc
    if not in_board(board.rows, board.cols, nr, nc):
        return "ERR RANGE"
    return None


def collect_token(board, r, c):
    """Harvest a token sitting on the given cell and score its value."""
    if board.tok[r][c] == 0:
        return 0
    gained = board.tok[r][c]
    board.tok[r][c] = 0
    board.score += gained
    board.collected += 1
    return gained


def do_move(board, hist, dr, dc):
    """Move one Manhattan step, paying the destination cell cost."""
    err = validate_move(board, dr, dc)
    if err is not None:
        return err
    nr = board.pr + dr
    nc = board.pc + dc
    cost = board.cost[nr][nc]
    if board.energy < cost:
        return "ERR ENERGY"
    hist.push(board)
    board.energy -= cost
    board.turn += 1
    board.pr = nr
    board.pc = nc
    board.vis[nr][nc] = 1
    collect_token(board, nr, nc)
    return "OK MOVE %d %d %d %d" % (nr, nc, board.energy, board.score)


def mission_complete(board):
    """A scenario is complete once at least one token exists and all are taken."""
    if board.placed <= 0:
        return False
    return board.collected >= board.placed
