class History:
    def __init__(self, limit=32):
        self.limit = limit
        self.stack = []

    def depth(self):
        return len(self.stack)

    def push(self, store):
        if len(self.stack) >= self.limit:
            self.stack.pop(0)
        self.stack.append(store.clone())

    def drop_last(self):
        if self.stack:
            self.stack.pop()

    def undo(self, store):
        if not self.stack:
            return None
        snapshot = self.stack.pop()
        store.restore(snapshot)
        return len(self.stack)


def commit_or_rollback(history, store, error):
    if error is not None:
        history.drop_last()
        return False
    return True
