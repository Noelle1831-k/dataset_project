"""Create, place, rotate and delete transitions with invariant checks."""

from parser import is_ident, parse_int, parse_range
from store import Piece
from history import record


def _err(code):
    return "ERR " + code


def cmd_init(store, tokens):
    if len(tokens) != 3:
        return [_err("ARGS")]
    rows = parse_int(tokens[1])
    cols = parse_int(tokens[2])
    if rows is None or cols is None:
        return [_err("ARGS")]
    if rows < 1 or rows > 12 or cols < 1 or cols > 12:
        return [_err("RANGE")]
    store.reset()
    store.rows = rows
    store.cols = cols
    store.initialized = True
    store.init_count = 1
    return ["OK INIT %d %d" % (rows, cols)]


def cmd_add(store, tokens):
    if len(tokens) != 6:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    pid = tokens[1]
    if not is_ident(pid):
        return [_err("ARGS")]
    trow = parse_int(tokens[2])
    tcol = parse_int(tokens[3])
    rot = parse_int(tokens[4])
    tone = parse_int(tokens[5])
    if trow is None or tcol is None or rot is None or tone is None:
        return [_err("ARGS")]
    if trow < 0 or trow >= store.rows or tcol < 0 or tcol >= store.cols:
        return [_err("RANGE")]
    if rot < 0 or rot > 3 or tone < 0 or tone > 99:
        return [_err("RANGE")]
    if pid in store.pieces:
        return [_err("DUP_ID")]
    if len(store.pieces) >= store.capacity():
        return [_err("FULL")]
    piece = Piece(pid, trow, tcol, rot, tone)
    store.attach(piece)
    record(store, {"kind": "add", "pid": pid})
    return ["OK ADD " + pid]


def cmd_place(store, tokens):
    if len(tokens) != 4:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    pid = tokens[1]
    row = parse_int(tokens[2])
    col = parse_int(tokens[3])
    if row is None or col is None:
        return [_err("ARGS")]
    if row < 0 or row >= store.rows or col < 0 or col >= store.cols:
        return [_err("RANGE")]
    piece = store.pieces.get(pid)
    if piece is None:
        return [_err("NO_PIECE")]
    if piece.pr == row and piece.pc == col:
        return ["OK PLACE %s %d %d" % (pid, row, col)]
    other = store.occupant(row, col)
    if other is not None and other != pid:
        return [_err("SLOT_TAKEN")]
    record(store, {"kind": "place", "pid": pid, "pr": piece.pr, "pc": piece.pc,
                   "rot": piece.rot, "base": piece.base})
    store.unplace(piece)
    store.place_at(piece, row, col)
    return ["OK PLACE %s %d %d" % (pid, row, col)]


def cmd_turn(store, tokens):
    if len(tokens) != 3:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    pid = tokens[1]
    q = parse_int(tokens[2])
    if q is None:
        return [_err("ARGS")]
    if q < -3 or q > 3:
        return [_err("RANGE")]
    piece = store.pieces.get(pid)
    if piece is None:
        return [_err("NO_PIECE")]
    if q == 0:
        return ["OK TURN %s %d" % (pid, piece.rot)]
    record(store, {"kind": "turn", "pid": pid, "rot": piece.rot,
                   "pr": piece.pr, "pc": piece.pc})
    piece.rot = (piece.rot + q) % 4
    return ["OK TURN %s %d" % (pid, piece.rot)]


def cmd_remove(store, tokens):
    if len(tokens) != 2:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    pid = tokens[1]
    piece = store.pieces.get(pid)
    if piece is None:
        return [_err("NO_PIECE")]
    snap = piece.snapshot()
    store.detach(pid)
    record(store, {"kind": "remove", "pid": pid, "snap": snap})
    return ["OK REMOVE " + pid]
