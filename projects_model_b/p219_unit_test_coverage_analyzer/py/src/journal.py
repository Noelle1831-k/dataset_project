"""Snapshot history and deterministic rollback replay."""

from domain import DomainError

MAX_HISTORY = 10000


class JournalLog:
    """Stores a complete pre-mutation registry image per mutation."""

    def __init__(self, limit=MAX_HISTORY):
        self._snapshots = []
        self.limit = limit

    def record(self, registry):
        if len(self._snapshots) >= self.limit:
            self._snapshots.pop(0)
        self._snapshots.append(registry.snapshot())

    def depth(self):
        return len(self._snapshots)

    def rollback(self, registry, steps):
        if steps <= 0:
            raise DomainError("RANGE")
        if steps > len(self._snapshots):
            raise DomainError("NO_HISTORY")
        index = len(self._snapshots) - steps
        state = self._snapshots[index]
        registry.restore(state)
        del self._snapshots[index:]
        return len(self._snapshots)
