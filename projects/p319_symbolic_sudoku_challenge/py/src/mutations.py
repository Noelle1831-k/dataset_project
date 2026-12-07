"""State transitions for placing, clearing and hint-filling cells."""

from store import index_of
from query import has_conflict

OK = "OK"
NO_INIT = "NO_INIT"
BAD_ARGS = "BAD_ARGS"
RANGE = "RANGE"
GIVEN = "GIVEN"
CONFLICT = "CONFLICT"
EMPTY = "EMPTY"
COMPLETE = "COMPLETE"
NO_SOLUTION = "NO_SOLUTION"


def note_invalid(board):
    """Record a rejected domain operation without mutating the grid."""
    board.invalid += 1


def set_cell(board, row, col, symbol):
    """Place or replace a user symbol; return (code, previous_value)."""
    if not board.ready:
        return NO_INIT, 0
    if row < 1 or row > 9 or col < 1 or col > 9 or symbol < 1 or symbol > 9:
        note_invalid(board)
        return RANGE, 0
    idx = index_of(row, col)
    if board.givens[idx]:
        note_invalid(board)
        return GIVEN, 0
    if has_conflict(board.cells, idx, symbol):
        note_invalid(board)
        return CONFLICT, 0
    previous = board.cells[idx]
    board.cells[idx] = symbol
    board.moves += 1
    return OK, previous


def clear_cell(board, row, col):
    """Remove a non-given filled cell; return (code, removed_value)."""
    if not board.ready:
        return NO_INIT, 0
    if row < 1 or row > 9 or col < 1 or col > 9:
        note_invalid(board)
        return RANGE, 0
    idx = index_of(row, col)
    if board.givens[idx]:
        note_invalid(board)
        return GIVEN, 0
    previous = board.cells[idx]
    if previous == 0:
        note_invalid(board)
        return EMPTY, 0
    board.cells[idx] = 0
    board.moves += 1
    return OK, previous


def place_hint(board, row, col, symbol):
    """Apply a solver-provided value and count it as a hint mutation."""
    if not board.ready:
        return NO_INIT, 0
    idx = index_of(row, col)
    if board.givens[idx] or board.cells[idx] != 0:
        note_invalid(board)
        return CONFLICT, 0
    previous = board.cells[idx]
    board.cells[idx] = symbol
    board.moves += 1
    board.hints += 1
    return OK, previous
