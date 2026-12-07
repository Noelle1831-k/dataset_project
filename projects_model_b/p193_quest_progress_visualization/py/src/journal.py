"""Revision snapshot history and deterministic rollback support."""

import copy

MAX_SNAPSHOTS = 1024


class JournalLog:
    def __init__(self):
        self._snapshots = []
        self._limit = MAX_SNAPSHOTS

    def reset(self, payload):
        self._snapshots = [copy.deepcopy(payload)]

    def can_checkpoint(self):
        return len(self._snapshots) < self._limit

    def checkpoint(self, payload):
        if not self.can_checkpoint():
            raise KeyError("FULL")
        self._snapshots.append(copy.deepcopy(payload))

    def revision(self):
        return len(self._snapshots) - 1

    def restore(self, target_revision):
        if target_revision < 0 or target_revision >= len(self._snapshots):
            raise KeyError("EMPTY")
        return copy.deepcopy(self._snapshots[target_revision])

    def truncate(self, target_revision):
        if target_revision < 0:
            target_revision = 0
        self._snapshots = self._snapshots[:target_revision + 1]

    def size(self):
        return len(self._snapshots)
