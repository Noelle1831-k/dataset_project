"""Entity container holding tracked files plus capacity bookkeeping."""

from parser import ext_of

DEFAULT_CAPACITY = 100000


class Store:
    def __init__(self):
        self.records = {}
        self.capacity = DEFAULT_CAPACITY
        self.order = 0

    def count(self):
        return len(self.records)

    def has(self, fid):
        return fid in self.records

    def get(self, fid):
        if fid not in self.records:
            return None
        return self.records[fid]

    def is_full(self):
        return len(self.records) >= self.capacity

    def insert(self, fid, size, path):
        if fid in self.records:
            return False
        if self.is_full():
            return False
        self.order += 1
        record = {
            "id": fid,
            "size": size,
            "path": path,
            "ext": ext_of(path),
            "seq": self.order,
        }
        self.records[fid] = record
        return True

    def remove(self, fid):
        record = self.get(fid)
        if record is None:
            return None
        del self.records[fid]
        return record

    def update_size(self, fid, size):
        record = self.get(fid)
        if record is None:
            return None
        previous = record["size"]
        record["size"] = size
        return previous

    def restore(self, fid, size, path):
        if fid in self.records:
            return False
        self.order += 1
        self.records[fid] = {
            "id": fid,
            "size": size,
            "path": path,
            "ext": ext_of(path),
            "seq": self.order,
        }
        return True

    def set_capacity(self, capacity):
        self.capacity = capacity

    def total_bytes(self):
        total = 0
        for record in self.records.values():
            total += record["size"]
        return total

    def all_records(self):
        return list(self.records.values())

    def sizes(self):
        values = []
        for record in self.records.values():
            values.append(record["size"])
        return values
