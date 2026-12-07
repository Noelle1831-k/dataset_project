"""Bounded transaction journal storing pre-operation snapshots."""

MAX_RECORDS = 256


class JournalLog:
    """FIFO-limited stack of snapshots used by UNDO."""

    def __init__(self):
        self.records = []
        self.actions = []

    def clear(self):
        """Discard all rollback history."""
        self.records = []
        self.actions = []

    def push(self, snapshot, action):
        """Record a pre-mutation snapshot, dropping the oldest if full."""
        if len(self.records) >= MAX_RECORDS:
            self.records.pop(0)
            self.actions.pop(0)
        self.records.append(snapshot)
        self.actions.append(action)

    def pop(self):
        """Remove and return the newest snapshot (None when empty)."""
        if not self.records:
            return None
        self.actions.pop()
        return self.records.pop()

    def count(self):
        """Return how many rollback actions remain."""
        return len(self.records)

    def latest_action(self):
        """Name the newest recorded operation without mutating history."""
        return self.actions[-1] if self.actions else "NONE"
