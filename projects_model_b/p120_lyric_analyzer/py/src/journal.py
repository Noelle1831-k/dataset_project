"""Reversible transaction journal used by ROLLBACK."""
from lexer import LexError


class JournalLog:
    """Bounded history of pre-mutation song snapshots."""

    def __init__(self, limit=64):
        self.limit = limit
        self.entries = []

    def record(self, before, sid):
        """Append a transaction, dropping the oldest when bounded."""
        entry = {"before": None if before is None else before.clone(), "sid": sid}
        self.entries.append(entry)
        if len(self.entries) > self.limit:
            del self.entries[0]

    def size(self):
        return len(self.entries)

    def rollback(self, registry, steps):
        """Replay the newest snapshots backwards and consume them."""
        if steps > len(self.entries):
            raise LexError("EMPTY")
        restored = 0
        for _ in range(steps):
            entry = self.entries.pop()
            before = entry["before"]
            if before is None:
                registry.remove(entry["sid"])
            else:
                registry.put(before.clone())
            restored += 1
        return restored, len(self.entries)
