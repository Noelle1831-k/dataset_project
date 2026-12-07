"""Snapshot journal and rollback replay."""

import copy


class JournalLog:
    """Bounded stack of full pre-mutation repository snapshots."""

    def __init__(self, limit=64):
        self.limit = limit
        self._snapshots = []

    def record(self, registry):
        snapshot = copy.deepcopy(registry.snapshot())
        self._snapshots.append(snapshot)
        if len(self._snapshots) > self.limit:
            self._snapshots.pop(0)

    def depth(self):
        return len(self._snapshots)

    def rollback(self, registry, steps):
        """Restore the state from `steps` mutations ago."""
        if not self._snapshots:
            return None, 0
        actual = min(steps, len(self._snapshots))
        index = len(self._snapshots) - actual
        registry.restore(copy.deepcopy(self._snapshots[index]))
        self._snapshots = self._snapshots[:index]
        return actual, len(self._snapshots)
