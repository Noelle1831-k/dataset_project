"""Transaction snapshots and rollback replay."""


class JournalLog:
    """A bounded-by-use stack of pre-mutation registry snapshots."""

    def __init__(self):
        self.entries = []

    def capture(self, snapshot):
        """Push a snapshot immediately before a successful mutation."""
        self.entries.append(snapshot)

    def depth(self):
        """Return the number of reversible mutations."""
        return len(self.entries)

    def can_rollback(self, steps):
        """Return whether enough history exists for the request."""
        return 0 < steps <= len(self.entries)

    def unwind(self, steps):
        """Pop the requested suffix and return its earliest snapshot."""
        start = len(self.entries) - steps
        snapshot = self.entries[start]
        del self.entries[start:]
        return snapshot

    def clear(self):
        """Discard all history, used only by complete state replacement."""
        self.entries = []
