"""Snapshot journal providing bounded rollback and redo truncation."""

from domain import DomainError


class JournalLog:
    """A cursor over immutable store snapshots."""

    def __init__(self):
        self.snapshots = []
        self.cursor = -1

    def reset(self, state, registry):
        """Install the INIT baseline as the sole replay point."""
        self.snapshots = [(state.clone(), registry.clone())]
        self.cursor = 0

    def commit(self, state, registry):
        """Append a state after mutation, discarding any redo branch."""
        del self.snapshots[self.cursor + 1:]
        self.snapshots.append((state.clone(), registry.clone()))
        self.cursor = len(self.snapshots) - 1

    def rollback(self, steps):
        """Move backwards by steps and return the restored snapshot."""
        if self.cursor <= 0:
            raise DomainError("EMPTY")
        if steps > self.cursor:
            raise DomainError("RANGE")
        self.cursor -= steps
        state, registry = self.snapshots[self.cursor]
        return state.clone(), registry.clone()
