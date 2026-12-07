"""Mutation journal with deterministic reverse replay."""


class JournalLog:
    def __init__(self, limit=10000):
        self._entries = []
        self._limit = limit

    def record(self, kind, before, after):
        """Record one already-applied mutation."""
        entry = (kind, before, after)
        self._entries.append(entry)
        if len(self._entries) > self._limit:
            self._entries.pop(0)

    def depth(self):
        return len(self._entries)

    def rollback(self, repository, steps):
        """Undo journal entries; return (error-or-None, applied-count)."""
        if not self._entries:
            return "EMPTY", 0
        if steps < 1 or steps > len(self._entries):
            return "RANGE", 0
        for _ in range(steps):
            kind, before, after = self._entries.pop()
            if kind == "REGISTER":
                repository.discard(after.ident)
            elif kind == "UPDATE":
                repository.put(before)
            elif kind == "REMOVE":
                repository.put(before)
        return None, steps
