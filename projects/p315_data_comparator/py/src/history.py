"""Bounded snapshot stack used for undo and rollback."""

from store import clone_store
from parser import MAX_HISTORY


class History:
    def __init__(self):
        self.stack = []
        self.revs = 0

    def push(self, store):
        self.stack.append(clone_store(store))
        self.revs += 1
        while len(self.stack) > MAX_HISTORY:
            self.stack.pop(0)

    def depth(self):
        return len(self.stack)

    def undo(self, store, count):
        if count > len(self.stack):
            return None
        restored = None
        for _ in range(count):
            restored = self.stack.pop()
        return restored

    def clear(self):
        self.stack = []
