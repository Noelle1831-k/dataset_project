"""Bounded snapshot undo stack."""


DEFAULT_LIMIT = 100


class History:
    def __init__(self, limit=DEFAULT_LIMIT):
        self.stack = []
        self.limit = limit

    def record(self, snapshot):
        self.stack.append(snapshot)
        if len(self.stack) > self.limit:
            del self.stack[0]

    def depth(self):
        return len(self.stack)

    def undo(self, store):
        if not self.stack:
            return -1
        snapshot = self.stack.pop()
        store.restore(snapshot)
        return len(self.stack)

    def clear(self):
        self.stack = []


def undo(store, history):
    depth = history.undo(store)
    if depth < 0:
        return ["ERR EMPTY"]
    return ["OK UNDO %d" % depth]
