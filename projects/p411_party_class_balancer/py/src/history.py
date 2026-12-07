"""Undo stack storing inverse snapshots for successful mutations."""

from store import ClassRec


class Entry:
    __slots__ = ("action", "ident", "snapshot", "has_snapshot")

    def __init__(self, action, ident, snapshot, has_snapshot):
        self.action = action
        self.ident = ident
        self.snapshot = snapshot
        self.has_snapshot = has_snapshot


class History:
    def __init__(self):
        self.entries = []

    def push(self, action, rec, has_snapshot=True):
        snap = rec.copy() if has_snapshot and rec is not None else None
        self.entries.append(Entry(action, rec.id, snap, has_snapshot))

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()


def handle_undo(store, history):
    entry = history.pop()
    if entry is None:
        return "ERR EMPTY_HISTORY"
    if entry.action == "ADD":
        store.remove(entry.ident)
    else:
        store.put(entry.snapshot)
    return "OK UNDO {} {}".format(entry.action, entry.ident)
