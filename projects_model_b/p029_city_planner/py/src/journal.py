"""Bounded transaction journal used for precise city rollbacks."""

MAX_SNAPSHOTS = 50


class JournalLog:
    """FIFO-bounded stack of immutable pre-mutation snapshots."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Forget all history, normally when a city is initialized."""
        self.entries = []

    def record(self, snapshot, label):
        """Push a snapshot, evicting the oldest when the bound is reached."""
        self.entries.append({"label": label, "state": snapshot})
        if len(self.entries) > MAX_SNAPSHOTS:
            self.entries.pop(0)

    def count(self):
        return len(self.entries)

    def can_rollback(self, count):
        return count >= 1 and count <= len(self.entries)

    def pop_last(self):
        """Remove and return the newest snapshot state."""
        if not self.entries:
            return None
        entry = self.entries.pop()
        return entry["state"]

    def labels(self):
        """History labels in chronological order, useful for auditing."""
        return [entry["label"] for entry in self.entries]
