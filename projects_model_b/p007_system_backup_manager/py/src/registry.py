"""Indexed archive repository with aggregate counters and snapshots."""

from domain import Archive


class Registry:
    """Dict-backed archive index keyed by identifier."""

    def __init__(self):
        self._items = {}

    def add(self, archive):
        """Insert or replace an archive under its identifier."""
        self._items[archive.ident] = archive

    def get(self, ident):
        """Lookup helper returning None when the identifier is unknown."""
        return self._items.get(ident)

    def has(self, ident):
        """Membership probe used before duplicate inserts."""
        return ident in self._items

    def remove(self, ident):
        """Detach an archive, returning it or None."""
        return self._items.pop(ident, None)

    def count(self):
        """Number of live archives."""
        return len(self._items)

    def ids(self):
        """Canonical ascending identifier order."""
        return sorted(self._items.keys())

    def all_items(self):
        """All archives in canonical identifier order."""
        return [self._items[key] for key in self.ids()]

    def total_size(self):
        """Aggregate requested MB across the registry."""
        total = 0
        for archive in self._items.values():
            total += archive.size
        return total

    def total_units(self):
        """Aggregate compressed MB across the registry."""
        total = 0
        for archive in self._items.values():
            total += archive.effective()
        return total

    def snapshot(self):
        """Deep value copy for journal history entries."""
        return {key: archive.clone() for key, archive in self._items.items()}

    def load(self, snapshot):
        """Replace current state with a previously recorded snapshot."""
        self._items = {key: archive.clone() for key, archive in snapshot.items()}
