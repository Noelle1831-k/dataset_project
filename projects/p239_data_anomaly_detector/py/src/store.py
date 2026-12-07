"""Entity container: an insertion-ordered map of id -> integer value."""

CAPACITY = 500


class Dataset:
    """Holds records plus the mutation counter used by the history module."""

    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.records = {}
        self.version = 0

    def count(self):
        return len(self.records)

    def has(self, ident):
        return ident in self.records

    def get(self, ident):
        return self.records.get(ident)

    def raw_put(self, ident, value):
        """Unchecked write used by history replay (never enforces capacity)."""
        self.records[ident] = value

    def raw_remove(self, ident):
        """Unchecked erase used by history replay."""
        if ident in self.records:
            del self.records[ident]

    def can_insert(self, extra):
        return len(self.records) + extra <= self.capacity

    def touch(self):
        self.version += 1
        return self.version

    def ids(self):
        return list(self.records.keys())

    def values(self):
        return [self.records[ident] for ident in self.records]

    def pairs(self):
        return [(ident, self.records[ident]) for ident in self.records]

    def snapshot(self):
        """Plain dict copy kept for deterministic replay bookkeeping."""
        return dict(self.records)
