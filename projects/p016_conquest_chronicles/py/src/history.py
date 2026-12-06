"""Undo stack storing complete pre-mutation empire snapshots."""

from store import MAX_HISTORY


def record(store):
    if len(store.history) >= MAX_HISTORY:
        del store.history[0]
    store.history.append(store.snapshot())


def undo(store, steps):
    if steps <= 0:
        return -1
    available = len(store.history)
    if available == 0:
        return 0
    steps = min(steps, MAX_HISTORY)
    actual = steps if steps < available else available
    snapshot = store.history[-actual]
    store.restore(snapshot)
    del store.history[-actual:]
    return actual


def history_size(store):
    return len(store.history)
