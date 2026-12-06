"""Undo stack replay: rolling back recorded layer snapshots."""

from parser import parse_in_range
from store import MAX_HISTORY


def history_depth(store):
    return len(store.history)


def record_transition(store, lid, layer):
    return store.record("layer" if layer is not None else "absent", lid, layer)


def undo(store, steps):
    applied = 0
    limit = steps if steps < MAX_HISTORY else MAX_HISTORY
    while applied < limit and len(store.history) > 0:
        entry = store.history.pop()
        store.restore(entry["lid"], entry["layer"])
        applied += 1
    return "UNDO " + str(applied) + " " + str(len(store.history))


def handle_undo(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    code, steps = parse_in_range(args[0], 1, 1000)
    if code is not None:
        return "ERR " + code
    return undo(store, steps)


def prune(store):
    while len(store.history) > MAX_HISTORY:
        store.history.pop(0)
    return len(store.history)
