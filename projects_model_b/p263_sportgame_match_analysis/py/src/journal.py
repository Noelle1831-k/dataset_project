"""Mutation journal, snapshot bookkeeping and rollback replay."""

JOURNAL_CAPACITY = 128


class Journal:
    """Bounded LIFO log of pre-mutation snapshots."""

    def __init__(self):
        self._entries = []
        self.rollback_ops = 0

    def push(self, snapshot):
        """Record one pre-mutation snapshot, evicting the oldest if full."""
        self._entries.append(snapshot)
        if len(self._entries) > JOURNAL_CAPACITY:
            self._entries.pop(0)

    def size(self):
        """Current number of undoable mutations."""
        return len(self._entries)

    def clear(self):
        """Drop all pending undo entries."""
        self._entries = []

    def rollback(self, reg, n):
        """Replay n snapshots in reverse order; returns an error code or None."""
        if not self._entries:
            return "EMPTY_JOURNAL"
        if n < 1 or n > len(self._entries):
            return "RANGE"
        for _ in range(n):
            snapshot = self._entries.pop()
            reg.restore(snapshot)
        self.rollback_ops += n
        return None
