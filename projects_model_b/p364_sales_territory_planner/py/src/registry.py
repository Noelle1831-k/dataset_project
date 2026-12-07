"""Indexed territory repository and aggregate lifecycle counters."""
from dataclasses import replace


class Registry:
    """Own the active territory map and its mutation counters."""

    def __init__(self):
        self._items = {}
        self.total_registered = 0
        self.total_removed = 0

    def has(self, tid):
        """Check active membership."""
        return tid in self._items

    def get(self, tid):
        """Fetch an active entity, raising NOTFOUND when absent."""
        if tid not in self._items:
            raise ValueError("NOTFOUND")
        return self._items[tid]

    def add(self, entity):
        """Insert a new entity exactly once."""
        if entity.tid in self._items:
            raise ValueError("DUP")
        self._items[entity.tid] = entity
        self.total_registered += 1

    def replace(self, entity):
        """Replace an existing entity without changing counters."""
        if entity.tid not in self._items:
            raise ValueError("NOTFOUND")
        self._items[entity.tid] = entity

    def remove(self, tid):
        """Deactivate an entity and return the removed record."""
        if tid not in self._items:
            raise ValueError("NOTFOUND")
        entity = self._items.pop(tid)
        self.total_removed += 1
        return entity

    def entities(self):
        """Return active entities in stable ID order."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        """Return the number of active territories."""
        return len(self._items)

    def snapshot(self):
        """Capture the complete registry state for replay."""
        items = {key: replace(value) for key, value in self._items.items()}
        return {
            "items": items,
            "total_registered": self.total_registered,
            "total_removed": self.total_removed,
        }

    def restore(self, snapshot):
        """Restore a snapshot produced by this repository."""
        self._items = {key: replace(value)
                       for key, value in snapshot["items"].items()}
        self.total_registered = snapshot["total_registered"]
        self.total_removed = snapshot["total_removed"]
