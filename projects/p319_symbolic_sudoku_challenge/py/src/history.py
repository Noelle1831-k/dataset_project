"""Bounded undo history and inverse state replay."""

from store import index_of, MAX_HISTORY


def clear_history(board):
    """Discard recorded mutations when a new puzzle is initialized."""
    board.history = []


def record(board, row, col, previous, current, kind):
    """Append one reversible mutation, evicting the oldest entry if bounded full."""
    if len(board.history) >= MAX_HISTORY:
        board.history.pop(0)
    move = (index_of(row, col), previous, current, kind)
    board.history.append(move)


def undo(board, count):
    """Restore up to count prior values and return the number actually undone."""
    done = 0
    while done < count and board.history:
        idx, previous, _current, _kind = board.history.pop()
        board.cells[idx] = previous
        board.undos += 1
        done += 1
    return done
