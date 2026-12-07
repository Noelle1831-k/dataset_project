"""Indexed racer repository, lookup helpers and snapshot support."""

from domain import MAX_RACERS, Racer


class Registry:
    """Ordered racer index with deep-copy snapshot/restore."""

    def __init__(self):
        self._items = {}

    def clear(self):
        self._items = {}

    def add(self, racer):
        """Insert a racer; returns False when the garage is full."""
        if len(self._items) >= MAX_RACERS:
            return False
        if racer.ident in self._items:
            return False
        self._items[racer.ident] = racer
        return True

    def get(self, ident):
        return self._items.get(ident)

    def remove(self, ident):
        return self._items.pop(ident, None) is not None

    def count(self):
        return len(self._items)

    def racers(self):
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Freeze current state as a list of detached racer copies."""
        return [self._items[key].copy() for key in sorted(self._items)]

    def restore(self, snapshot):
        """Replace the live index with fresh copies of a snapshot."""
        self._items = {}
        for racer in snapshot:
            self._items[racer.ident] = racer.copy()
