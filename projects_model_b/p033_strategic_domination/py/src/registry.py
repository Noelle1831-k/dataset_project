"""Indexed territory repository with ordered snapshots."""
from domain import MAX_TERRITORIES, clone_territory


class Registry:
    """Maintains ordered territories plus an id lookup index."""

    def __init__(self):
        self.items = []
        self.index = {}

    def all(self):
        return self.items

    def count(self):
        return len(self.items)

    def get(self, tid):
        return self.index.get(tid)

    def has(self, tid):
        return tid in self.index

    def add(self, item):
        if len(self.items) >= MAX_TERRITORIES:
            return False
        self.items.append(item)
        self.index[item.tid] = item
        return True

    def remove(self, tid):
        item = self.index.pop(tid, None)
        if item is None:
            return False
        self.items.remove(item)
        return True

    def clear(self):
        self.items = []
        self.index = {}

    def snapshot(self):
        """Return detached territory copies for the journal."""
        return [clone_territory(item) for item in self.items]
