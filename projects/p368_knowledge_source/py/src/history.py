"""Bounded snapshot history and inverse-state replay."""


class History:
    def __init__(self, limit=64):
        self.limit = limit
        self.frames = []

    def record(self, store, action):
        data = store.clone_data()
        self.frames.append((action, data))
        if len(self.frames) > self.limit:
            self.frames.pop(0)

    def size(self):
        return len(self.frames)

    def undo(self, store):
        if not self.frames:
            return None
        action, data = self.frames.pop()
        store.restore_data(data)
        return action

    def clear(self):
        self.frames = []
