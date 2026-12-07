"""Indexed asset repository with insertion ordering and counters."""

from domain import make_asset


class Registry:
    """Ordered asset store keyed by identifier."""

    def __init__(self):
        self._items = {}
        self._order = []
        self.registrations = 0

    def create(self, ident, width, height, base, intensity):
        """Insert a fresh asset; None signals a duplicate identifier."""
        if ident in self._items:
            return None
        asset = make_asset(ident, width, height, base, intensity)
        self._items[ident] = asset
        self._order.append(ident)
        self.registrations += 1
        return asset

    def find(self, ident):
        """Lookup helper returning None when the id is unknown."""
        return self._items.get(ident)

    def ids(self):
        """Identifiers in registration order."""
        return list(self._order)

    def items(self):
        """Assets in registration order."""
        return [self._items[ident] for ident in self._order]

    def count(self):
        return len(self._order)

    def sample_total(self):
        """Aggregate counter over loaded focus samples."""
        total = 0
        for asset in self.items():
            total += len(asset.samples)
        return total
