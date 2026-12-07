"""Indexed target repository and aggregate counters."""
from domain import clone_target


class Registry:
    """Dictionary-backed mission registry with explicit snapshot helpers."""

    def __init__(self):
        self._items = {}
        self.registered_total = 0

    def count(self):
        """Return the number of live contracts."""
        return len(self._items)

    def get(self, ident):
        """Return a live target or None without exposing a mutation handle."""
        return self._items.get(ident)

    def has(self, ident):
        """Check membership by canonical id."""
        return ident in self._items

    def put(self, target):
        """Insert or replace a target, returning the previous entity."""
        previous = self._items.get(target.id)
        self._items[target.id] = target
        return previous

    def add(self, target):
        """Register a brand-new entity exactly once."""
        self._items[target.id] = target
        self.registered_total += 1

    def remove(self, ident):
        """Delete an entity and return it, or None when absent."""
        return self._items.pop(ident, None)

    def all(self):
        """Return a stable list of live entities."""
        return list(self._items.values())

    def snapshot(self):
        """Return detached copies for safe journal or rollback use."""
        return {ident: clone_target(target) for ident, target in self._items.items()}
