"""Mutation journal supporting exact inverse replay."""
class JournalEntry:
    __slots__ = ("kind", "rid", "before")
    def __init__(self, kind, rid, before):
        self.kind = kind
        self.rid = rid
        self.before = before

class Journal:
    def __init__(self):
        self.entries = []
    def record(self, kind, rid, before):
        self.entries.append(JournalEntry(kind, rid, before))
    def size(self):
        return len(self.entries)
    def undo(self, registry, steps):
        undone = 0
        while self.entries and undone < steps:
            entry = self.entries.pop()
            if entry.kind == "LOG":
                registry.remove(entry.rid)
            else:
                registry.replace(entry.before)
            undone += 1
        return undone
