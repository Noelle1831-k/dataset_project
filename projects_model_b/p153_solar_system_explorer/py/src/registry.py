"""Indexed repository for celestial bodies."""


class Registry:
    """An id-indexed catalog with stable insertion sequence numbers."""

    def __init__(self):
        self._items = {}
        self._next_seq = 1

    def find(self, ident):
        """Look up one entity by id, returning None when absent."""
        return self._items.get(ident)

    def add(self, entity):
        """Insert an entity, assigning a monotonic sequence number."""
        entity.seq = self._next_seq
        self._next_seq += 1
        self._items[entity.ident] = entity

    def replace(self, entity):
        """Replace an existing snapshot without changing its id."""
        if entity.ident not in self._items:
            return False
        self._items[entity.ident] = entity
        return True

    def remove(self, ident):
        """Delete an entity and return the removed object, if any."""
        return self._items.pop(ident, None)

    def contains(self, ident):
        """Report whether an id is currently registered."""
        return ident in self._items

    def count(self):
        """Return the number of live catalog entries."""
        return len(self._items)

    def items(self):
        """Return entities in insertion order for deterministic scanning."""
        return sorted(self._items.values(), key=lambda item: (item.seq, item.ident))

    def child_count(self, ident):
        """Count direct children that currently reference the id."""
        total = 0
        for item in self._items.values():
            if item.parent == ident:
                total += 1
        return total

    def is_descendant(self, candidate, ancestor):
        """Check whether candidate occurs below ancestor in the parent chain."""
        cursor = candidate
        seen = 0
        while cursor != "-" and cursor is not None:
            if cursor == ancestor:
                return True
            node = self._items.get(cursor)
            if node is None:
                return False
            cursor = node.parent
            seen += 1
            if seen > len(self._items) + 1:
                return True
        return False
