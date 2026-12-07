"""Undo/rollback stack with bounded snapshot retention."""

LIMIT = 64


class History:
    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def push(self, snap):
        self.stack.append(snap)
        while len(self.stack) > LIMIT:
            self.stack.pop(0)

    def size(self):
        return len(self.stack)

    def undo(self, store):
        if not self.stack:
            return False
        snap = self.stack.pop()
        store.restore(snap)
        return True

    def peek_tick(self):
        if not self.stack:
            return -1
        return self.stack[-1][0]
