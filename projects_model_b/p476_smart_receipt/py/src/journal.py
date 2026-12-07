"""Undo journal storing whole-registry snapshots before each mutation."""


class JournalLog:
    """A bounded transaction history used for deterministic rollback replay."""

    def __init__(self, capacity=900):
        self.capacity = capacity
        self._snapshots = []

    def record(self, registry):
        """Record the pre-mutation state, rejecting overflow."""
        if len(self._snapshots) >= self.capacity:
            return False
        self._snapshots.append(registry.snapshot())
        return True

    def depth(self):
        """Return how many restorable steps remain."""
        return len(self._snapshots)

    def rollback(self, registry, steps):
        """Restore the state before the last steps mutations."""
        if steps == 0:
            return True
        if steps < 0 or steps > len(self._snapshots):
            return False
        restore_at = len(self._snapshots) - steps
        registry.restore(self._snapshots[restore_at])
        del self._snapshots[restore_at:]
        return True
