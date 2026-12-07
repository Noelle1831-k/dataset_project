"""Undo journal holding detached world snapshots and a history cursor."""


class Journal:
    """Snapshot history with non-destructive cursor movement."""

    def __init__(self):
        self.snapshots = []
        self.cursor = -1

    def reset(self, snapshot):
        """Start a fresh history rooted at the supplied snapshot."""
        self.snapshots = [snapshot]
        self.cursor = 0

    def record(self, snapshot):
        """Append a successful mutation and discard abandoned future states."""
        if self.cursor < len(self.snapshots) - 1:
            self.snapshots = self.snapshots[:self.cursor + 1]
        self.snapshots.append(snapshot)
        self.cursor = len(self.snapshots) - 1

    def available(self):
        """Number of rollback steps currently possible."""
        return self.cursor

    def undo(self, steps):
        """Move back by steps and return the restored snapshot."""
        if not self.snapshots:
            return None, "EMPTY"
        if steps < 1 or steps > self.cursor:
            return None, "RANGE"
        self.cursor -= steps
        return self.snapshots[self.cursor], None
