"""Bounded snapshot history enabling single-step rollback of mutations."""

MAX_HISTORY = 128
TOTAL_MUTATING_VERBS = 4


class History:
    """Stack of full-store snapshots taken before each successful mutation."""

    def __init__(self):
        self.frames = []
        self.undos = 0

    def depth(self):
        return len(self.frames)

    def record(self, store_obj):
        frame = store_obj.snapshot()
        self.frames.append(frame)
        if len(self.frames) > MAX_HISTORY:
            self.frames.pop(0)
        return len(self.frames)

    def discard(self):
        if len(self.frames) > 0:
            self.frames.pop()

    def undo(self, store_obj):
        if len(self.frames) == 0:
            return None
        frame = self.frames.pop()
        store_obj.restore(frame)
        self.undos += 1
        return len(self.frames)

    def reset(self):
        self.frames = []
        self.undos = 0
