"""Snapshot stack supporting deterministic multi-step rollback."""


class History:
    def __init__(self, limit=2000):
        self.limit = limit
        self.stack = []

    def remember(self, store):
        if len(self.stack) >= self.limit:
            del self.stack[0]
        self.stack.append(store.snapshot())

    def depth(self):
        return len(self.stack)

    def undo(self, store, count):
        if count < 1 or count > len(self.stack):
            return False
        target = len(self.stack) - count
        snapshot = self.stack[target]
        store.restore(snapshot)
        del self.stack[target:]
        return True

    def clear(self):
        self.stack = []
