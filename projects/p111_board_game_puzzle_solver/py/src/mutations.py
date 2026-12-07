"""State transitions for INIT, SET and CLICK with strict validation."""

import store


def do_init(board, hist, stats, rows, cols):
    if not store.dims_ok(rows, cols):
        return "ERR DIM"
    board.init(rows, cols)
    hist.clear()
    stats.reset()
    return "OK INIT %d %d" % (rows, cols)


def do_set(board, hist, stats, r, c, value):
    if not board.active:
        return "ERR STATE"
    if not board.inside(r, c):
        return "ERR RANGE"
    if value < 0 or value > 1:
        return "ERR VALUE"
    prev = board.get(r, c)
    board.put(r, c, value)
    hist.record_set(r, c, prev)
    stats.sets += 1
    return "OK SET %d %d %d" % (r, c, value)


def do_click(board, hist, stats, r, c):
    if not board.active:
        return "ERR STATE"
    if not board.inside(r, c):
        return "ERR RANGE"
    board.press(r, c)
    hist.record_click(r, c)
    stats.presses += 1
    return "OK CLICK %d %d" % (r, c)


def do_undo(board, hist, stats):
    if not board.active:
        return "ERR STATE"
    kind = hist.undo(board)
    if kind is None:
        return "ERR EMPTY"
    stats.undos += 1
    return "OK UNDO %s" % kind
