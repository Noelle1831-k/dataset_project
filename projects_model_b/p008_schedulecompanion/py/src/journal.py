"""Transaction journal: snapshot capture, bounded history and replay."""
from domain import Task


class JournalLog:
    """Bounded stack of state-before-mutation snapshots."""

    LIMIT = 32

    def __init__(self):
        self._entries = []

    def depth(self):
        return len(self._entries)

    def record(self, tasks, revision):
        """Capture an immutable copy of the current state before a mutation."""
        copies = [task.clone() for task in tasks]
        self._entries.append((copies, revision))
        while len(self._entries) > self.LIMIT:
            self._entries.pop(0)

    def rollback(self, steps):
        """Restore the state `steps` mutations ago, truncating newer history.

        Returns (task-list, revision) or None when history is insufficient.
        """
        if steps < 1 or steps > len(self._entries):
            return None
        index = len(self._entries) - steps
        tasks, revision = self._entries[index]
        del self._entries[index:]
        return [task.clone() for task in tasks], revision

    def replayed(self):
        """Expose a read-only view of (task-count, revision) pairs for audits."""
        return [(len(tasks), revision) for tasks, revision in self._entries]

    def clear(self):
        self._entries = []
