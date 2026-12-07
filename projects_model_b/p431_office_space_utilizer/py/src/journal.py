"""Append-only mutation journal with snapshot replay support."""


class JournalLog:
    """Stack of pre-mutation workspace snapshots."""

    def __init__(self):
        self._entries = []

    def record(self, wid, before, action):
        """Push one undo record; before is None for registrations."""
        self._entries.append((wid, before, action))

    def remaining(self):
        """Count available undo steps."""
        return len(self._entries)

    def pop(self):
        """Remove and return the most recent undo tuple."""
        if not self._entries:
            raise IndexError("empty journal")
        return self._entries.pop()

    def tail(self, limit):
        """Describe recent journal entries for diagnostics."""
        if limit <= 0:
            return []
        start = max(0, len(self._entries) - limit)
        return list(self._entries[start:])

    def clear(self):
        """Discard all undo history."""
        self._entries = []
