"""Bounded snapshot stack providing undo and inverse state replay."""

CAPACITY = 64


class History:
    def __init__(self):
        self.frames = []

    def reset(self):
        self.frames = []

    def trim(self):
        overflow = len(self.frames) - CAPACITY
        while overflow > 0:
            self.frames.pop(0)
            overflow -= 1

    def push(self, store):
        self.trim()
        self.frames.append(store.snapshot())

    def depth(self):
        return len(self.frames)

    def undo(self, store):
        if not self.frames:
            return False
        snap = self.frames.pop()
        store.restore(snap)
        return True


