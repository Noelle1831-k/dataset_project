"""Indexed repository of media records with uniqueness helpers."""
from domain import MediaFile, clone


class Registry:
    """Primary store keyed by file id; insertion order is irrelevant."""
    def __init__(self):
        self._items = {}

    def add(self, record):
        """Insert a new record, rejecting id or name collisions."""
        if record.fid in self._items:
            return False
        if self.name_used(record.name):
            return False
        self._items[record.fid] = record
        return True

    def get(self, fid):
        """Look up one live record."""
        return self._items.get(fid)

    def remove(self, fid):
        """Detach and return a record, or None when absent."""
        return self._items.pop(fid, None)

    def restore(self, record):
        """Reinsert a journaled value snapshot."""
        self._items[record.fid] = clone(record)

    def delete(self, fid):
        """Delete during rollback without raising for an absent id."""
        self._items.pop(fid, None)

    def count(self):
        """Number of live catalog entries."""
        return len(self._items)

    def name_used(self, name, exclude=None):
        """Global filename uniqueness test."""
        for record in self._items.values():
            if record.fid != exclude and record.name == name:
                return True
        return False

    def records(self):
        """Return records in deterministic id order."""
        return sorted(self._items.values(), key=lambda item: item.fid)

    def all_records(self):
        """Unsorted collection used by scans and aggregations."""
        return list(self._items.values())
