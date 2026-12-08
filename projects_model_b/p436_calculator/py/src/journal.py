"""Append-only mutation journal with bounded depth and image replay."""
from __future__ import annotations

from collections import deque

JOURNAL_CAPACITY = 64


class JournalLog:
    """Bounded log of (record id, before image) entries."""

    def __init__(self, capacity=JOURNAL_CAPACITY):
        self.capacity = capacity
        self.entries = deque()

    def record(self, rid, image):
        """Append a before-image for an accepted mutation."""
        self.entries.append((rid, image))
        while len(self.entries) > self.capacity:
            self.entries.popleft()
        return len(self.entries)

    def depth(self):
        """Number of replayable mutations currently retained."""
        return len(self.entries)

    def pop(self, count):
        """Pop up to `count` newest entries, newest first."""
        taken = []
        while count > 0 and self.entries:
            taken.append(self.entries.pop())
            count -= 1
        return taken

    def clear(self):
        """Discard all retained history."""
        self.entries.clear()
        return 0

    def summary(self):
        """Compact description of the retained window."""
        if not self.entries:
            return "EMPTY"
        return "DEPTH=" + str(len(self.entries))
