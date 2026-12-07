"""Bounded undo stack that stores inverse snapshots for catalog mutations."""


class History:
    def __init__(self, limit=256):
        self.limit = limit
        self.stack = []

    def depth(self):
        return len(self.stack)

    def record(self, operation, snapshot):
        if len(self.stack) >= self.limit:
            self.stack.pop(0)
        self.stack.append((operation, snapshot))

    def undo(self, store):
        if not self.stack:
            return None
        operation, snapshot = self.stack.pop()
        pid = snapshot[0]
        if operation == "ADD":
            store.remove(pid)
        elif operation == "UPDATE":
            store.replace(snapshot)
        elif operation == "DELETE":
            store.restore(snapshot)
        else:
            return None
        return (operation, pid)


def perform_undo(store, history):
    result = history.undo(store)
    if result is None:
        return "ERR EMPTY"
    operation, pid = result
    return "OK UNDO " + operation + " " + pid
