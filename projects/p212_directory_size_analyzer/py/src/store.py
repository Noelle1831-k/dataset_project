"""Record container and insertion-ordered index for the analyzer."""

from parser import MAX_DIRS


class Dir:
    """One measured directory entry."""

    def __init__(self, did, name, size, owner, depth):
        self.id = did
        self.name = name
        self.size = size
        self.owner = owner
        self.depth = depth

    def clone(self):
        return Dir(self.id, self.name, self.size, self.owner, self.depth)

    def label(self):
        return "%d %s %d %s %d" % (self.id, self.name, self.size, self.owner, self.depth)


class Store:
    """Fixed-capacity directory table preserving insertion order."""

    def __init__(self):
        self.records = {}
        self.order = []
        self.capacity = MAX_DIRS

    def is_full(self):
        return len(self.records) >= self.capacity

    def has(self, did):
        return did in self.records

    def find(self, did):
        return self.records.get(did)

    def insert(self, record):
        self.records[record.id] = record
        self.order.append(record.id)

    def drop(self, did):
        record = self.records.pop(did, None)
        if record is None:
            return None
        position = 0
        while position < len(self.order):
            if self.order[position] == did:
                self.order.pop(position)
                break
            position += 1
        return record

    def snapshot(self):
        result = []
        for did in self.order:
            record = self.records.get(did)
            if record is not None:
                result.append(record.clone())
        return result

    def owner_index(self, owner):
        chosen = []
        for record in self.snapshot():
            if record.owner == owner:
                chosen.append(record)
        return chosen
