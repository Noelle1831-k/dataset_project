"""Indexed entity repository with aggregate counters and deep snapshots."""

from domain import copy_entry

MAX_ENTRIES = 256


class Registry:
    """Primary key index over scheduled financial entities."""

    def __init__(self):
        self._items = {}
        self._mutations = 0

    def count(self):
        """Number of live entities."""
        return len(self._items)

    def contains(self, entry_id):
        """True when the identifier is present."""
        return entry_id in self._items

    def get(self, entry_id):
        """Look up one entity or None."""
        return self._items.get(entry_id)

    def entries(self):
        """All entities in insertion order."""
        return list(self._items.values())

    def add(self, entry):
        """Insert a new entity, refusing duplicates and overflow."""
        if entry.entry_id in self._items:
            return "E_DUP"
        if len(self._items) >= MAX_ENTRIES:
            return "E_RANGE"
        self._items[entry.entry_id] = copy_entry(entry)
        return "OK"

    def replace(self, entry):
        """Overwrite an existing entity in place."""
        if entry.entry_id not in self._items:
            return "E_NOTFOUND"
        self._items[entry.entry_id] = copy_entry(entry)
        return "OK"

    def remove(self, entry_id):
        """Delete an entity, returning it or None."""
        if entry_id not in self._items:
            return None
        return self._items.pop(entry_id)

    def snapshot(self):
        """Deep copy of the current state, safe to journal."""
        return {key: copy_entry(value) for key, value in self._items.items()}

    def restore(self, snapshot):
        """Replace all state with an independent copy of a snapshot."""
        self._items = {key: copy_entry(value) for key, value in snapshot.items()}
