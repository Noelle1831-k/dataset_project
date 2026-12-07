"""Bounded snapshot stack that powers single-step rollback."""

from collections import deque

MAX_HISTORY = 100


class History:
    def __init__(self):
        self.frames = deque(maxlen=MAX_HISTORY)

    def is_full(self):
        return len(self.frames) >= MAX_HISTORY

    def record(self, store):
        """Snapshot the store before a mutation; oldest frame falls off."""
        frame = store.snapshot()
        if self.is_full():
            self.frames.popleft()
        self.frames.append(frame)

    def can_undo(self):
        return len(self.frames) > 0

    def undo(self, store):
        if len(self.frames) == 0:
            return False
        frame = self.frames.pop()
        store.restore(frame)
        return True

    def depth(self):
        return len(self.frames)
