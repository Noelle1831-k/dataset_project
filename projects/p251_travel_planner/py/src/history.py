"""Bounded undo journal recording mutations and replaying inverse changes."""

from store import HISTORY_LIMIT


def record(store, op, before, after):
    """Append one mutation entry, dropping the oldest beyond the limit."""
    store.history.append({"op": op, "before": before, "after": after})
    overflow = len(store.history) - HISTORY_LIMIT
    while overflow > 0:
        del store.history[0]
        overflow -= 1


def depth(store):
    return len(store.history)


def cmd_undo(store, args):
    """Revert the newest mutation; ADD drops, UPD/DEL restore a snapshot."""
    if len(args) != 0:
        return ["ERR ARGS"]
    if len(store.history) == 0:
        return ["ERR NO_UNDO"]
    entry = store.history.pop()
    op = entry["op"]
    live = entry["after"] if entry["after"] is not None else entry["before"]
    leg_id = live["id"]
    if op == "ADD":
        store.drop(leg_id)
    else:
        restored = dict(entry["before"])
        store.put(restored)
    return ["OK UNDO " + op + " " + leg_id]
