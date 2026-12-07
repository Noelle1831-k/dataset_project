"""Snapshot history and deterministic rollback replay."""
from domain import MAX_HISTORY, DomainError
from registry import Registry


class JournalLog:
    """A linear version chain whose snapshot zero is the empty workspace."""

    def __init__(self):
        self.snapshots = [Registry()]

    @property
    def version(self):
        return len(self.snapshots) - 1

    def can_record(self):
        """Check whether another distinct version fits in the journal."""
        return len(self.snapshots) < MAX_HISTORY

    def record(self, registry):
        """Append a complete state snapshot after a successful mutation."""
        if not self.can_record():
            raise DomainError("FULL")
        self.snapshots.append(registry.clone())

    def restore(self, target):
        """Restore and return the snapshot at target, dropping later versions."""
        if target < 0 or target >= len(self.snapshots):
            raise DomainError("RANGE")
        restored = self.snapshots[target].clone()
        self.snapshots = self.snapshots[:target + 1]
        return restored
