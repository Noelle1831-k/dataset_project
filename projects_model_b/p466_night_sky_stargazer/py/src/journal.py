"""Bounded mutation journal supporting snapshot rollback."""
from lexer import ParseError

HISTORY_LIMIT = 128


class JournalLog:
    """Stores pre-mutation snapshots rather than inverse operations."""

    def __init__(self, limit=HISTORY_LIMIT):
        self._states = []
        self._limit = limit

    def push(self, snapshot):
        """Record state immediately before a successful mutation."""
        if len(self._states) >= self._limit:
            self._states.pop(0)
        self._states.append(dict(snapshot))

    def depth(self):
        """Number of available undo points."""
        return len(self._states)

    def rollback(self, steps):
        """Return the chosen snapshot and truncate newer history."""
        if steps < 0 or steps > len(self._states):
            raise ParseError("ROLLBACK_RANGE")
        if steps == 0:
            return None
        index = len(self._states) - steps
        snapshot = dict(self._states[index])
        self._states = self._states[:index]
        return snapshot
