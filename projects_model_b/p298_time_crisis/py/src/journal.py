"""Transactional snapshots and deterministic rollback replay."""
from registry import CapacityError

MAX_JOURNAL = 1024


class JournalError(Exception):
    """Signals an unavailable or invalid rollback request."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class JournalLog:
    """LIFO history of registry snapshots taken before each mutation."""

    def __init__(self, limit=MAX_JOURNAL):
        self._entries = []
        self._limit = limit

    def depth(self):
        return len(self._entries)

    def capture(self, snapshot):
        """Record a pre-mutation snapshot, returning False at capacity."""
        if len(self._entries) >= self._limit:
            return False
        self._entries.append(snapshot)
        return True

    def rollback(self, registry, steps):
        """Undo N mutations and return (steps undone, remaining depth)."""
        if steps <= 0 or steps > len(self._entries):
            raise JournalError("EMPTY_JOURNAL")
        index = len(self._entries) - steps
        restored = self._entries[index]
        del self._entries[index:]
        registry.restore(restored)
        return steps, len(self._entries)

    def last_snapshot(self):
        return self._entries[-1] if self._entries else None
