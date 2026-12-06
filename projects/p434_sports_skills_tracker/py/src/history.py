"""Undo journal holding cloned snapshots of prior skill state."""

from store import MAX_HISTORY


class Snapshot:
    def __init__(self, existed, prev):
        self.existed = existed
        self.prev = prev


def depth(store):
    return len(store.history)


def record(store, existed, prev):
    store.history.append(Snapshot(existed, prev))
    while len(store.history) > MAX_HISTORY:
        del store.history[0]


def undo(store):
    if len(store.history) == 0:
        return "ERR EMPTY"
    snap = store.history.pop()
    if snap.existed:
        idx = store.find_index(snap.prev.sid)
        if idx < 0:
            store.skills.append(snap.prev)
        else:
            store.skills[idx] = snap.prev
    else:
        idx = store.find_index(snap.prev.sid)
        if idx >= 0:
            store.remove_at(idx)
    return "OK UNDO %d" % len(store.history)
