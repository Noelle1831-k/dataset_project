"""Bounded undo stack of whole-store snapshots."""

UNDO_LIMIT = 100


class History:
    def __init__(self):
        self.entries = []
        self.limit = UNDO_LIMIT

    def push(self, op, snapshot):
        self.entries.append((op, snapshot))
        self.trim()

    def trim(self):
        overflow = len(self.entries) - self.limit
        while overflow > 0:
            self.entries.pop(0)
            overflow -= 1

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def empty(self):
        return len(self.entries) == 0

    def depth(self):
        return len(self.entries)
