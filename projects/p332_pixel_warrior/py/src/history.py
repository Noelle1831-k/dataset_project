"""Bounded undo log that stores detached whole-state snapshots."""

HISTORY_LIMIT = 1024


class UndoLog:
    """Stack of frames; oldest frames fall off once the cap is exceeded."""

    def __init__(self):
        self.frames = []
        self.limit = HISTORY_LIMIT

    def drop_oldest(self):
        if self.frames:
            del self.frames[0]

    def push(self, snapshot, verb):
        frame = {"snapshot": snapshot, "verb": verb}
        self.frames.append(frame)
        while len(self.frames) > self.limit:
            self.drop_oldest()

    def pop(self):
        if self.is_empty():
            return None
        return self.frames.pop()

    def is_empty(self):
        return len(self.frames) == 0

    def depth(self):
        return len(self.frames)

    def clear(self):
        self.frames = []
