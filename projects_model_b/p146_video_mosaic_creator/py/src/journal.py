"""Transaction journal: snapshot recording and rollback replay."""


class JournalLog:
    """Append-only stack of pre-mutation snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, snapshot):
        self.entries.append(snapshot)

    def depth(self):
        return len(self.entries)

    def is_empty(self):
        return len(self.entries) == 0

    def rollback(self, steps):
        """Pop `steps` snapshots and return the oldest popped one.

        Returns None when the requested depth exceeds the journal.
        """
        if steps < 1 or steps > len(self.entries):
            return None
        snapshot = None
        for _ in range(steps):
            snapshot = self.entries.pop()
        return snapshot
