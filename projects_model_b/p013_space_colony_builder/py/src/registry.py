"""Indexed colony repository and aggregate counters."""


class Repository:
    """Identifier-indexed colony storage."""

    def __init__(self):
        self._items = {}

    def count(self):
        """Number of currently registered colonies."""
        return len(self._items)

    def has(self, ident):
        """Fast membership check before lookup or mutation."""
        return ident in self._items

    def add(self, colony):
        """Insert a new colony under its identifier."""
        self._items[colony.ident] = colony

    def find(self, ident):
        """Return a colony reference or None when absent."""
        if not self.has(ident):
            return None
        return self._items[ident]

    def replace(self, colony):
        """Overwrite an existing colony reference after rollback."""
        self._items[colony.ident] = colony

    def all_items(self):
        """Return a stable list of all colonies for scanning."""
        return list(self._items.values())

    def identifiers(self):
        return sorted(self._items.keys())
