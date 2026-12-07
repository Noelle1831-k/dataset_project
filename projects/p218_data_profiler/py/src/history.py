"""Bounded undo stack storing complete record snapshots."""

MAX_HISTORY = 5000


class History:
    def __init__(self):
        self.stack = []

    def record(self, kind, snapshot):
        if len(self.stack) >= MAX_HISTORY:
            self.stack.pop(0)
        self.stack.append((kind, snapshot.copy()))

    def undo(self, store):
        if not self.stack:
            return None
        kind, snapshot = self.stack.pop()
        if kind == "create":
            store.remove(snapshot.id)
        elif kind == "delete":
            store.insert(snapshot.copy())
        else:
            store.rows[snapshot.id] = snapshot.copy()
        return kind, snapshot.id


def apply_undo(store, history):
    result = history.undo(store)
    if result is None:
        return "ERR NO_UNDO"
    return "OK UNDO " + result[0].upper() + " " + str(result[1])
