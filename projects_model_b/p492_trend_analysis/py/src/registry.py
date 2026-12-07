"""Indexed repository for trend entities."""

from domain import MAX_ITEMS


class Registry:
    """Case-sensitive id index with bounded capacity."""

    def __init__(self):
        self._items = {}

    def add(self, entity):
        """Insert a new entity, returning DUP, FULL or None."""
        if entity.id in self._items:
            return "DUP"
        if len(self._items) >= MAX_ITEMS:
            return "FULL"
        self._items[entity.id] = entity
        return None

    def put(self, entity):
        """Insert or replace an entity (used by rollback replay)."""
        self._items[entity.id] = entity

    def discard(self, ident):
        """Delete by id without regarding absence as an error."""
        self._items.pop(ident, None)

    def remove(self, ident):
        """Delete and return an entity, or None when absent."""
        entity = self._items.get(ident)
        if entity is not None:
            del self._items[ident]
        return entity

    def get(self, ident):
        """Lookup by id."""
        return self._items.get(ident)

    def count(self):
        """Number of live records."""
        return len(self._items)

    def values(self):
        """Stable list of all live records."""
        return list(self._items.values())
