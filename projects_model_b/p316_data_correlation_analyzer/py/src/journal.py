"""Rollback journal holding whole-registry frames."""
from domain import JOURNAL_LIMIT


class JournalLog:
    """Bounded undo log; each frame is the state before a mutation."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self._frames = []
        self._limit = limit

    def depth(self):
        """How many undo frames are currently replayable."""
        return len(self._frames)

    def push(self, snapshot):
        """Record a pre-mutation snapshot, evicting the oldest frame at capacity."""
        self._frames.append(snapshot)
        while len(self._frames) > self._limit:
            self._frames.pop(0)
        return len(self._frames)

    def pop(self, count):
        """Discard `count` newest frames and return the snapshot now current."""
        restored = 0
        snapshot = None
        while restored < count and self._frames:
            snapshot = self._frames.pop()
            restored += 1
        return snapshot, restored

    def clear(self):
        """Drop the entire history, used by tests and reset paths."""
        self._frames = []
