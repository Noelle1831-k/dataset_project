"""Core record container, id lookup and capacity management."""

MAX_RECORDS = 4096


class Record:
    """One analyzed snippet: identity plus three integer metrics."""

    __slots__ = ("rid", "name", "n", "ops", "space")

    def __init__(self, rid, name, n, ops, space):
        self.rid = rid
        self.name = name
        self.n = n
        self.ops = ops
        self.space = space

    def snapshot(self):
        return (self.rid, self.name, self.n, self.ops, self.space)

    def copy(self):
        return Record(self.rid, self.name, self.n, self.ops, self.space)

    def get(self, field):
        if field == "n":
            return self.n
        if field == "ops":
            return self.ops
        return self.space

    def set(self, field, value):
        if field == "n":
            self.n = value
        elif field == "ops":
            self.ops = value
        else:
            self.space = value


class Store:
    """Insertion ordered record table with linear id lookup."""

    def __init__(self):
        self.items = []

    def count(self):
        return len(self.items)

    def find_index(self, rid):
        index = 0
        while index < len(self.items):
            if self.items[index].rid == rid:
                return index
            index += 1
        return -1

    def find(self, rid):
        index = self.find_index(rid)
        if index < 0:
            return None
        return self.items[index]

    def insert(self, record):
        if len(self.items) >= MAX_RECORDS:
            return False
        if self.find_index(record.rid) >= 0:
            return False
        self.items.append(record)
        return True

    def remove_at(self, index):
        record = self.items[index]
        del self.items[index]
        return record

    def restore(self, record):
        """Reinsert a previously deleted record without duplicating ids."""
        if self.find_index(record.rid) >= 0:
            return False
        self.items.append(record)
        return True

    def ordered(self):
        return sorted(self.items, key=lambda rec: rec.rid)
