"""Indexed territory repository with aggregate counters and snapshot support."""
import domain


class TerritoryRegistry:
    """Owns the active world and exposes id-indexed lookup helpers."""

    def __init__(self):
        self.items = {}

    def reset(self, regions):
        """Replace the world with a freshly generated roster."""
        world = domain.make_world(regions)
        self.items = {territory.tid: territory for territory in world}

    def get(self, tid):
        """Return a territory or None when the id is absent."""
        return self.items.get(tid)

    def all(self):
        """Return territories in ascending id order."""
        return [self.items[tid] for tid in sorted(self.items)]

    def owned(self):
        """Return empire-held territories sorted by id."""
        return [t for t in self.all() if t.owner == 1]

    def count(self):
        """Number of registered regions."""
        return len(self.items)

    def owned_count(self):
        """Number of regions controlled by the empire."""
        return sum(1 for t in self.items.values() if t.owner == 1)

    def total_value(self, owner=None):
        """Sum value across all regions or a selected owner."""
        total = 0
        for territory in self.items.values():
            if owner is None or territory.owner == owner:
                total += territory.value
        return total

    def total_power(self, owner=None):
        """Sum defensive power across all regions or a selected owner."""
        total = 0
        for territory in self.items.values():
            if owner is None or territory.owner == owner:
                total += territory.power()
        return total

    def snapshot(self):
        """Copy every territory into a restorable journal frame."""
        return tuple(domain.clone_territory(t) for t in self.all())

    def restore(self, frame):
        """Rehydrate the registry from a copied journal frame."""
        self.items = {territory.tid: domain.clone_territory(territory)
                      for territory in frame}
        return len(self.items)
