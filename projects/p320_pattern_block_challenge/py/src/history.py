"""Undo stack: successful actions are replayed backwards from snapshots."""

from store import clear_piece, find_piece, mark_piece

ACTION_ADD = 1
ACTION_PLACE = 2
ACTION_REMOVE = 3


def record_action(state, kind, before):
    state.history.append((kind, before.clone()))


def _undo_place(state, before):
    piece = find_piece(state, before.id)
    if piece is None:
        return False
    clear_piece(state, piece)
    piece.x = before.x
    piece.y = before.y
    piece.rot = before.rot
    piece.placed = before.placed
    if piece.placed:
        mark_piece(state, piece)
    return True


def _undo_remove(state, before):
    restored = before.clone()
    state.pieces[restored.id] = restored
    if restored.placed:
        mark_piece(state, restored)
    return True


def undo_one(state):
    if not state.history:
        return False
    kind, before = state.history.pop()
    if kind == ACTION_ADD:
        piece = find_piece(state, before.id)
        if piece is None:
            return False
        clear_piece(state, piece)
        del state.pieces[before.id]
        return True
    if kind == ACTION_PLACE:
        return _undo_place(state, before)
    if kind == ACTION_REMOVE:
        return _undo_remove(state, before)
    return False


def undo_many(state, count):
    done = 0
    target = count
    if target > len(state.history):
        target = len(state.history)
    while done < target:
        if not undo_one(state):
            break
        done += 1
    return done
