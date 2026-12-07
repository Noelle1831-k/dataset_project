"""Bounded snapshot journal enabling deterministic LIFO rollback."""
from collections import deque

from domain import JOURNAL_LIMIT


class JournalLog:
    """Stack of pre-mutation snapshots with a hard depth limit."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self._frames = deque(maxlen=limit)
        self.limit = limit
        self.total_records = 0

    def record(self, snapshot):
        """Push a snapshot before mutating the registry."""
        self._frames.append(snapshot)
        self.total_records += 1

    def depth(self):
        """Number of snapshots currently available for rollback."""
        return len(self._frames)

    def rollback(self, count, registry):
        """Restore the last count snapshots; return an ERR code or None."""
        if not self._frames:
            return "ERR EMPTY"
        if count <= 0 or count > len(self._frames):
            return "ERR RANGE"
        snapshot = None
        for _ in range(count):
            snapshot = self._frames.pop()
        registry.restore(snapshot)
        registry.counters["rollbacks"] += 1
        return None
