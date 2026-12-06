"""Undo/rollback stack: snapshot capture and inverse state replay."""

MAX_SNAPSHOTS = 64


class History:
    def __init__(self, limit=MAX_SNAPSHOTS):
        self.limit = limit
        self.frames = []

    def record(self, store):
        self.frames.append(store.snapshot())
        while len(self.frames) > self.limit:
            self.frames.pop(0)

    def depth(self):
        return len(self.frames)

    def rollback(self, store):
        if not self.frames:
            return False
        frozen = self.frames.pop()
        store.restore(frozen)
        return True

    def clear(self):
        self.frames = []

    def summarize(self):
        if not self.frames:
            return "empty"
        return "frames=" + str(len(self.frames))
