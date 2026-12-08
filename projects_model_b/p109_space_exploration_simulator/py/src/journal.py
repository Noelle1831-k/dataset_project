"""Post-mutation snapshots and deterministic rollback replay."""


class JournalLog:
    """Stores full colony-map snapshots after each successful mutation."""

    def __init__(self, registry):
        self.snapshots = []
        self.record(registry)

    def record(self, registry):
        """Append a detached snapshot of the current repository."""
        self.snapshots.append(registry.snapshot())

    def depth(self):
        """Return the number of restorable history points."""
        return len(self.snapshots)

    def rollback(self, steps, registry):
        """Restore state N mutations back; return planet count or None."""
        if steps < 1 or steps >= len(self.snapshots):
            return None
        target = len(self.snapshots) - 1 - steps
        registry.restore(self.snapshots[target])
        del self.snapshots[target + 1:]
        return registry.count()

    def history_ids(self):
        """Describe snapshot record counts for diagnostics."""
        return [len(snapshot) for snapshot in self.snapshots]
