"""Snapshot journal and deterministic rollback replay."""


class JournalLog:
    """A linear stack of pre-mutation registry snapshots."""

    def __init__(self):
        self._snapshots = []

    def capture(self, repository):
        """Record the state immediately before a mutation."""
        self._snapshots.append(repository.snapshot())
        if len(self._snapshots) > 4096:
            del self._snapshots[0]

    def depth(self):
        """Number of currently replayable mutation steps."""
        return len(self._snapshots)

    def rollback(self, steps, repository):
        """Restore one snapshot per step; return new depth or None."""
        if steps <= 0 or steps > len(self._snapshots):
            return None
        target = self._snapshots[-steps]
        del self._snapshots[-steps:]
        repository.restore(target)
        return len(self._snapshots)

    def summary(self):
        """Compact deterministic journal diagnostics."""
        return "journal depth=%d" % len(self._snapshots)
