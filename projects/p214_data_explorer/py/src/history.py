"Snapshot undo stack with bounded depth and human readable labels."

MAX_HISTORY = 100


class History:
    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.items = []

    def record(self, store, label):
        self.items.append((store.clone(), label))
        self.trim()

    def trim(self):
        """Drop the oldest snapshots when the bounded stack overflows."""
        removed = 0
        while len(self.items) > self.limit:
            self.items.pop(0)
            removed += 1
        return removed

    def undo(self, store):
        if len(self.items) == 0:
            return None
        snapshot, label = self.items.pop()
        store.restore(snapshot)
        return label

    def depth(self):
        return len(self.items)

    def clear(self):
        self.items = []
