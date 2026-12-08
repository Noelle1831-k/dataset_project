"""Transactional snapshot history and bounded rollback support."""


class JournalLog:
    """A stack of pre-mutation snapshots used by the ROLLBACK command."""

    def __init__(self):
        self.records = []

    def push(self, snapshot):
        """Record state before one committed mutation."""
        self.records.append(snapshot)

    def depth(self):
        return len(self.records)

    def rollback(self, steps):
        """Pop up to steps snapshots and return the oldest restored state."""
        applied = min(steps, len(self.records))
        if applied == 0:
            return 0, None
        restored = None
        for _ in range(applied):
            restored = self.records.pop()
        return applied, restored

    def clear(self):
        self.records = []
