"""Bounded snapshot history and inverse state replay."""

MAX_HISTORY = 64


class History:
    def __init__(self):
        self.frames = []

    def record(self, store, action):
        self.frames.append((action, store.snapshot()))
        if len(self.frames) > MAX_HISTORY:
            self.frames.pop(0)

    def undo(self, store):
        if not self.frames:
            return None
        action, snapshot = self.frames.pop()
        store.restore(snapshot)
        return action

    def depth(self):
        return len(self.frames)

    def last_action(self):
        if not self.frames:
            return "-"
        return self.frames[-1][0]
