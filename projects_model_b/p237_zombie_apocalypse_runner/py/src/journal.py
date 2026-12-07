"""Bounded snapshot journal supporting deterministic rollback chains."""
JOURNAL_LIMIT = 32


class JournalLog:
    """Stores pre-state snapshots; the newest entry is undone first."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self._entries = []
        self._limit = limit
        self.rollbacks = 0

    def record(self, label, snapshot):
        """Append one snapshot, dropping the oldest beyond the limit."""
        self._entries.append({"label": label, "snapshot": snapshot})
        while len(self._entries) > self._limit:
            self._entries.pop(0)

    def depth(self):
        return len(self._entries)

    def can_rollback(self, steps):
        """A rollback is legal only when enough snapshots are retained."""
        return 1 <= steps <= len(self._entries)

    def rollback(self, steps):
        """Pop `steps` snapshots and return the oldest one popped."""
        state = None
        labels = []
        for _ in range(steps):
            entry = self._entries.pop()
            state = entry["snapshot"]
            labels.append(entry["label"])
        self.rollbacks += 1
        return state, labels

    def history(self):
        """Labels from oldest to newest, useful for diagnostics."""
        return [entry["label"] for entry in self._entries]
