"""Snapshot based undo stack: one frame per accepted mutation."""

import parser as pr


class History:
    """Bounded LIFO stack of whole-catalogue snapshots."""

    def __init__(self, limit=pr.HIST_MAX):
        self.limit = limit
        self.frames = []

    def depth(self):
        return len(self.frames)

    def record(self, snap):
        self.frames.append(snap)
        while len(self.frames) > self.limit:
            self.frames.pop(0)
        return self.depth()

    def undo(self, count, store):
        if len(self.frames) < count:
            raise pr.CmdError("EMPTY")
        target = None
        for _ in range(count):
            target = self.frames.pop()
        store.restore(target)
        return store.count()
