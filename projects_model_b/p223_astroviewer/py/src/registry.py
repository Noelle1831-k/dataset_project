"""Indexed celestial repository with per-kind aggregate counters."""

from domain import kind_blank_counts

CAPACITY = 400


class Registry:
    """Primary key -> Entity map plus O(1) per-kind counters."""

    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.items = {}
        self.counts = kind_blank_counts()

    def size(self):
        """Number of live objects."""
        return len(self.items)

    def is_full(self):
        """Capacity guard consulted before any insertion."""
        return len(self.items) >= self.capacity

    def get(self, oid):
        """Lookup by identifier, None when absent."""
        return self.items.get(oid)

    def insert(self, ent):
        """Store a brand new entity and bump its kind counter."""
        self.items[ent.oid] = ent
        self.counts[ent.kind] = self.counts.get(ent.kind, 0) + 1
        return ent

    def drop(self, oid):
        """Remove an existing entity and decrement its kind counter."""
        ent = self.items.pop(oid)
        self.counts[ent.kind] = self.counts.get(ent.kind, 0) - 1
        return ent

    def replace(self, ent):
        """Overwrite an entity, migrating the counter when the kind changed."""
        old = self.items.get(ent.oid)
        if old is not None and old.kind != ent.kind:
            self.counts[old.kind] = self.counts.get(old.kind, 0) - 1
            self.counts[ent.kind] = self.counts.get(ent.kind, 0) + 1
        self.items[ent.oid] = ent
        return ent

    def live_ids(self):
        """Ascending identifier list, the canonical tie-break order."""
        return sorted(self.items.keys())

    def all_entities(self):
        """Entities in ascending identifier order."""
        return [self.items[oid] for oid in sorted(self.items.keys())]

    def count_of(self, kind):
        """Aggregate counter for one kind."""
        return self.counts.get(kind, 0)
