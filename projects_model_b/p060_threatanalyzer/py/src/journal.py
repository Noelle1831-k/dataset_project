"""Undo journal holding before/after entity snapshots."""
from dataclasses import dataclass

@dataclass
class Entry:
    kind: str
    before: object
    after: object

class JournalLog:
    def __init__(self):
        self.entries = []

    def record(self, kind, before, after):
        if kind not in ("add", "update", "remove"):
            raise ValueError("unknown journal kind")
        self.entries.append(Entry(kind, before, after))

    def rewind(self, steps):
        return [self.entries.pop() for _ in range(steps)]

    def pop(self):
        return self.entries.pop()

    def __len__(self):
        return len(self.entries)

    def count(self):
        return len(self.entries)
