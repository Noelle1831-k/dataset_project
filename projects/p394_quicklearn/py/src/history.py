"""Bounded snapshot stack providing single-command undo."""

HISTORY_LIMIT = 32


class History:
    """Stores deep copies of the library before each successful mutation."""

    def __init__(self):
        self.snapshots = []

    def push(self, snapshot):
        """Record a pre-mutation snapshot, dropping the oldest when full."""
        self.snapshots.append([card.copy() for card in snapshot])
        if len(self.snapshots) > HISTORY_LIMIT:
            self.snapshots.pop(0)

    def pop(self):
        """Return the newest snapshot, or None when nothing can be undone."""
        if len(self.snapshots) == 0:
            return None
        return self.snapshots.pop()

    def depth(self):
        return len(self.snapshots)

    def clear(self):
        self.snapshots = []
