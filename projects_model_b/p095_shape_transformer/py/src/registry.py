"""Indexed shape repository with snapshots and aggregate counters."""

from domain import CIRCLE, POLYGON, RECT
MAX_SHAPES = 256


class Registry:
    """Dictionary-backed entity store; ordering is always explicit by id."""
    def __init__(self):
        self._items = {}

    def get(self, ident):
        """Look up one entity without exposing iteration order."""
        return self._items.get(ident)

    def add(self, shape):
        """Insert a new entity, returning False when full."""
        if len(self._items) >= MAX_SHAPES:
            return False
        self._items[shape.ident] = shape
        return True

    def remove(self, ident):
        """Delete an entity and return it, or None."""
        return self._items.pop(ident, None)

    def count(self):
        """Number of live shapes."""
        return len(self._items)

    def ordered(self):
        """All shapes in ascending id order for stable queries."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Deep copy the live map for a journal entry."""
        return {key: value.clone() for key, value in self._items.items()}

    def restore(self, snapshot):
        """Replace state from a journal snapshot, cloning it defensively."""
        self._items = {key: value.clone() for key, value in snapshot.items()}

    def type_counts(self):
        """Count rect, circle, and polygon entities."""
        counts = {RECT: 0, CIRCLE: 0, POLYGON: 0}
        for shape in self._items.values():
            counts[shape.kind] += 1
        return counts
