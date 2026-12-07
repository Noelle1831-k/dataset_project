"""Bounded transaction journal with snapshot replay for undo operations."""

CAPACITY = 128


class JournalLog:
    """Stores pre-mutation snapshots in chronological order."""

    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.snapshots = []

    def size(self):
        """Return the number of currently replayable mutations."""
        return len(self.snapshots)

    def record(self, repository):
        """Capture state before a successful mutation."""
        if len(self.snapshots) >= self.capacity:
            self.snapshots.pop(0)
        self.snapshots.append(repository.snapshot())

    def rollback(self, n, repository):
        """Restore state from n mutations ago and discard that suffix."""
        if n < 1 or n > len(self.snapshots):
            return False
        repository.restore(self.snapshots[-n])
        del self.snapshots[-n:]
        return True
