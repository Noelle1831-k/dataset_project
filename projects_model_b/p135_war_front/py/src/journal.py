"""Transaction history with full-snapshot rollback replay."""

from collections import deque

HISTORY_LIMIT = 64


class JournalLog:
    """Bounded stack of registry snapshots used by ROLLBACK."""

    def __init__(self):
        self.history = deque(maxlen=HISTORY_LIMIT)

    def record(self, registry):
        """Push the pre-mutation registry state onto the history stack."""
        self.history.append(registry.snapshot())

    def rollback(self, registry):
        """Restore the most recent snapshot; returns remaining depth."""
        if not self.history:
            return None
        snap = self.history.pop()
        registry.restore(snap)
        return len(self.history)

    def depth(self):
        """Number of snapshots currently retained."""
        return len(self.history)

    def clear(self):
        """Drop all retained snapshots."""
        self.history.clear()
