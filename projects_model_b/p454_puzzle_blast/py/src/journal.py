"""Bounded transaction history used to replay pre-move snapshots."""


class JournalLog:
    """A last-in-first-out collection of complete GameState snapshots."""

    def __init__(self, limit=256):
        self.limit = limit
        self.entries = []

    def push(self, snapshot):
        """Record a pre-move snapshot, discarding the oldest overflow entry."""
        self.entries.append(snapshot)
        if len(self.entries) > self.limit:
            del self.entries[0]

    def pop(self):
        """Return the latest snapshot, or None when the journal is empty."""
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        """Expose the number of retained undo checkpoints."""
        return len(self.entries)

    def clear(self):
        """Reset history on INIT or other full game replacement."""
        self.entries = []
