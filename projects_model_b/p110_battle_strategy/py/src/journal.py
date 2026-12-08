"""Append-only rollback journal with a bounded depth."""

JOURNAL_CAPACITY = 64


class JournalLog:
    """Transaction history of board snapshots consumed by UNDO."""

    def __init__(self, capacity=JOURNAL_CAPACITY):
        self.capacity = capacity
        self.entries = []

    def clear(self):
        """Drop every recorded snapshot (INIT)."""
        self.entries = []

    def record(self, snapshot):
        """Store a pre-mutation snapshot, evicting the oldest past capacity."""
        self.entries.append(snapshot)
        while len(self.entries) > self.capacity:
            self.entries.pop(0)

    def pop(self):
        """Remove and return the newest snapshot, None when empty."""
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        return len(self.entries)

    def is_empty(self):
        return not self.entries

    def remaining(self):
        """Free journal slots before the oldest snapshot is evicted."""
        return self.capacity - len(self.entries)
