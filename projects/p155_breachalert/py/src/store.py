"""Incident container kept sorted by ascending id with binary lookup."""

CAPACITY = 4000


class Item:
    __slots__ = ("iid", "sev", "risk", "asset", "state")

    def __init__(self, iid, sev, risk, asset, state):
        self.iid = iid
        self.sev = sev
        self.risk = risk
        self.asset = asset
        self.state = state

    def clone(self):
        return Item(self.iid, self.sev, self.risk, self.asset, self.state)


class Store:
    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.items = []

    def find(self, iid):
        lo = 0
        hi = len(self.items) - 1
        while lo <= hi:
            mid = (lo + hi) // 2
            cur = self.items[mid].iid
            if cur == iid:
                return mid
            if cur < iid:
                lo = mid + 1
            else:
                hi = mid - 1
        return -1

    def insert(self, item):
        if len(self.items) >= self.capacity:
            return "ERR FULL"
        pos = len(self.items)
        for i in range(len(self.items)):
            if self.items[i].iid > item.iid:
                pos = i
                break
        self.items.insert(pos, item)
        return None

    def remove_at(self, idx):
        if idx < 0 or idx >= len(self.items):
            return None
        return self.items.pop(idx)

    def count(self):
        return len(self.items)
