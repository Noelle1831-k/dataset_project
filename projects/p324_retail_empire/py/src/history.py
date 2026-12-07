"""Bounded undo stack holding whole-store snapshots."""


class History:
    """Records one full snapshot before each mutating command."""

    def __init__(self, limit):
        self.limit = limit
        self.frames = []

    def push(self, snapshot):
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append(snapshot)

    def pop(self):
        if not self.frames:
            return None
        return self.frames.pop()

    def depth(self):
        return len(self.frames)

    def clear(self):
        self.frames = []


def record(history, store):
    history.push(store.snapshot())


def rollback(history, store):
    snapshot = history.pop()
    if snapshot is None:
        return False
    store.restore(snapshot)
    return True
