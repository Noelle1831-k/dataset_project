"""Bounded undo stack storing complete inverse snapshots."""
from store import MAX_HISTORY


class History:
    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.entries = []

    def record(self, action, snapshot):
        self.entries.append((action, snapshot))
        while len(self.entries) > self.limit:
            self.entries.pop(0)

    def undo(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        return len(self.entries)


def perform_undo(history, store):
    entry = history.undo()
    if entry is None:
        return "ERR NO_HISTORY"
    action, snapshot = entry
    store.restore(snapshot)
    return "OK UNDO " + action
