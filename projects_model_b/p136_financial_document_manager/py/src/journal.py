"""Transaction snapshots and deterministic rollback replay."""


class JournalLog:
    """A bounded stack of complete pre-mutation registry snapshots."""

    def __init__(self, limit=1000):
        self._snapshots = []
        self._limit = limit

    def depth(self):
        return len(self._snapshots)

    def record(self, registry):
        """Capture state before a mutation; oldest snapshots expire first."""
        if len(self._snapshots) >= self._limit:
            del self._snapshots[0]
        self._snapshots.append(registry.snapshot())

    def rollback(self, registry, steps):
        """Restore the requested number of snapshots and return applied count."""
        applied = 0
        target = None
        while applied < steps and self._snapshots:
            target = self._snapshots.pop()
            applied += 1
        if target is not None:
            registry.restore(target)
        return applied

    def clear(self):
        self._snapshots = []
