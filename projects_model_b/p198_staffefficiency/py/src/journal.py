"""Bounded mutation history and deterministic rollback replay."""

HISTORY_LIMIT = 200


class JournalLog:
    """LIFO collection of complete repository snapshots."""

    def __init__(self, limit=HISTORY_LIMIT):
        self._entries = []
        self._limit = limit

    def record(self, snapshot):
        """Record state before a mutation and retain only recent entries."""
        self._entries.append(snapshot)
        if len(self._entries) > self._limit:
            del self._entries[0]

    def depth(self):
        """Expose the number of rollback steps currently available."""
        return len(self._entries)

    def restore(self, registry, steps):
        """Pop up to steps snapshots and return the number actually restored."""
        available = len(self._entries)
        actual = steps if steps < available else available
        for _ in range(actual):
            registry.restore(self._entries.pop())
        return actual
