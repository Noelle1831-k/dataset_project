"""Mutation journal and transactional rollback coordinator."""
from domain import DomainError


class JournalLog:
    """Stack of full-state snapshots taken before successful mutations."""
    def __init__(self, limit=2000):
        self.snapshots = []
        self.limit = limit

    def record(self, registry):
        """Capture current state before applying one state-changing command."""
        self.snapshots.append(registry.snapshot())
        if len(self.snapshots) > self.limit:
            self.snapshots.pop(0)

    def size(self):
        """Number of currently replayable commands."""
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore up to the requested number of prior states."""
        if not self.snapshots:
            raise DomainError("EMPTY")
        restored = 0
        while restored < steps and self.snapshots:
            registry.restore(self.snapshots.pop())
            restored += 1
        return restored
