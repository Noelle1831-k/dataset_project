"""Indexed repository for character classes."""

from domain import ROLE_ORDER, clone_entry


class Registry:
    """A mutable id-indexed collection with aggregate helpers."""

    def __init__(self):
        self._items = {}
        self._lookups = 0

    def get(self, identifier):
        """Look up one class, returning None when absent."""
        self._lookups += 1
        return self._items.get(identifier)

    def add(self, entry):
        """Insert an entry and report whether the id was already present."""
        if entry.id in self._items:
            return False
        self._items[entry.id] = clone_entry(entry)
        return True

    def remove(self, identifier):
        """Remove an id, returning the erased entry or None."""
        entry = self._items.pop(identifier, None)
        return None if entry is None else clone_entry(entry)

    def replace(self, entry):
        """Replace an existing id with a validated clone."""
        if entry.id not in self._items:
            return False
        self._items[entry.id] = clone_entry(entry)
        return True

    def all_items(self):
        """Return all entries sorted by identifier."""
        return [clone_entry(self._items[key]) for key in sorted(self._items)]

    def count(self):
        """Return the number of registered classes."""
        return len(self._items)

    def role_counts(self):
        """Count entries for each canonical role."""
        counts = {role: 0 for role in ROLE_ORDER}
        for entry in self._items.values():
            counts[entry.role] = counts.get(entry.role, 0) + 1
        return counts

    def snapshot(self):
        """Capture a deep, deterministic state for the journal."""
        return self.all_items()

    def restore(self, items):
        """Replace current state with a journal snapshot."""
        self._items = {entry.id: clone_entry(entry) for entry in items}
