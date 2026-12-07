"""Bounded undo journal storing inverse snapshots of task mutations."""

DEPTH = 100


class Journal:
    def __init__(self):
        self.records = []

    def push(self, tid, existed, old):
        if len(self.records) >= DEPTH:
            self.records.pop(0)
        self.records.append({"id": tid, "existed": existed, "old": old})

    def depth(self):
        return len(self.records)

    def clear(self):
        self.records = []

    def undo(self, store):
        if not self.records:
            return None
        record = self.records.pop()
        tid = record["id"]
        old = record["old"]
        if not record["existed"]:
            store.remove(tid)
            return tid
        if old is None:
            return None
        snapshot = dict(old)
        if store.find(tid) is None:
            if not store.insert(snapshot):
                return None
        else:
            store.replace(tid, snapshot)
        return tid
