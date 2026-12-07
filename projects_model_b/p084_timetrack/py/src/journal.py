"""Snapshot journal and deterministic rollback replay."""


class JournalLog:
    """Stores one pre-mutation snapshot per successful mutation."""

    def __init__(self):
        self._snapshots = []

    def record(self, snapshot):
        """Push the state that existed before a mutation."""
        self._snapshots.append(snapshot)

    def depth(self):
        """Report how many undo steps are currently available."""
        return len(self._snapshots)

    def rollback(self, steps, registry):
        """Restore snapshots newest-first and return the applied count."""
        applied = min(steps, len(self._snapshots))
        for _ in range(applied):
            snapshot = self._snapshots.pop()
            registry.restore(snapshot)
        return applied

    def clear(self):
        """Discard history, used when constructing a fresh session."""
        self._snapshots.clear()
