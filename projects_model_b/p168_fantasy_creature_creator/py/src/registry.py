"""Indexed creature repository, lookup helpers and aggregate counters."""

from domain import clone

CAPACITY = 256


class Registry:
    """Insertion-ordered repository keyed by creature id."""

    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.items = {}
        self.order = []

    def size(self):
        """Number of resident creatures."""
        return len(self.order)

    def has(self, cid):
        """Constant-time membership probe."""
        return cid in self.items

    def get(self, cid):
        """Return the creature or None when the id is unknown."""
        return self.items.get(cid)

    def is_full(self):
        """Capacity guard checked before any insert."""
        return len(self.order) >= self.capacity

    def add(self, creature):
        """Insert a new creature; callers guarantee id uniqueness."""
        self.items[creature.cid] = creature
        self.order.append(creature.cid)

    def remove(self, cid):
        """Drop a creature and compact the insertion order."""
        del self.items[cid]
        self.order.remove(cid)

    def all(self):
        """Snapshot-ordered list of live creatures."""
        return [self.items[cid] for cid in self.order]

    def snapshot(self):
        """Deep copy of ordering and records for the journal."""
        ids = list(self.order)
        records = {cid: clone(self.items[cid]) for cid in ids}
        return (ids, records)

    def restore(self, snapshot):
        """Overwrite the whole repository from a journal snapshot."""
        ids, records = snapshot
        self.order = list(ids)
        self.items = {cid: clone(records[cid]) for cid in ids}

    def species_counts(self):
        """Sorted (species, count) pairs used by the stats rollup."""
        counts = {}
        for creature in self.all():
            counts[creature.species] = counts.get(creature.species, 0) + 1
        return sorted(counts.items())
