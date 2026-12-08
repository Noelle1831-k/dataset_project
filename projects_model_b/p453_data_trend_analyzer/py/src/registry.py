"""Indexed in-memory series repository with aggregate counters."""

from domain import make_series


class Registry:
    """Dictionary-backed repository preserving explicit id lookup."""

    def __init__(self):
        self._items = {}

    def create(self, series):
        """Insert a new series; callers have already checked uniqueness."""
        self._items[series.ident] = series
        return series

    def get(self, ident):
        """Return a series or None when the id is unknown."""
        return self._items.get(ident)

    def remove(self, ident):
        """Delete a full series and report whether it existed."""
        if ident not in self._items:
            return False
        del self._items[ident]
        return True

    def clear(self):
        """Empty the repository before a history replay."""
        self._items = {}

    def ids(self):
        """Return series ids in canonical ascending order."""
        return sorted(self._items.keys())

    def series(self):
        """Return entity references sorted by id for stable scans."""
        return [self._items[key] for key in self.ids()]

    def count(self):
        """Number of registered series."""
        return len(self._items)

    def point_total(self):
        """Total observations across the repository."""
        total = 0
        for item in self._items.values():
            total += len(item.points)
        return total


class RegistrySnapshot:
    """Read-only projection used by rank and report formatters."""

    def __init__(self, registry):
        self._registry = registry

    def all_series(self):
        """Expose a fresh ascending-id list of series."""
        return self._registry.series()

    def size(self):
        """Series count for empty-output decisions."""
        return self._registry.count()
