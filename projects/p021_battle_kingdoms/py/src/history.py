"""Bounded undo stack storing full pre-mutation snapshots."""

MAX_DEPTH = 64


class History:
    def __init__(self):
        self.frames = []
        self.recorded = 0

    def push(self, snap):
        self.frames.append(snap)
        self.recorded += 1
        overflow = len(self.frames) - MAX_DEPTH
        while overflow > 0:
            self.frames.pop(0)
            overflow -= 1

    def undo(self, store, steps):
        if steps < 1:
            return "ERR ARG"
        if not self.frames:
            return "ERR EMPTY"
        applied = 0
        while applied < steps and self.frames:
            snap = self.frames.pop()
            store.restore(snap)
            applied += 1
        remaining = len(self.frames)
        return "OK UNDO %d %d" % (applied, remaining)

    def depth(self):
        return len(self.frames)

    def total(self):
        return self.recorded
