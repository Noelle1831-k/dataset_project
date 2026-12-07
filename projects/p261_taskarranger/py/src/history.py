"""Bounded undo stack holding whole-state snapshots before each mutation."""

from store import task_from_tuple

HISTORY_LIMIT = 64


class History:
    def __init__(self, limit=HISTORY_LIMIT):
        self.limit = limit
        self.frames = []

    def depth(self):
        return len(self.frames)

    def record(self, state):
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append(state)

    def undo(self, store):
        if not self.frames:
            return False
        rows = self.frames.pop()
        store.tasks = {}
        store.ids = []
        for row in rows:
            store.add(task_from_tuple(row))
        return True

    def clear(self):
        self.frames = []
