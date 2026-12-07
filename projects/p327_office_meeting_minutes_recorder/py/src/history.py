"""Bounded snapshot history used for deterministic rollback."""

import store

MAX_HISTORY = 64


class History:
    def __init__(self):
        self.snapshots = []

    def record(self, catalog):
        snapshot = store.clone_catalog(catalog)
        self.snapshots.append(snapshot)
        while len(self.snapshots) > MAX_HISTORY:
            self.snapshots.pop(0)

    def latest(self):
        if not self.snapshots:
            return None
        return self.snapshots[-1]

    def undo(self):
        snapshot = self.latest()
        if snapshot is None:
            return None
        self.snapshots.pop()
        return snapshot

    def depth(self):
        return len(self.snapshots)

    def clear(self):
        self.snapshots = []
