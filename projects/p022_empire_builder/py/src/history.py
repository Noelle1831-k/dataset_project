"""Bounded undo stack holding empire snapshots."""

import store

MAX_DEPTH = 20


class History:
    def __init__(self):
        self.frames = []

    def clear(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, emp):
        self.frames.append(store.capture(emp))
        while len(self.frames) > MAX_DEPTH:
            del self.frames[0]

    def undo(self, emp):
        if not self.frames:
            return None
        snap = self.frames.pop()
        store.restore(emp, snap)
        return len(self.frames)

    def last_turn(self):
        if not self.frames:
            return -1
        return self.frames[-1][5]
