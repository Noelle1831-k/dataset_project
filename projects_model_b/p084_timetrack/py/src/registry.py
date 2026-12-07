"""Indexed activity repository with aggregate counters."""


class Registry:
    """Owns active activities and exposes deterministic lookup helpers."""

    def __init__(self):
        self._items = {}

    def find(self, ident):
        """Return an activity or None."""
        return self._items.get(ident)

    def insert(self, activity):
        """Store a new activity."""
        self._items[activity.ident] = activity

    def replace_minutes(self, ident, minutes):
        """Replace minutes while preserving category and insertion order."""
        current = self._items[ident]
        updated = type(current)(current.ident, current.category, minutes)
        self._items[ident] = updated
        return updated

    def remove(self, ident):
        """Remove an activity and return it."""
        return self._items.pop(ident)

    def entries(self):
        """Return active activities in repository order."""
        return list(self._items.values())

    def active_count(self):
        """Count active activities."""
        return len(self._items)

    def total_minutes(self):
        """Sum all active minutes."""
        total = 0
        for activity in self._items.values():
            total += activity.minutes
        return total

    def snapshot(self):
        """Capture a shallow immutable copy suitable for rollback."""
        return tuple(self._items.values())

    def restore(self, snapshot):
        """Replace repository contents from a snapshot."""
        self._items = {activity.ident: activity for activity in snapshot}
