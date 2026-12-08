"""Indexed repository for threat artifacts and aggregate counters."""
from domain import Threat


class Repository:
    """Small in-memory index keyed by the stable artifact identifier."""

    def __init__(self):
        self._items = {}

    def add(self, item):
        """Insert a new artifact; duplicate policy belongs to the engine."""
        self._items[item.id] = item

    def replace(self, item):
        """Restore or overwrite an artifact without duplicate rejection."""
        self._items[item.id] = item

    def get(self, ident):
        """Return the live entity or None when the id is unknown."""
        return self._items.get(ident)

    def remove(self, ident):
        """Delete an artifact if present; used by registration rollback."""
        self._items.pop(ident, None)

    def all(self):
        """Stable lexical id order for all filters and reports."""
        return sorted(self._items.values(), key=lambda item: item.id)

    def counts(self):
        """Return total, active and quarantined cardinalities."""
        total = len(self._items)
        active = sum(1 for item in self._items.values() if not item.quarantined)
        return total, active, total - active

    def risks(self):
        """Expose current risk values for statistical rollups."""
        return [item.risk for item in self._items.values()]

    def zones(self):
        """Distinct zones, independent of artifact count."""
        return {item.zone for item in self._items.values()}
