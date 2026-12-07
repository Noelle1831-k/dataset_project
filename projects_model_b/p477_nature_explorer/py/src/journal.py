"""LIFO mutation journal storing inverse records for deterministic undo."""

from domain import MAX_JOURNAL


class JournalLog:
    """Bounded undo stack; entries describe how to revert one mutation."""

    def __init__(self, capacity=MAX_JOURNAL):
        self.entries = []
        self.capacity = capacity

    def push(self, entry):
        """Record an inverse operation, evicting the oldest when full."""
        if len(self.entries) >= self.capacity:
            del self.entries[0]
        self.entries.append(entry)

    def depth(self):
        return len(self.entries)

    def pop_last(self):
        """Remove and return the newest inverse record, or None."""
        if not self.entries:
            return None
        return self.entries.pop()

    def is_empty(self):
        return len(self.entries) == 0

    def last_kind(self):
        """Name of the newest journal record, or None for an empty log."""
        if not self.entries:
            return None
        return self.entries[-1]["kind"]
