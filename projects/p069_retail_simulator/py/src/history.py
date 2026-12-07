"""Bounded snapshot stack for undoable retail mutations."""

from parser import MAX_HISTORY
from store import make_snapshot, restore_snapshot


def trim_history(history):
    while len(history) >= MAX_HISTORY:
        history.pop(0)


def record_snapshot(store):
    if not store["ready"]:
        return
    trim_history(store["history"])
    store["history"].append(make_snapshot(store))


def history_depth(store):
    depth = 0
    for _ in store["history"]:
        depth += 1
    return depth


def undo_last(store, count):
    depth = history_depth(store)
    if count < 1 or count > depth:
        return "ERR_HISTORY"
    reverted = 0
    history = store["history"]
    while reverted < count:
        snap = history.pop()
        restore_snapshot(store, snap)
        reverted += 1
    return ""
