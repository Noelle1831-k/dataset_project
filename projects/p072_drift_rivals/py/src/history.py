"""Undo stack: record snapshots and replay inverse state transitions."""

class History:
    def __init__(self, limit=2000):
        self.items = []
        self.limit = limit

    def clear(self):
        self.items = []

    def push(self, snap):
        self.items.append(snap)
        if len(self.items) > self.limit:
            self.items.pop(0)

    def depth(self):
        return len(self.items)

    def rollback(self, world, k):
        if k <= 0 or k > len(self.items):
            return False
        target = None
        for step in range(k):
            target = self.items.pop()
        if target is None:
            return False
        world.restore(target)
        return True

    def peek_meta(self):
        if not self.items:
            return None
        meta, saved = self.items[-1]
        return (meta[1], meta[2], len(saved))
