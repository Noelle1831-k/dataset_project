"""LIFO snapshot history used for exact rollback of mutations."""

from store import Store


class History:
    """Stores complete roster snapshots before each successful mutation."""

    def __init__(self):
        self.snapshots = []

    def clear(self):
        self.snapshots = []

    def record(self, snapshot):
        self.snapshots.append(snapshot)

    def depth(self):
        return len(self.snapshots)

    def undo(self):
        if len(self.snapshots) == 0:
            return None
        return self.snapshots.pop()

    def peek(self):
        if not self.snapshots:
            return None
        return self.snapshots[-1]

    def trim(self, limit):
        """Retain the newest snapshots when a caller imposes a memory bound."""
        excess = len(self.snapshots) - limit
        while excess > 0:
            self.snapshots.pop(0)
            excess -= 1
        return self.depth()
