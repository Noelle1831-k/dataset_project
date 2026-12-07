"""Snapshot journal supporting deterministic colony rollback."""
from domain import clone_colony

SNAPSHOT_LIMIT = 40


class JournalLog:
    """Bounded history of pre-mutation colony snapshots."""

    def __init__(self, limit=SNAPSHOT_LIMIT):
        self._limit = limit
        self._snapshots = []

    def depth(self):
        return len(self._snapshots)

    def record(self, colony):
        """Capture a deep copy before a state-changing operation."""
        self._snapshots.append({"id": colony.ident, "colony": clone_colony(colony)})
        if len(self._snapshots) > self._limit:
            del self._snapshots[0]

    def undo(self, repo, ident):
        """Restore the newest snapshot for ident and consume it."""
        for index in range(len(self._snapshots) - 1, -1, -1):
            entry = self._snapshots[index]
            if entry["id"] == ident:
                restored = clone_colony(entry["colony"])
                del self._snapshots[index]
                repo.replace(restored)
                return restored
        return None
