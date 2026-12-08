"""Snapshot history and deterministic rollback replay."""
from domain import DomainError


class JournalLog:
    """Stores full registry snapshots after every successful mutation."""

    def __init__(self):
        self._snapshots = []

    def record(self, registry, label):
        self._snapshots.append((label, registry.clone()))

    def depth(self):
        return len(self._snapshots)

    def rollback(self, steps):
        index = len(self._snapshots) - 1 - steps
        if index < 0:
            raise DomainError("RANGE")
        state = self._snapshots[index][1].clone()
        del self._snapshots[index + 1:]
        return state

    def last_label(self):
        return self._snapshots[-1][0] if self._snapshots else "none"

    def labels(self):
        """Return the compact mutation history for inspection."""
        return [entry[0] for entry in self._snapshots]

    def can_rollback(self, steps):
        """Whether a requested snapshot depth currently exists."""
        return 0 < steps < len(self._snapshots)
