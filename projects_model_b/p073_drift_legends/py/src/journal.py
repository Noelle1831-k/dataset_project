"""Transaction snapshots and rollback replay for registry mutations."""
from registry import Repository


class JournalLog:
    """LIFO history of complete registry states before each mutation."""

    def __init__(self):
        self.entries = []

    def record(self, operation, repository):
        """Capture a pre-mutation snapshot and label its operation."""
        self.entries.append({"operation": operation, "state": repository.snapshot()})

    def depth(self):
        """Number of replayable snapshots."""
        return len(self.entries)

    def rollback(self, repository, steps):
        """Restore up to `steps` snapshots; return the applied count."""
        applied = 0
        while applied < steps and self.entries:
            entry = self.entries.pop()
            repository.restore(entry["state"])
            applied += 1
        return applied


def history_window(journal):
    """Expose a compact history view for diagnostics and tests."""
    return [entry["operation"] for entry in journal.entries[-8:]]
