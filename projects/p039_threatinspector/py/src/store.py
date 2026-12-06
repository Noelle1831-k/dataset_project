"""Record container, indexing and capacity rules for ThreatInspector."""

CAPACITY = 1000


class Record:
    __slots__ = ("fid", "name", "score", "size", "cls", "flags", "quarantined")

    def __init__(self, fid, name, score, size, cls, flags):
        self.fid = fid
        self.name = name
        self.score = score
        self.size = size
        self.cls = cls
        self.flags = flags
        self.quarantined = False

    def snapshot(self):
        return (self.fid, self.name, self.score, self.size, self.cls,
                self.flags, self.quarantined)


class Store:
    def __init__(self):
        self.records = {}

    def count(self):
        return len(self.records)

    def get(self, fid):
        return self.records.get(fid)

    def has(self, fid):
        return fid in self.records

    def insert(self, rec):
        self.records[rec.fid] = rec
        return rec

    def erase(self, fid):
        return self.records.pop(fid, None)

    def all(self):
        return list(self.records.values())

    def sorted_ids(self):
        return sorted(self.records.keys())

    def at_capacity(self):
        return len(self.records) >= CAPACITY

    def rebuild(self, snapshot):
        rec = Record(snapshot[0], snapshot[1], snapshot[2],
                     snapshot[3], snapshot[4], snapshot[5])
        rec.quarantined = snapshot[6]
        return self.insert(rec)

    def scores(self):
        return [rec.score for rec in self.records.values()]
