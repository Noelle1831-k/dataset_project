"""Bounded snapshot history enabling deterministic multi-step rollback."""
from lexer import LexError


class JournalLog:
    """Stores pre-mutation catalog snapshots in chronological order."""

    def __init__(self, capacity=100):
        self._states = []
        self._capacity = capacity

    def capture(self, state):
        """Record the state immediately before a successful mutation."""
        self._states.append(dict(state))
        if len(self._states) > self._capacity:
            self._states.pop(0)

    def undo(self, registry, steps):
        """Restore the snapshot N mutations back and truncate that branch."""
        if not self._states:
            raise LexError("EMPTY", "nothing to roll back")
        take = min(steps, len(self._states))
        target = self._states[-take]
        registry.restore(target)
        del self._states[-take:]
        return take, len(self._states)

    def depth(self):
        return len(self._states)
