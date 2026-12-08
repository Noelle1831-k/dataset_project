"""Snapshot journal enabling deterministic multi-step rollback."""

from collections import deque

JOURNAL_LIMIT = 512


class JournalLog:
    """Bounded history of pre-mutation snapshots replayed newest-first."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self._snapshots = deque()
        self._limit = limit
        self.replays = 0

    def record(self, snapshot):
        """Push a rollback point, discarding the oldest when full."""
        if len(self._snapshots) >= self._limit:
            self._snapshots.popleft()
        self._snapshots.append(snapshot)

    def depth(self):
        return len(self._snapshots)

    def replay(self, registry, steps):
        """Restore the newest snapshots in reverse order, or refuse the request."""
        if steps < 1 or steps > self.depth():
            return False
        while steps > 0:
            registry.restore(self._snapshots.pop())
            self.replays += 1
            steps -= 1
        return True
