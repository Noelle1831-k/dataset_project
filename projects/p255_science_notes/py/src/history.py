from store import clone_store


class History:
    def __init__(self, limit=40):
        self.limit = limit
        self.stack = []

    def push(self, store):
        self.stack.append(clone_store(store))
        if len(self.stack) > self.limit:
            self.stack.pop(0)

    def discard(self):
        if self.stack:
            self.stack.pop()

    def depth(self):
        return len(self.stack)

    def has_undo(self):
        return self.depth() > 0

    def undo(self, store):
        if not self.has_undo():
            return store, "ERR EMPTY_HISTORY"
        restored = self.stack.pop()
        return restored, "OK UNDO"
