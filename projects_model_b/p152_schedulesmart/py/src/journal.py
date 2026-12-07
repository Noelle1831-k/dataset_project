"""Transactional history log and snapshot replay support."""

from domain import DomainError, clone_tasks


class JournalLog:
    """Stores one immutable snapshot per successful mutation."""

    def __init__(self):
        self._snapshots = [[]]

    def record(self, tasks):
        self._snapshots.append(clone_tasks(tasks))
        return len(self._snapshots) - 1

    def rollback(self, steps):
        if steps < 1 or steps >= len(self._snapshots):
            raise DomainError("EMPTY")
        target = len(self._snapshots) - 1 - steps
        restored = clone_tasks(self._snapshots[target])
        del self._snapshots[target + 1:]
        return restored

    def depth(self):
        return len(self._snapshots) - 1

    def current(self):
        return clone_tasks(self._snapshots[-1])
