"""Undo stack recording complete inverse snapshots."""


class History:
    def __init__(self, capacity=4096):
        self.actions = []
        self.capacity = capacity

    def record(self, kind, record):
        if len(self.actions) >= self.capacity:
            return False
        self.actions.append((kind, dict(record)))
        return True

    def undo(self, store):
        if not self.actions:
            return None
        kind, record = self.actions.pop()
        if kind == "ADD":
            store.remove(record["id"])
        elif kind == "DELETE":
            store.insert(record)
        elif kind == "UPDATE":
            store.replace(record)
        else:
            return None
        return (kind, record["id"])

    def size(self):
        return len(self.actions)

    def clear(self):
        self.actions = []
