"""Entity container and deterministic indexing for SecurityWatcher."""

KINDS = ("process", "file", "log")
STATUSES = ("open", "quarantined", "removed")


class Item:
    __slots__ = ("id", "kind", "risk", "obs", "status", "name")

    def __init__(self, item_id, kind, risk, name):
        self.id = item_id
        self.kind = kind
        self.risk = risk
        self.obs = 0
        self.status = "open"
        self.name = name

    def snapshot(self):
        return (self.id, self.kind, self.risk, self.obs, self.status, self.name)

    def restore(self, state):
        self.id, self.kind, self.risk, self.obs, self.status, self.name = state


class Store:
    def __init__(self):
        self.items = {}

    def size(self):
        return len(self.items)

    def get(self, item_id):
        return self.items.get(item_id)

    def insert(self, item):
        self.items[item.id] = item

    def erase(self, item_id):
        if item_id in self.items:
            del self.items[item_id]
            return True
        return False

    def ordered_ids(self):
        return sorted(self.items.keys())

    def select(self, status):
        rows = []
        for key in self.ordered_ids():
            item = self.items[key]
            if status == "ALL" or item.status == status:
                rows.append(item)
        return rows

    def active(self):
        rows = []
        for key in self.ordered_ids():
            item = self.items[key]
            if item.status != "removed":
                rows.append(item)
        return rows

    def counts(self):
        tally = {"open": 0, "quarantined": 0, "removed": 0}
        for key in self.ordered_ids():
            tally[self.items[key].status] += 1
        return tally
