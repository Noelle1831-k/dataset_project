"""Aggregate board statistics and report formatting."""

from ranking import compute_fit


def _err(code):
    return "ERR " + code


def cmd_eval(store, tokens):
    if len(tokens) != 1:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    total = 0
    placed = 0
    correct = 0
    best = 0
    for piece in store.pieces.values():
        if piece.pr < 0:
            continue
        fit = compute_fit(store, piece)
        total += fit
        placed += 1
        if fit > best:
            best = fit
        if piece.pr == piece.trow and piece.pc == piece.tcol and piece.rot == piece.base:
            correct += 1
    return ["EVAL %d %d %d %d" % (total, placed, correct, best)]


def cmd_stats(store, tokens):
    if len(tokens) != 1:
        return [_err("ARGS")]
    if not store.initialized:
        return [_err("NO_BOARD")]
    fits = []
    correct = 0
    rot_counts = [0, 0, 0, 0]
    for piece in store.pieces.values():
        rot_counts[piece.rot] += 1
        if piece.pr < 0:
            continue
        fit = compute_fit(store, piece)
        fits.append(fit)
        if piece.pr == piece.trow and piece.pc == piece.tcol and piece.rot == piece.base:
            correct += 1
    fits.sort()
    placed = len(fits)
    if placed > 0:
        avg = sum(fits) // placed
        median = fits[(placed - 1) // 2]
        best = fits[-1]
        worst = fits[0]
    else:
        avg = 0
        median = 0
        best = 0
        worst = 0
    pairs = 0
    same = 0
    near = 0
    dirs = ((1, 0), (0, 1))
    for piece in store.pieces.values():
        if piece.pr < 0:
            continue
        for dr, dc in dirs:
            oid = store.occupant(piece.pr + dr, piece.pc + dc)
            if oid is None or oid == piece.pid:
                continue
            other = store.pieces.get(oid)
            if other is None:
                continue
            pairs += 1
            diff = abs(piece.tone - other.tone)
            if diff == 0:
                same += 1
            elif diff <= 5:
                near += 1
    lines = []
    lines.append("STATS pieces=%d placed=%d correct=%d avg=%d median=%d best=%d worst=%d" % (
        len(store.pieces), placed, correct, avg, median, best, worst))
    lines.append("EDGES pairs=%d same=%d near=%d" % (pairs, same, near))
    lines.append("ROT %d %d %d %d" % (rot_counts[0], rot_counts[1], rot_counts[2], rot_counts[3]))
    lines.append("END")
    return lines
