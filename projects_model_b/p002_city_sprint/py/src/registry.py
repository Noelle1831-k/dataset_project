"""Indexed racer repository with snapshot and aggregate support."""

from domain import Racer, STATUSES


class Repository:
    """Owns the mutable racer table used by all command handlers."""

    def __init__(self):
        self._items = {}

    def add(self, racer):
        """Insert a valid entity, rejecting duplicate identifiers."""
        if racer.racer_id in self._items:
            raise ValueError("duplicate")
        if not racer.valid():
            raise ValueError("invalid")
        self._items[racer.racer_id] = racer

    def get(self, racer_id):
        """Look up an entity by identifier or return None."""
        return self._items.get(racer_id)

    def all(self):
        """Return every entity in ascending identifier order."""
        return sorted(self._items.values(), key=lambda item: item.racer_id)

    def size(self):
        """Return the number of registered racers."""
        return len(self._items)

    def snapshot(self):
        """Build an independent copy suitable for rollback storage."""
        return [Racer(**vars(item)) for item in self._items.values()]

    def restore(self, snapshot):
        """Replace the live table with a recorded snapshot."""
        self._items = {item.racer_id: Racer(**vars(item)) for item in snapshot}

    def status_counts(self):
        """Count each status, including zero-count entries."""
        counts = {status: 0 for status in STATUSES}
        for item in self._items.values():
            counts[item.status] += 1
        return counts
