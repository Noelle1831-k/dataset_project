"""Layered snapshot undo stack."""


class History:
    def __init__(self):
        self.snapshots = []

    def record(self, store):
        self.snapshots.append(store.snapshot())

    def can_undo(self):
        return len(self.snapshots) > 0

    def undo(self, store):
        if not self.can_undo():
            return False
        snapshot = self.snapshots.pop()
        store.restore(snapshot)
        return True

    def discard(self):
        if self.snapshots:
            self.snapshots.pop()

    def depth(self):
        return len(self.snapshots)

    def clear(self):
        self.snapshots = []
