"""Bounded snapshot journal used for deterministic rollback."""

HISTORY_LIMIT = 64


class JournalLog:
    """Ring of pre-mutation snapshots, newest last."""

    def __init__(self, limit=HISTORY_LIMIT):
        self.entries = []
        self.limit = limit

    def record(self, rows):
        """Store a pre-mutation snapshot, dropping the oldest past the cap."""
        self.entries.append(list(rows))
        if len(self.entries) > self.limit:
            del self.entries[0]

    def available(self):
        """How many rollback steps are currently possible."""
        return len(self.entries)

    def rollback(self, steps):
        """Pop `steps` snapshots and return the state to restore, or None."""
        if steps < 1 or steps > len(self.entries):
            return None
        target = list(self.entries[-steps])
        del self.entries[-steps:]
        return target

    def clear(self):
        """Forget all history."""
        self.entries = []
