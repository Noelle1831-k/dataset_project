"""Snapshot journal supporting deterministic multi-step rollback."""
from registry import Repository


class JournalLog:
    """Stores the state preceding every successful mutation."""

    def __init__(self, repository):
        self.repository = repository
        self.entries = []

    def record(self, snapshot, label):
        """Append one undo record after a successful state change."""
        self.entries.append((label, snapshot))

    def depth(self):
        """Return the number of revertible operations."""
        return len(self.entries)

    def rollback(self, steps):
        """Restore the state before the requested number of operations."""
        if len(self.entries) == 0:
            return 0, "NO_HISTORY"
        count = min(steps, len(self.entries))
        target = len(self.entries) - count
        snapshot = self.entries[target][1]
        self.repository.restore(snapshot)
        del self.entries[target:]
        return count, None

    def labels(self):
        """Return recent operation labels for diagnostics and tests."""
        return [entry[0] for entry in self.entries]


def make_journal(repository):
    """Build a journal bound to a repository."""
    return JournalLog(repository)
