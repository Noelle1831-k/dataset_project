"""Reversible action log and inverse replay for the UNDO command."""

from parser import parse_int


def _err(code):
    return "ERR " + code


def record(store, entry):
    """Push one already-applied transition onto the undo stack."""
    store.history.append(entry)


def undo_place(store, entry):
    piece = store.pieces.get(entry["pid"])
    if piece is None:
        return
    if piece.pr >= 0:
        store.unplace(piece)
    if entry["pr"] < 0:
        return
    if store.is_free(entry["pr"], entry["pc"]):
        store.place_at(piece, entry["pr"], entry["pc"])


def undo_one(store):
    """Reverse exactly one logged transition, newest first."""
    entry = store.history.pop()
    kind = entry["kind"]
    if kind == "add":
        store.detach(entry["pid"])
    elif kind == "place":
        undo_place(store, entry)
    elif kind == "turn":
        piece = store.pieces.get(entry["pid"])
        if piece is not None:
            piece.rot = entry["rot"]
    elif kind == "remove":
        store.restore_piece(entry["snap"])


def cmd_undo(store, tokens):
    if len(tokens) != 2:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    count = parse_int(tokens[1])
    if count is None:
        return [_err("ARGS")]
    if count < 1:
        return [_err("RANGE")]
    if not store.history:
        return [_err("NO_HISTORY")]
    steps = count
    if steps > len(store.history):
        steps = len(store.history)
    done = 0
    while done < steps:
        undo_one(store)
        done += 1
    return ["OK UNDO %d" % done]
