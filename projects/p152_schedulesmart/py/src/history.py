"""Undo stack: full-state snapshots recorded before every state transition."""

from store import HISTORY_LIMIT


class History:
    def __init__(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def record(self, store):
        self.frames.append(store.snapshot())
        overflow = len(self.frames) - HISTORY_LIMIT
        while overflow > 0:
            del self.frames[0]
            overflow -= 1

    def undo(self, store):
        if len(self.frames) == 0:
            return False
        frame = self.frames.pop()
        store.restore(frame)
        return True

    def clear(self):
        self.frames = []
