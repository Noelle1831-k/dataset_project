"""Bounded transaction journal with deterministic snapshot replay."""


class JournalLog:
    """Stores pre-mutation snapshots and restores them in LIFO order."""

    def __init__(self, limit=48):
        self.limit = limit
        self.snapshots = []

    def capture(self, registry, turns):
        """Record the current state before a validated mutation."""
        if len(self.snapshots) >= self.limit:
            self.snapshots.pop(0)
        self.snapshots.append((registry.snapshot(), turns))

    def rollback(self, steps, registry):
        """Pop N snapshots; the final pop is the restored state."""
        if steps < 1 or steps > len(self.snapshots):
            return False, "ROLLBACK_RANGE", 0
        turns = 0
        for _ in range(steps):
            snapshot, turns = self.snapshots.pop()
            registry.restore(snapshot)
        return True, "", turns
