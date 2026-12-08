"""Transaction history and rollback replay over detached snapshots."""

from lexer import LexError


class JournalLog:
    """Bounded stack of pre-mutation company snapshots."""

    LIMIT = 512

    def __init__(self):
        self._snapshots = []

    def count(self):
        """Number of reversible mutations currently retained."""
        return len(self._snapshots)

    def record(self, state):
        """Store the state immediately before a mutation."""
        if len(self._snapshots) >= self.LIMIT:
            raise LexError("LIMIT")
        self._snapshots.append(state.snapshot())

    def rollback(self, steps):
        """Restore the state N mutations back and discard later history."""
        if not self._snapshots:
            raise LexError("EMPTY")
        if steps > len(self._snapshots):
            raise LexError("RANGE")
        index = len(self._snapshots) - steps
        restored = self._snapshots[index]
        del self._snapshots[index:]
        return restored

    def clear(self):
        """Forget every recorded transaction."""
        self._snapshots.clear()
