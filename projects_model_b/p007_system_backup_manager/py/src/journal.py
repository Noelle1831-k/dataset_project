"""Transaction journal: snapshot recording and rollback replay."""

from lexer import LexError


class JournalLog:
    """Append-only stack of pre-mutation snapshots."""

    def __init__(self):
        self._entries = []

    def push(self, op, snapshot):
        """Record the state that existed just before a mutation."""
        self._entries.append((op, snapshot))

    def depth(self):
        """Number of replayable mutation steps."""
        return len(self._entries)

    def peek(self, back):
        """Entry `back` steps from the newest one (0 = newest)."""
        index = len(self._entries) - 1 - back
        if index < 0:
            return None
        return self._entries[index]

    def rollback(self, registry, steps):
        """Replay `steps` snapshots backwards and discard the replayed tail."""
        if steps < 1 or steps > len(self._entries):
            raise LexError("NO_HISTORY")
        index = len(self._entries) - steps
        snapshot = self._entries[index][1]
        registry.load(snapshot)
        del self._entries[index:]
        return len(self._entries)

    def recent(self, limit):
        """Newest-first operation names, capped by limit."""
        names = []
        count = 0
        while count < limit and count < len(self._entries):
            names.append(self._entries[len(self._entries) - 1 - count][0])
            count += 1
        return names
