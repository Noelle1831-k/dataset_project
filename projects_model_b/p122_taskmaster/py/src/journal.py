"""Snapshot journal with bounded mutation history and rollback replay."""

from lexer import LexError


class JournalLog:
    """Stores the initial state and one full snapshot per successful mutation."""

    def __init__(self, initial_snapshot):
        self.snapshots = [initial_snapshot]
        self.events = []

    def revision(self):
        return len(self.snapshots) - 1

    def record(self, snapshot, event):
        """Append a transaction and return the new revision number."""
        self.snapshots.append(snapshot)
        self.events.append(event)
        return self.revision()

    def rollback(self, steps):
        """Return the target snapshot after truncating the history suffix."""
        depth = self.revision()
        if depth == 0:
            raise LexError("EMPTY")
        if steps > depth:
            raise LexError("RANGE")
        target = depth - steps
        snapshot = self.snapshots[target]
        self.snapshots = self.snapshots[:target + 1]
        self.events = self.events[:target]
        return snapshot, target
