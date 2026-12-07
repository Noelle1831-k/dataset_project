"""Bounded undo stack holding complete snapshots and command labels."""

from store import clone_store

HISTORY_LIMIT = 200


class History:
    def __init__(self):
        self.entries = []

    def record(self, store, operation):
        snapshot = clone_store(store)
        self.entries.append((operation, snapshot))
        while len(self.entries) > HISTORY_LIMIT:
            self.entries.pop(0)

    def undo(self, store):
        if len(self.entries) == 0:
            return None
        operation, snapshot = self.entries.pop()
        store.series = snapshot.series
        return operation

    def depth(self):
        return len(self.entries)

    def clear(self):
        self.entries.clear()
