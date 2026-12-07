"""Indexed route repository with snapshot and aggregate helpers."""
from domain import MODES, copy_of, DomainError


class Registry:
    """Insertion-ordered map of route id -> Route plus aggregate counters."""

    __slots__ = ("items",)

    def __init__(self):
        self.items = {}

    def __len__(self):
        return len(self.items)

    def get(self, rid):
        """Look up one route or raise NOT_FOUND."""
        route = self.items.get(rid)
        if route is None:
            raise DomainError("NOT_FOUND")
        return route

    def add(self, route):
        """Insert a fresh route, rejecting duplicate identifiers."""
        if route.rid in self.items:
            raise DomainError("DUPLICATE")
        self.items[route.rid] = route
        return route

    def replace(self, route):
        """Overwrite an existing route after validation."""
        if route.rid not in self.items:
            raise DomainError("NOT_FOUND")
        self.items[route.rid] = route
        return route

    def remove(self, rid):
        """Delete one route and return it."""
        route = self.get(rid)
        del self.items[rid]
        return route

    def all_ids(self):
        return list(self.items.keys())

    def all_routes(self):
        """Return routes in insertion order for deterministic scanning."""
        return [self.items[rid] for rid in self.items]

    def snapshot(self):
        """Capture an immutable deep copy of the current state."""
        return [copy_of(route) for route in self.items.values()]

    def load(self, snapshot):
        """Replace the whole state from a recorded snapshot."""
        self.items = {}
        for route in snapshot:
            self.items[route.rid] = copy_of(route)

    def mode_counts(self):
        """Count routes per canonical mode, including zero buckets."""
        counts = {}
        for mode in MODES:
            counts[mode] = 0
        for route in self.items.values():
            counts[route.mode] += 1
        return counts
