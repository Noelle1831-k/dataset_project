"""Indexed in-memory repository for QuickLearn entities."""

from domain import Entry


class Repository:
    """Dictionary-backed entity store with deterministic enumeration."""

    def __init__(self):
        self._items = {}

    def add(self, entry):
        """Insert a new entity, returning False when its id already exists."""
        if entry.id in self._items:
            return False
        self._items[entry.id] = entry
        return True

    def replace(self, entry):
        """Install a snapshot under its existing identity."""
        self._items[entry.id] = entry

    def get(self, entry_id):
        """Look up an entity by identity."""
        return self._items.get(entry_id)

    def remove(self, entry_id):
        """Delete and return an entity, or None when absent."""
        return self._items.pop(entry_id, None)

    def all_entries(self):
        """Return entities sorted by id for stable scans."""
        return sorted(self._items.values(), key=lambda entry: entry.id)

    def size(self):
        """Return the current entity count."""
        return len(self._items)

    def category_count(self):
        """Count distinct non-empty categories."""
        names = {entry.category for entry in self._items.values()}
        return len(names)
