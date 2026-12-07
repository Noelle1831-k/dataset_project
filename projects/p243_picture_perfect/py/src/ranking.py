"""Deterministic fitness evaluation and multi-key top-K ranking."""

from parser import parse_int


def _err(code):
    return "ERR " + code


def compute_fit(store, piece):
    """Integer fitness of a tile: placement + orientation + neighbour tones."""
    if piece.pr < 0:
        return 0
    dist = abs(piece.pr - piece.trow) + abs(piece.pc - piece.tcol)
    pos = 40 - 8 * dist
    if pos < 0:
        pos = 0
    fit = pos
    if piece.rot == piece.base:
        fit += 20
    dirs = ((-1, 0), (1, 0), (0, -1), (0, 1))
    for dr, dc in dirs:
        nr = piece.pr + dr
        nc = piece.pc + dc
        if not store.in_bounds(nr, nc):
            continue
        oid = store.occupant(nr, nc)
        if oid is None or oid == piece.pid:
            continue
        other = store.pieces.get(oid)
        if other is None:
            continue
        diff = abs(piece.tone - other.tone)
        if diff == 0:
            fit += 10
        elif diff <= 5:
            fit += 4
    return fit


def cmd_fit(store, tokens):
    if len(tokens) != 2:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    piece = store.pieces.get(tokens[1])
    if piece is None:
        return [_err("NO_PIECE")]
    return ["FIT %s %d" % (piece.pid, compute_fit(store, piece))]


def cmd_rank(store, tokens):
    if len(tokens) != 2:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    limit = parse_int(tokens[1])
    if limit is None:
        return [_err("ARGS")]
    if limit < 1:
        return [_err("RANGE")]
    rows = []
    for piece in store.pieces.values():
        rows.append((compute_fit(store, piece), piece.pid))
    rows.sort(key=lambda entry: (-entry[0], entry[1]))
    if limit < len(rows):
        rows = rows[:limit]
    lines = []
    for index, entry in enumerate(rows):
        lines.append("RANK %d %s %d" % (index + 1, entry[1], entry[0]))
    lines.append("END %d" % len(rows))
    return lines
