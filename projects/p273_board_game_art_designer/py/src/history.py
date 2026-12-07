"""Bounded undo stack holding complete pre-mutation state snapshots."""

from store import MAX_HISTORY


class History:
    def __init__(self):
        self.snapshots = []

    def size(self):
        return len(self.snapshots)

    def is_empty(self):
        return len(self.snapshots) == 0

    def remaining(self):
        return len(self.snapshots)

    def push(self, snapshot):
        if len(self.snapshots) >= MAX_HISTORY:
            self.snapshots.pop(0)
        self.snapshots.append(snapshot)

    def pop(self):
        if not self.snapshots:
            return None
        return self.snapshots.pop()

    def clear(self):
        self.snapshots = []
