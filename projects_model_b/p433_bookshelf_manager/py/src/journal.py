"""Mutation journal and last-N snapshot rollback replay."""

class Journal:
    """A bounded stack of (book_id, previous snapshot) entries."""

    def __init__(self, capacity=1000):
        self._entries = []
        self._capacity = capacity

    def record(self, book_id, previous):
        """Push the state immediately before a mutation."""
        self._entries.append((book_id, previous))
        if len(self._entries) > self._capacity:
            del self._entries[0]

    def depth(self):
        return len(self._entries)

    def clear(self):
        self._entries.clear()

    def rollback(self, steps, restore):
        """Pop up to steps entries, invoking a callback for each snapshot."""
        applied = 0
        while applied < steps and self._entries:
            book_id, previous = self._entries.pop()
            restore(book_id, previous)
            applied += 1
        return applied

    def recent(self, limit=5):
        """Return recent entries in reverse chronological order for inspection."""
        if limit <= 0:
            return []
        return list(reversed(self._entries[-limit:]))

    def describe(self):
        """Render a compact diagnostic count of staged snapshots."""
        return "history=" + str(self.depth())
