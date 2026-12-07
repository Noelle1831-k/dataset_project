"""Bounded transaction journal with full-state snapshot rollback."""

MAX_HISTORY = 2048


class JournalLog:
    """LIFO history of board and counter snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, registry, counters):
        """Capture state before a mutation; discard the oldest overflow entry."""
        snapshot = {"grid": list(registry.grid), "counters": dict(counters)}
        self.entries.append(snapshot)
        if len(self.entries) > MAX_HISTORY:
            self.entries.pop(0)

    def pop(self):
        """Remove and return the newest snapshot, or None when empty."""
        if not self.entries:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries.clear()

    def size(self):
        return len(self.entries)
