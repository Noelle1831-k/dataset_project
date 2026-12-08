"""Indexed in-memory repository for trend series."""

from domain import MAX_SERIES, ST_DUP, ST_LIMIT, ST_OK


class Registry:
    """Dictionary-backed repository with deterministic ID ordering."""

    def __init__(self):
        self._items = {}

    def find(self, series_id):
        """Return a series or None without raising."""
        return self._items.get(series_id)

    def add(self, series):
        """Insert a unique entity while enforcing repository capacity."""
        if series.series_id in self._items:
            return ST_DUP
        if len(self._items) >= MAX_SERIES:
            return ST_LIMIT
        self._items[series.series_id] = series
        return ST_OK

    def remove(self, series_id):
        """Delete an entity if present."""
        if series_id not in self._items:
            return False
        del self._items[series_id]
        return True

    def ordered(self):
        """Return entities in ascending ID order."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)

    def total_points(self):
        """Sum observations across every registered stream."""
        total = 0
        for series in self._items.values():
            total += len(series.values)
        return total
