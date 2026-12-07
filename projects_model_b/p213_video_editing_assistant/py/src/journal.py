"""Bounded mutation history and snapshot rollback."""

from domain import MAX_JOURNAL


class JournalLog:
    """Stores pre-mutation registry snapshots."""

    def __init__(self, limit=MAX_JOURNAL):
        self.limit = limit
        self.history = []

    def record(self, snapshot):
        """Record pre-state, dropping the oldest entry when full."""
        if len(self.history) >= self.limit:
            self.history.pop(0)
        self.history.append([dict(clip) for clip in snapshot])

    def depth(self):
        """Number of currently available undo steps."""
        return len(self.history)

    def undo(self, steps):
        """Pop n steps and return the oldest restored snapshot."""
        if not self.history:
            raise ValueError("EMPTY")
        if steps < 1 or steps > len(self.history):
            raise ValueError("RANGE")
        target = len(self.history) - steps
        snapshot = self.history[target]
        self.history = self.history[:target]
        return snapshot

    def clear(self):
        """Discard all undo history."""
        self.history = []
