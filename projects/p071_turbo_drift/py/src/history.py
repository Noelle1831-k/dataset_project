"""Undo stack recording and replay for drift snapshots."""

from parser import in_range, parse_int


def record_drift(store, car):
    snapshot = store.make_snapshot(car)
    store.push_snapshot(snapshot)
    return snapshot


def undo_depth(store):
    return len(store.history)


def cmd_undo(tokens, store):
    if not store.ready:
        return "ERR NO_INIT"
    if len(tokens) != 2:
        return "ERR SYNTAX"
    count = parse_int(tokens[1])
    if not in_range(count, 1, 100):
        return "ERR ARG"
    depth = undo_depth(store)
    if count > depth:
        return "ERR UNDO"
    restored = None
    for _ in range(count):
        restored = store.history.pop()
        store.restore(restored)
    return "OK UNDO n=%d seq=%d pos=%d score=%d" % (
        count, store.seq, store.pos, store.score)
