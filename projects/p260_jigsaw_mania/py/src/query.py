"""Filtering, range scans and predicate matching queries."""

from store import EMPTY_ID


def query_slot(board, row, col):
    """Return the token shown at a board coordinate."""
    idx = board.index_of(row, col)
    if idx < 0:
        return False, "RANGE"
    owner = board.slots[idx]
    return True, (row, col, owner)


def query_piece(board, pid):
    """Project one piece's home slot, current slot and orientation."""
    piece = board.get_piece(pid)
    if piece is None:
        return False, "UNKNOWN_ID"
    payload = (pid, piece.home_r, piece.home_c, piece.rot, piece.placed)
    return True, payload


def query_correct(board):
    """Count currently correct placements."""
    return True, board.correct_count()


def query_empty(board):
    """Count still-vacant slots."""
    filled = board.placed_count()
    return True, board.total - filled


def query_row(board, row):
    """Filled-versus-capacity report for a single board row."""
    if row < 0 or row >= board.rows:
        return False, "RANGE"
    filled = 0
    col = 0
    while col < board.cols:
        if board.slots[row * board.cols + col] != EMPTY_ID:
            filled += 1
        col += 1
    return True, (row, filled, board.cols)


def query_col(board, col):
    """Filled-versus-capacity report for a single board column."""
    if col < 0 or col >= board.cols:
        return False, "RANGE"
    filled = 0
    row = 0
    while row < board.rows:
        if board.slots[row * board.cols + col] != EMPTY_ID:
            filled += 1
        row += 1
    return True, (col, filled, board.rows)


def scan_misrotated(board):
    """Collect ids of pieces sitting at home but wrongly rotated."""
    found = []
    for piece in board.pieces:
        if piece.placed < 0:
            continue
        if not piece.at_home(board.rows, board.cols):
            continue
        if piece.rot == 0:
            continue
        found.append(piece.pid)
    return found


def scan_neighbours(board, row, col):
    """Four-direction occupancy scan used by adjacency queries."""
    dirs = ((1, 0), (-1, 0), (0, 1), (0, -1))
    result = []
    for dr, dc in dirs:
        nr = row + dr
        nc = col + dc
        idx = board.index_of(nr, nc)
        if idx < 0:
            continue
        owner = board.slots[idx]
        result.append((nr, nc, owner))
    return result
