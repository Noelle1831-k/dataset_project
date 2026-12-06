class History:
    def __init__(self):
        self.entries = []

    def record(self, kind, ident, previous):
        self.entries.append({"kind": kind, "id": ident, "old": previous})

    def empty(self):
        return len(self.entries) == 0

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()


def undo(store, history):
    entry = history.pop()
    if entry is None:
        return None
    if entry["kind"] == "ADD":
        store.remove(entry["id"])
    else:
        store.restore(entry["old"])
    return entry
