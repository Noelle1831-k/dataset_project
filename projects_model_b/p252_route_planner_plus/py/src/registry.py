"""Indexed route repository and aggregate counters."""


class RouteRegistry:
    """A deterministic id-keyed collection of immutable routes."""

    def __init__(self):
        self._items = {}

    def has(self, rid):
        """Return whether the identifier currently exists."""
        return rid in self._items

    def get(self, rid):
        """Look up a route, returning None when absent."""
        return self._items.get(rid)

    def put(self, route):
        """Insert or replace a route atomically."""
        self._items[route.rid] = route

    def remove(self, rid):
        """Delete a route and report whether it existed."""
        if rid not in self._items:
            return False
        del self._items[rid]
        return True

    def routes(self):
        """Return routes in insertion order for deterministic scans."""
        return list(self._items.values())

    def count(self):
        """Return the number of live routes."""
        return len(self._items)

    def mode_counts(self):
        """Count live routes per transportation mode."""
        counts = {"WALK": 0, "BUS": 0, "CAR": 0}
        for route in self._items.values():
            counts[route.mode] += 1
        return counts
