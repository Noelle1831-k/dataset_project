"""Bounded undo stack holding full state snapshots before each mutation."""

try:
    from . import store
except ImportError:
    import store

MAX_DEPTH = 100


class History:
    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def push(self, snap):
        if len(self.stack) >= MAX_DEPTH:
            self.stack.pop(0)
        self.stack.append(snap)

    def can_undo(self):
        return len(self.stack) > 0

    def undo(self, state):
        if not self.stack:
            return False
        snap = self.stack.pop()
        store.restore(state, snap)
        return True

    def depth(self):
        return len(self.stack)
