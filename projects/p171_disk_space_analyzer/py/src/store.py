"""Entry containers, indexing and capacity control."""

CAPACITY = 500
HISTORY_LIMIT = 2000


class Entry:
    __slots__ = ("eid", "name", "size", "folder")

    def __init__(self, eid, name, size, folder):
        self.eid = eid
        self.name = name
        self.size = size
        self.folder = folder


class Store:
    def __init__(self):
        self.entries = {}
        self.order = []
        self.keys = {}
        self.next_id = 1
        self.touched = 0

    def count(self):
        return len(self.order)

    def is_full(self):
        return len(self.order) >= CAPACITY

    def key_for(self, name, folder):
        return folder + "/" + name

    def has_key(self, name, folder):
        return self.key_for(name, folder) in self.keys

    def allocate_id(self):
        eid = self.next_id
        self.next_id = eid + 1
        return eid

    def insert(self, entry):
        self.entries[entry.eid] = entry
        self.order.append(entry.eid)
        self.keys[self.key_for(entry.name, entry.folder)] = entry.eid
        self.touched += 1
        return entry

    def create(self, name, size, folder):
        eid = self.allocate_id()
        return self.insert(Entry(eid, name, size, folder))

    def get(self, eid):
        return self.entries.get(eid)

    def remove(self, eid):
        entry = self.entries.pop(eid, None)
        if entry is None:
            return None
        if eid in self.order:
            self.order.remove(eid)
        self.keys.pop(self.key_for(entry.name, entry.folder), None)
        self.touched += 1
        return entry

    def restore(self, entry):
        if self.has_key(entry.name, entry.folder):
            return None
        return self.insert(entry)

    def set_size(self, eid, size):
        entry = self.get(eid)
        if entry is None:
            return None
        entry.size = size
        self.touched += 1
        return entry

    def reclaim(self, eid):
        if self.next_id == eid + 1:
            self.next_id = eid

    def live(self):
        rows = []
        for eid in self.order:
            entry = self.entries.get(eid)
            if entry is not None:
                rows.append(entry)
        return rows
