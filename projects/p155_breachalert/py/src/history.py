"""Bounded undo stack storing a snapshot of every mutated incident."""

from store import Item

HISTORY_LIMIT = 512


class Snapshot:
    __slots__ = ("existed", "iid", "sev", "risk", "asset", "state")

    def __init__(self, existed, item, iid):
        self.existed = existed
        self.iid = iid
        if item is None:
            self.sev = 0
            self.risk = 0
            self.asset = ""
            self.state = ""
        else:
            self.sev = item.sev
            self.risk = item.risk
            self.asset = item.asset
            self.state = item.state

    def to_item(self):
        return Item(self.iid, self.sev, self.risk, self.asset, self.state)


class History:
    def __init__(self, limit=HISTORY_LIMIT):
        self.limit = limit
        self.entries = []

    def record(self, existed, item, iid):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(Snapshot(existed, item, iid))

    def undo(self, store):
        if len(self.entries) == 0:
            return "ERR HISTORY"
        snap = self.entries.pop()
        idx = store.find(snap.iid)
        if idx >= 0:
            store.remove_at(idx)
        if snap.existed:
            code = store.insert(snap.to_item())
            if code is not None:
                return code
        return "OK UNDO %d" % len(self.entries)

    def size(self):
        return len(self.entries)
