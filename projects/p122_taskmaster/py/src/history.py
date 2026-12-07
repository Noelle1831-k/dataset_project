"""Bounded snapshot stack supporting one-step rollback."""

MAX_HISTORY = 100

class History:
    def __init__(self):
        self.frames = []

    def size(self):
        return len(self.frames)

    def clear(self):
        self.frames = []

    def record(self, snapshot):
        frame = [task.clone() for task in snapshot]
        if len(self.frames) >= MAX_HISTORY:
            self.frames.pop(0)
        self.frames.append(frame)

    def undo(self):
        if not self.frames:
            return None
        return self.frames.pop()

    def peek_size(self):
        if not self.frames:
            return 0
        return len(self.frames[-1])
