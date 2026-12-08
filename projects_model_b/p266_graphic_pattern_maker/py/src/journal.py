"""Pre-mutation snapshot journal and deterministic rollback replay."""


class JournalLog:
    """LIFO history of complete registry snapshots."""

    def __init__(self):
        self._snapshots = []

    def __len__(self):
        """Expose the number of replayable mutations."""
        return len(self._snapshots)

    def capture(self, registry):
        """Record current state immediately before a mutation."""
        self._snapshots.append(registry.snapshot())

    def rollback(self, registry, steps):
        """Replay the last N snapshots; return False when history is short."""
        if steps < 1 or steps > len(self._snapshots):
            return False
        for _ in range(steps):
            registry.restore(self._snapshots.pop())
        return True

    def remaining(self):
        """Return the count left after a successful rollback."""
        return len(self._snapshots)
