"""Indexed immutable-pattern repository and aggregate counters."""
from domain import Pattern


class Registry:
    """Dictionary-backed store with O(1) identity lookup."""

    def __init__(self):
        self._items = {}

    def __len__(self):
        """Expose the current number of active layers."""
        return len(self._items)

    def exists(self, pid):
        """Check identity membership without creating an entry."""
        return pid in self._items

    def get(self, pid):
        """Return an entity or None for a missing identity."""
        return self._items.get(pid)

    def add(self, pattern):
        """Insert a new entity; callers reject duplicates first."""
        self._items[pattern.pid] = pattern

    def remove(self, pid):
        """Delete an entity that the operation layer already resolved."""
        del self._items[pid]

    def replace(self, pattern):
        """Install the next immutable revision of an existing entity."""
        self._items[pattern.pid] = pattern

    def all(self):
        """Return a stable identity-sorted list of active entities."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Capture a detached, restorable copy of the whole registry."""
        return {key: value.as_dict() for key, value in self._items.items()}

    def restore(self, snapshot):
        """Replace all state from a journal snapshot."""
        self._items = {key: Pattern(**value) for key, value in snapshot.items()}
