"""In-memory file inventory with stable indexed lookup."""


class FileStore:
    def __init__(self):
        self.files = []
        self.index = {}
        self.next_slot = 0

    def find(self, ident):
        slot = self.index.get(ident)
        if slot is None:
            return None
        return self.files[slot]

    def insert(self, record):
        if record["id"] in self.index:
            return False
        slot = len(self.files)
        self.files.append(dict(record))
        self.index[record["id"]] = slot
        if record["id"] > self.next_slot:
            self.next_slot = record["id"]
        return True

    def remove(self, ident):
        slot = self.index.pop(ident, None)
        if slot is None:
            return None
        removed = self.files[slot]
        last = self.files.pop()
        if slot < len(self.files):
            self.files[slot] = last
            self.index[last["id"]] = slot
        return removed

    def replace(self, record):
        slot = self.index.get(record["id"])
        if slot is None:
            return False
        self.files[slot] = dict(record)
        return True

    def all(self):
        return self.files

    def count(self):
        return len(self.files)

    def clear(self):
        self.files = []
        self.index = {}
        self.next_slot = 0
