"""Filtering, range scans and predicate matching over the piece set."""

from parser import parse_int
from ranking import compute_fit


def _err(code):
    return "ERR " + code


def piece_line(piece):
    return "PIECE %s %d %d %d %d %d %d %d" % (
        piece.pid, piece.trow, piece.tcol, piece.base,
        piece.rot, piece.tone, piece.pr, piece.pc)


def sort_by_id(items):
    return sorted(items, key=lambda piece: piece.pid)


def cmd_list(store, tokens):
    if len(tokens) != 2:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    mode = tokens[1]
    if mode == "ALL":
        chosen = list(store.pieces.values())
    elif mode == "PLACED":
        chosen = [p for p in store.pieces.values() if p.pr >= 0]
    elif mode == "UNPLACED":
        chosen = [p for p in store.pieces.values() if p.pr < 0]
    else:
        return [_err("MODE")]
    chosen = sort_by_id(chosen)
    lines = [piece_line(p) for p in chosen]
    lines.append("END %d" % len(chosen))
    return lines


def query_tone(store, tokens):
    if len(tokens) != 4:
        return [_err("ARGS")]
    lo = parse_int(tokens[2])
    hi = parse_int(tokens[3])
    if lo is None or hi is None:
        return [_err("ARGS")]
    if lo < 0 or lo > 99 or hi < 0 or hi > 99 or lo > hi:
        return [_err("RANGE")]
    chosen = [p for p in store.pieces.values() if lo <= p.tone <= hi]
    chosen = sort_by_id(chosen)
    lines = [piece_line(p) for p in chosen]
    lines.append("END %d" % len(chosen))
    return lines


def query_row(store, tokens):
    if len(tokens) != 3:
        return [_err("ARGS")]
    row = parse_int(tokens[2])
    if row is None:
        return [_err("ARGS")]
    if row < 0 or row >= store.rows:
        return [_err("RANGE")]
    chosen = [p for p in store.pieces.values() if p.trow == row]
    chosen = sort_by_id(chosen)
    lines = [piece_line(p) for p in chosen]
    lines.append("END %d" % len(chosen))
    return lines


def query_fit(store, tokens):
    if len(tokens) != 3:
        return [_err("ARGS")]
    minimum = parse_int(tokens[2])
    if minimum is None:
        return [_err("ARGS")]
    rows = []
    for piece in store.pieces.values():
        fit = compute_fit(store, piece)
        if fit >= minimum:
            rows.append((fit, piece.pid))
    rows.sort(key=lambda entry: (-entry[0], entry[1]))
    lines = ["PIECE %s %d" % (pid, fit) for fit, pid in rows]
    lines.append("END %d" % len(rows))
    return lines


def query_slot(store, tokens):
    if len(tokens) != 4:
        return [_err("ARGS")]
    row = parse_int(tokens[2])
    col = parse_int(tokens[3])
    if row is None or col is None:
        return [_err("ARGS")]
    if row < 0 or row >= store.rows or col < 0 or col >= store.cols:
        return [_err("RANGE")]
    oid = store.occupant(row, col)
    if oid is None:
        return ["SLOT %d %d -" % (row, col)]
    return ["SLOT %d %d %s" % (row, col, oid)]


def cmd_query(store, tokens):
    if len(tokens) < 2:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    mode = tokens[1]
    if mode == "TONE":
        return query_tone(store, tokens)
    if mode == "ROW":
        return query_row(store, tokens)
    if mode == "FIT":
        return query_fit(store, tokens)
    if mode == "SLOT":
        return query_slot(store, tokens)
    return [_err("MODE")]
