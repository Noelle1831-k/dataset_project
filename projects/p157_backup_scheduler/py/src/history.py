class History:
    def __init__(self):
        self.stack = []

    def record(self, store):
        self.stack.append(store.clone())
        if len(self.stack) > 200:
            self.stack.pop(0)

    def undo(self):
        if not self.stack:
            return None
        return self.stack.pop()

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []


def rollback(history, store):
    restored = history.undo()
    if restored is None:
        return store, False
    return restored, True
