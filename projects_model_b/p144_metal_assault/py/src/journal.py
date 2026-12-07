"""Transaction journal holding pre-mutation squad snapshots."""


class JournalLog:
    """LIFO history used by the ROLLBACK command."""

    def __init__(self):
        self.records = []

    def clear(self):
        """Discard every historical snapshot."""
        self.records = []

    def record(self, repo):
        """Record state immediately before a successful mutation."""
        self.records.append((repo.capacity, repo.snapshot()))

    def remaining(self):
        """Number of still-available undo steps."""
        return len(self.records)

    def undo(self, repo, steps):
        """Restore up to the requested number of prior states."""
        actual = min(steps, len(self.records))
        for _ in range(actual):
            capacity, snap = self.records.pop()
            repo.capacity = capacity
            repo.restore(snap)
        return actual
