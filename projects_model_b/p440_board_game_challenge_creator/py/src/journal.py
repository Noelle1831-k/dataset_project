"""Bounded snapshot journal supporting chained rollback replay."""
from collections import deque

MAX_DEPTH = 200


class JournalLog:
    """FIFO-bounded stack of full-state snapshots."""

    def __init__(self, limit=MAX_DEPTH):
        self._snaps = deque(maxlen=limit)

    def record(self, snapshot):
        """Store the pre-mutation snapshot; oldest is discarded at cap."""
        self._snaps.append(snapshot)

    def depth(self):
        return len(self._snaps)

    def clear(self):
        self._snaps.clear()

    def undo(self, steps):
        """Rewind `steps` mutations; returns (snapshot, error-code)."""
        if len(self._snaps) == 0:
            return None, "EMPTY"
        if steps < 1 or steps > MAX_DEPTH:
            return None, "RANGE"
        if steps > len(self._snaps):
            return None, "RANGE"
        target = None
        for _ in range(steps):
            target = self._snaps.pop()
        return target, ""

    def describe(self):
        """Compact diagnostic of retained history depth."""
        return "depth=%d max=%d" % (len(self._snaps), self._snaps.maxlen or 0)
