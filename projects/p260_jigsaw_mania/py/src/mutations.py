"""State transitions for place / rotate / reset with invariant checks."""

from store import EMPTY_ID


def do_place(board, history, pid, row, col, rot):
    """Place a piece. Returns (ok, payload) where payload is a tuple or error."""
    piece = board.get_piece(pid)
    if piece is None:
        return False, "UNKNOWN_ID"
    idx = board.index_of(row, col)
    if idx < 0:
        return False, "RANGE"
    owner = board.slots[idx]
    if owner != EMPTY_ID and owner != pid:
        return False, "OCCUPIED"
    old_state = (piece.placed, piece.rot)
    board.attach(pid, row, col)
    piece.rot = rot
    if piece.locked == 0 and piece.is_correct():
        piece.locked = 1
    history.record_place(pid, old_state)
    return True, (pid, row, col, rot)


def do_rotate(board, history, pid, delta):
    """Rotate a piece by a signed delta, normalized into 0..270."""
    piece = board.get_piece(pid)
    if piece is None:
        return False, "UNKNOWN_ID"
    old_rot = piece.rot
    new_rot = (old_rot + delta) % 360
    piece.rot = new_rot
    if piece.locked == 0 and piece.is_correct():
        piece.locked = 1
    history.record_rotate(pid, old_rot)
    return True, (pid, new_rot)


def do_hint(board, history, pid):
    """Report whether a piece is currently correct; records an inverse."""
    piece = board.get_piece(pid)
    if piece is None:
        return False, "UNKNOWN_ID"
    flag = 1 if piece.is_correct() else 0
    history.record_hint(pid)
    return True, (pid, flag)


def do_init(history, rows, cols, store_mod):
    """Rebuild the board and reset history; returns the new board."""
    history.clear()
    return store_mod.Board(rows, cols)


def reverse_place(board, pid, old_state):
    """Inverse of a place: restore the previous slot and rotation."""
    piece = board.get_piece(pid)
    if piece is None:
        return
    old_slot, old_rot = old_state
    if piece.placed >= 0:
        board.slots[piece.placed] = EMPTY_ID
    piece.placed = old_slot
    piece.rot = old_rot
    if old_slot >= 0:
        board.slots[old_slot] = pid
    recompute_lock(piece)


def reverse_rotate(board, pid, old_rot):
    """Inverse of a rotate: restore the recorded orientation."""
    piece = board.get_piece(pid)
    if piece is None:
        return
    piece.rot = old_rot
    recompute_lock(piece)


def recompute_lock(piece):
    """Locks are advisory flags kept in sync with correctness."""
    if piece.is_correct():
        piece.locked = 1
    else:
        piece.locked = 0
