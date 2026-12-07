"""Bounded undo stack using complete pre-mutation snapshots."""

import store

HISTORY_LIMIT = 64


class History:
    def __init__(self):
        self.snapshots = []

    def depth(self):
        return len(self.snapshots)

    def has_undo(self):
        return len(self.snapshots) > 0

    def _drop_oldest(self):
        if self.snapshots:
            self.snapshots.pop(0)

    def push(self, saved):
        if len(self.snapshots) >= HISTORY_LIMIT:
            self._drop_oldest()
        self.snapshots.append(saved)
        return len(self.snapshots)

    def undo(self, state):
        if not self.has_undo():
            return None
        saved = self.snapshots.pop()
        store.restore(state, saved)
        return len(self.snapshots)
