"""Undo journal recording full-state snapshots before each mutation."""
MAX_SNAPSHOTS = 64

class JournalLog:
    """Bounded stack of pre-mutation repository snapshots."""

    def __init__(self):
        self.snapshots = []

    def record(self, registry):
        """Record current state immediately before a mutation."""
        if len(self.snapshots) >= MAX_SNAPSHOTS:
            self.snapshots.pop(0)
        self.snapshots.append(registry.snapshot())

    def rollback(self, registry):
        """Restore the latest snapshot and return the restored version."""
        if not self.snapshots:
            return None
        snapshot = self.snapshots.pop()
        registry.restore(snapshot)
        return registry.version

    def depth(self):
        """Expose the number of undo levels."""
        return len(self.snapshots)
