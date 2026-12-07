"""Mutation history and compensating replay support."""


class JournalLog:
    """LIFO journal where each entry stores the prior record image."""

    def __init__(self, limit=4096):
        self._entries = []
        self._limit = limit
        self.replayed = 0

    def record(self, record_id, before):
        if len(self._entries) >= self._limit:
            self._entries.pop(0)
        self._entries.append((record_id, before))

    def depth(self):
        return len(self._entries)

    def rollback(self, registry, steps):
        """Restore up to steps newest-first and report how many were applied."""
        applied = 0
        while applied < steps and self._entries:
            record_id, before = self._entries.pop()
            registry.restore(record_id, before)
            applied += 1
        self.replayed += applied
        return applied

    def clear(self):
        self._entries.clear()
