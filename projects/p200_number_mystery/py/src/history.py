"""Undo stack: records inverse operations for every mutating command."""

from store import MAX_UNDO


def push(store, kind, lid, snap):
    """Append one inverse entry, evicting the oldest beyond MAX_UNDO."""
    if len(store.history) >= MAX_UNDO:
        del store.history[0]
    store.history.append({"kind": kind, "id": lid, "snap": snap})


def depth(store):
    return len(store.history)


def peek(store):
    if len(store.history) == 0:
        return None
    return store.history[-1]


def undo(store, toks):
    """Replay the inverse of the most recent mutation."""
    if len(toks) != 1:
        return ["ERR SYNTAX"]
    if depth(store) == 0:
        return ["ERR NO_UNDO"]
    entry = store.history.pop()
    kind = entry["kind"]
    lid = entry["id"]
    if kind == "LEVEL":
        store.remove(lid)
        return ["UNDO LEVEL %s" % lid]
    level = store.get(lid)
    if level is None:
        return ["ERR NO_LEVEL"]
    level.restore(entry["snap"])
    if kind == "ANSWER":
        return ["UNDO ANSWER %s" % lid]
    return ["UNDO HINT %s" % lid]


def reset(store):
    """Drop the whole stack, used when the engine is reinitialised."""
    store.history = []
    return True
