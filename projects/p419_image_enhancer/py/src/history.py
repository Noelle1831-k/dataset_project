MAX_HISTORY = 4096


class History:
    """LIFO snapshots: each entry holds the image state before a mutation."""

    def __init__(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def record(self, iid, previous):
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        snapshot = previous.clone() if previous is not None else None
        self.entries.append((iid, snapshot))

    def undo(self, count, store):
        actual = 0
        while actual < count and self.entries:
            iid, previous = self.entries.pop()
            if previous is None:
                store.remove(iid)
            else:
                store.images[iid] = previous
            actual += 1
        return actual
