class CodeFile:
    __slots__ = ("file_id", "lang", "loc", "indent", "depth", "docs", "unused")

    def __init__(self, file_id, lang, loc, indent, depth, docs, unused):
        self.file_id = file_id
        self.lang = lang
        self.loc = loc
        self.indent = indent
        self.depth = depth
        self.docs = docs
        self.unused = unused

    def snapshot(self):
        return (self.lang, self.loc, self.indent, self.depth, self.docs, self.unused)

    def restore(self, state):
        self.lang = state[0]
        self.loc = state[1]
        self.indent = state[2]
        self.depth = state[3]
        self.docs = state[4]
        self.unused = state[5]
        return self

    def clone(self):
        return CodeFile(self.file_id, *self.snapshot())


class Store:
    def __init__(self, capacity=1000):
        self.capacity = capacity
        self.records = {}

    def count(self):
        return len(self.records)

    def contains(self, file_id):
        return file_id in self.records

    def get(self, file_id):
        return self.records.get(file_id)

    def add(self, record):
        if len(self.records) >= self.capacity:
            return False
        if record.file_id in self.records:
            return False
        self.records[record.file_id] = record
        return True

    def remove(self, file_id):
        if file_id not in self.records:
            return None
        return self.records.pop(file_id)

    def restore(self, record):
        if record is None:
            return False
        if record.file_id not in self.records and len(self.records) >= self.capacity:
            return False
        self.records[record.file_id] = record.clone()
        return True

    def identifiers(self):
        return sorted(self.records.keys())

    def values(self):
        return [self.records[key] for key in self.identifiers()]
