"""Indexed kingdom repository and aggregate counters."""
from domain import snapshot


class Registry:
    """Insertion-ordered repository keyed by kingdom identifier."""

    def __init__(self):
        self.items = {}
        self.created = 0
        self.mutations = 0

    def add(self, kingdom):
        self.items[kingdom.kid] = kingdom
        self.created += 1

    def get(self, kid):
        return self.items.get(kid)

    def has(self, kid):
        return kid in self.items

    def all(self):
        return list(self.items.values())

    def count(self):
        return len(self.items)

    def snapshot(self):
        """Capture every kingdom in insertion order."""
        return [snapshot(k) for k in self.items.values()]

    def restore(self, records):
        """Replace repository contents from a journal snapshot."""
        from domain import restore
        self.items = {k.kid: k for k in (restore(r) for r in records)}
        self.mutations += 1

    def active_count(self):
        return sum(1 for k in self.items.values() if k.status == "ACTIVE")
