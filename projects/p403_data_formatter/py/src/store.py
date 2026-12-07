"""In-memory record store and snapshot helpers."""


class Store:
    def __init__(self):
        self.records = {}

    def add(self, record):
        self.records[record["id"]] = record

    def get(self, rid):
        return self.records.get(rid)

    def remove(self, rid):
        return self.records.pop(rid, None)

    def size(self):
        return len(self.records)

    def ids(self):
        return sorted(self.records.keys())

    def all_records(self):
        return [self.records[rid] for rid in self.ids()]

    def snapshot(self):
        clone = {}
        for rid, record in self.records.items():
            clone[rid] = dict(record)
        return clone

    def restore(self, snapshot):
        self.records = {}
        for rid, record in snapshot.items():
            self.records[rid] = dict(record)


def copy_record(record):
    return {
        "id": record["id"],
        "name": record["name"],
        "score": record["score"],
        "city": record["city"],
        "active": record["active"],
    }
