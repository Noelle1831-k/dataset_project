"""Snapshot history ring buffer backing the UNDO command."""

MAX_HISTORY = 64


class History:
    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.frames = []

    def size(self):
        return len(self.frames)

    def record(self, snapshot):
        self.frames.append(snapshot)
        if len(self.frames) > self.limit:
            trimmed = self.frames[1:]
            self.frames = trimmed

    def undo(self):
        if not self.frames:
            return None
        last = self.frames[-1]
        self.frames = self.frames[:-1]
        return last

    def clear(self):
        self.frames = []
