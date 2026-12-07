"""Undo journal: inverse operations for every committed mutation."""

from parser import HISTORY_CAP


def record(store, kind, event):
    """Append an inverse step, dropping the oldest entry at capacity."""
    if len(store.history) >= HISTORY_CAP:
        store.history.pop(0)
    store.history.append((kind, event.clone()))


def depth(store):
    return len(store.history)


def undo(store):
    """Replay one inverse step; returns the affected event or None."""
    if len(store.history) == 0:
        return None
    kind, event = store.history.pop()
    if kind == "remove":
        store.remove(event.eid)
    else:
        store.replace(event)
    return event


def clear(store):
    store.history = []
