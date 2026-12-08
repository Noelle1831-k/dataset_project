"""Transaction journal: snapshot capture, bounded history and rollback replay."""

MAX_ENTRIES = 2048


class JournalError(Exception):
    """Rollback failures surfaced as protocol error codes."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class JournalEntry:
    """One accepted write: the kingdom snapshot taken just before it."""

    __slots__ = ("kid", "before", "kind", "turn")

    def __init__(self, kid, before, kind, turn):
        self.kid = kid
        self.before = before
        self.kind = kind
        self.turn = turn


class Journal:
    """Bounded FIFO history; the oldest entry is dropped on overflow."""

    def __init__(self):
        self._entries = []
        self.dropped = 0

    def capture(self, kid, before, kind, turn):
        """Record a transaction. `before` is None for the FOUND creation."""
        if len(self._entries) >= MAX_ENTRIES:
            self._entries.pop(0)
            self.dropped += 1
        self._entries.append(JournalEntry(kid, before, kind, turn))

    def size(self):
        return len(self._entries)

    def peek(self):
        """Kind of the most recent transaction, or None when empty."""
        return self._entries[-1].kind if self._entries else None

    def rollback(self, registry, steps):
        """Undo `steps` writes in reverse order, restoring turns as well."""
        if steps <= 0:
            raise JournalError("RANGE")
        if not self._entries:
            raise JournalError("EMPTY")
        take = min(steps, len(self._entries))
        restored = 0
        turn = registry.turn
        for _ in range(take):
            entry = self._entries.pop()
            if entry.kind == "FOUND":
                registry.remove(entry.kid)
            else:
                registry.restore(entry.kid, entry.before)
            turn = entry.turn
            restored += 1
        registry.turn = turn
        return restored, turn
