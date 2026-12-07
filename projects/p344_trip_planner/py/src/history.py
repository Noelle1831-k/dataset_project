"""Bounded undo stack with inverse replay for route mutations."""

MAX_HISTORY = 500


class History:
    def __init__(self):
        self.actions = []

    def record(self, op, before, after):
        if len(self.actions) >= MAX_HISTORY:
            self.actions.pop(0)
        self.actions.append((op, before, after))

    def empty(self):
        return len(self.actions) == 0

    def undo(self, store):
        if self.empty():
            return ["ERR EMPTY_HISTORY"]
        op, before, after = self.actions.pop()
        if op == "ADD":
            if after is not None:
                store.remove(after.rid)
            return ["OK UNDO ADD %d" % after.rid]
        if op == "DEL":
            if before is not None and store.get(before.rid) is None:
                store.insert(before.copy())
            return ["OK UNDO DEL %d" % before.rid]
        if before is not None:
            store.insert(before.copy())
            return ["OK UNDO UPDATE %d" % before.rid]
        return ["ERR EMPTY_HISTORY"]
