"""Bounded transaction journal implementing deterministic rollback replay."""

from domain import DomainError

MAX_HISTORY = 1000


class JournalLog:
    """Stores pre-mutation registry snapshots in chronological order."""

    def __init__(self):
        self._snapshots = []

    def depth(self):
        """Current number of replayable mutation checkpoints."""
        return len(self._snapshots)

    def record(self, state):
        """Record a checkpoint immediately before a successful mutation."""
        if len(self._snapshots) >= MAX_HISTORY:
            self._snapshots.pop(0)
        self._snapshots.append(dict(state))

    def rollback(self, registry, steps):
        """Restore earlier states and discard the replayed checkpoints."""
        if steps < 1:
            raise DomainError("RANGE")
        if steps > len(self._snapshots):
            raise DomainError("JOURNAL_DEPTH")
        for _ in range(steps):
            state = self._snapshots.pop()
            registry.restore(state)
        return len(self._snapshots)

    def clear(self):
        """Drop all checkpoints, used by isolated test sessions."""
        self._snapshots = []
