"""Undo stack holding full pre-mutation snapshots."""

MAX_UNDO = 400


class History:
    def __init__(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, state):
        if len(self.frames) >= MAX_UNDO:
            del self.frames[0]
        self.frames.append(state.clone())

    def drop(self):
        if self.frames:
            del self.frames[-1]

    def undo(self, state):
        if not self.frames:
            return False
        frame = self.frames.pop()
        state.restore(frame)
        return True

    def clear(self):
        self.frames = []
