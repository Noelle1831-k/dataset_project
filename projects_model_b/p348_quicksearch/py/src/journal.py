"""Transaction history and snapshot replay support."""


class JournalLog:
    """LIFO stack of complete pre-mutation repository snapshots."""

    def __init__(self):
        self._snapshots = []

    def record(self, registry):
        """Capture the repository state immediately before a mutation."""
        self._snapshots.append(registry.snapshot())

    def depth(self):
        """Return the number of undoable mutations."""
        return len(self._snapshots)

    def rollback(self, registry, steps):
        """Undo the requested number of mutations, or reject the request."""
        if steps < 1 or steps > len(self._snapshots):
            return False
        snapshot = None
        for _ in range(steps):
            snapshot = self._snapshots.pop()
        registry.restore(snapshot)
        return True

    def clear(self):
        """Discard history, used by isolated test harnesses."""
        self._snapshots = []
