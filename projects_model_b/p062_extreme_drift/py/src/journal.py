"""Bounded pre-state journal supporting replay-based rollback."""

from collections import deque

from domain import MAX_HISTORY
from lexer import LexError


class JournalLog:
    """Ring of (kind, pre-state) entries for the last MAX_HISTORY mutations."""

    def __init__(self, capacity=MAX_HISTORY):
        self._entries = deque(maxlen=capacity)
        self._capacity = capacity

    def record(self, kind, snapshot):
        """Push the pre-state of a mutating command; oldest entries drop out."""
        self._entries.append((kind, snapshot))

    def depth(self):
        """Number of replayable mutations."""
        return len(self._entries)

    def last_kind(self):
        """Kind of the newest entry, or NONE when empty."""
        if not self._entries:
            return "NONE"
        return self._entries[-1][0]

    def rollback(self, steps):
        """Undo up to `steps` mutations and return (actual, restored_snapshot)."""
        if not self._entries:
            raise LexError("NOTHING")
        actual = steps
        if actual > len(self._entries):
            actual = len(self._entries)
        target = None
        for _ in range(actual):
            target = self._entries.pop()[1]
        return actual, target

    def kinds(self):
        """Expose the recorded command kinds for audit output."""
        return [kind for kind, _snap in self._entries]
