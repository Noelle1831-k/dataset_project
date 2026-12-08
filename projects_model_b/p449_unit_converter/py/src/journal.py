"""Snapshot history and deterministic rollback replay."""
from domain import MAX_JOURNAL


class JournalLog:
    """Bounded before-image log for state-changing operations."""

    def __init__(self):
        self.entries = []
        self.seq = 0

    def capture(self, repository, operation):
        """Record the pre-mutation state and advance the mutation sequence."""
        snapshot = repository.snapshot()
        self.seq += 1
        self.entries.append((self.seq, operation, snapshot))
        if len(self.entries) > MAX_JOURNAL:
            del self.entries[0]

    def rollback(self, repository, steps):
        """Restore the state before the requested number of mutations."""
        if steps < 1 or steps > len(self.entries):
            raise ValueError("NO_HISTORY")
        index = len(self.entries) - steps
        entry = self.entries[index]
        repository.restore(entry[2])
        del self.entries[index:]
        return steps, self.seq, repository.count()

    def depth(self):
        """Number of rollback points currently retained."""
        return len(self.entries)
