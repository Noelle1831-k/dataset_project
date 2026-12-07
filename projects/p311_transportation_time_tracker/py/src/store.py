CAPACITY = 200


class Store:
    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.records = {}

    def count(self):
        return len(self.records)

    def get(self, rid):
        return self.records.get(rid)

    def has(self, rid):
        return rid in self.records

    def insert(self, rec):
        if len(self.records) >= self.capacity:
            return False
        self.records[rec["id"]] = rec
        return True

    def replace(self, rec):
        self.records[rec["id"]] = rec

    def remove(self, rid):
        if rid in self.records:
            del self.records[rid]
            return True
        return False

    def ids(self):
        return sorted(self.records.keys())

    def all_records(self):
        return [self.records[k] for k in sorted(self.records.keys())]


def snapshot(rec):
    copy = {}
    for key in ("id", "mode", "dist", "start", "traffic", "dur", "actual"):
        copy[key] = rec[key]
    return copy


def make_record(rid, mode, dist, start, traffic, dur):
    return {
        "id": rid,
        "mode": mode,
        "dist": dist,
        "start": start,
        "traffic": traffic,
        "dur": dur,
        "actual": None,
    }
