"""Bounded pre-state snapshot stack used for UNDO replay."""

MAX_DEPTH = 64


class History:
    def __init__(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []

    def record(self, store):
        self.stack.append(store.clone_items())
        if len(self.stack) > MAX_DEPTH:
            self.stack.pop(0)

    def undo(self, store):
        if len(self.stack) == 0:
            return False
        items = self.stack.pop()
        store.load_items(items)
        return True

    def peek_count(self):
        if len(self.stack) == 0:
            return 0
        return len(self.stack[-1])
