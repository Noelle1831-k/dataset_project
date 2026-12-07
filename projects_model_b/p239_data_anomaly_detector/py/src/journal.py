"""Bounded transaction journal holding prior registry snapshots."""

JOURNAL_LIMIT = 100


class JournalEntry:
    """One operation label paired with the registry before that operation."""

    def __init__(self, operation, snapshot):
        self.operation = operation
        self.snapshot = snapshot

    def restore(self):
        """Return the operation name and a detached state copy."""
        return self.operation, self.snapshot.clone()


class JournalLog:
    """LIFO history with a fixed maximum depth."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.entries = []
        self.limit = limit

    def record(self, operation, snapshot):
        """Push a pre-operation snapshot, dropping the oldest overflow."""
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(JournalEntry(operation, snapshot))
        return len(self.entries)

    def rollback(self):
        """Pop the newest snapshot for restoration."""
        if not self.entries:
            return None
        entry = self.entries.pop()
        return entry.restore()

    def depth(self):
        """Return the number of restorable transactions."""
        return len(self.entries)

    def snapshot_operations(self):
        """List recorded operations without exposing mutable snapshots."""
        return [entry.operation for entry in self.entries]
