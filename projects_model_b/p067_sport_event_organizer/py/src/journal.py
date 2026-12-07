"""Undo journal: each mutation stores a full pre-state snapshot."""

from domain import MAX_JOURNAL


class JournalLog:
    """Bounded stack of snapshots, newest last."""

    def __init__(self, limit=MAX_JOURNAL):
        self.limit = limit
        self.entries = []

    def push(self, snapshot):
        """Record one pre-state snapshot, dropping the oldest past the cap."""
        self.entries.append(snapshot)
        if len(self.entries) > self.limit:
            del self.entries[0]

    def depth(self):
        return len(self.entries)

    def rollback(self, count):
        """Pop up to `count` entries; return (actual, target snapshot)."""
        actual = min(count, len(self.entries))
        target = None
        for _ in range(actual):
            target = self.entries.pop()
        return actual, target
