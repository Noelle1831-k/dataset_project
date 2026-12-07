"""Indexed enemy repository with aggregate counters."""
from domain import ENEMY_CAP


class Registry:
    """Dictionary-backed enemy table preserving spawn order."""

    def __init__(self):
        self._items = {}
        self._order = []
        self._active = 0

    def add(self, enemy):
        """Insert a unique enemy and return a status code."""
        if len(self._items) >= ENEMY_CAP:
            return "CAP"
        if enemy.ident in self._items:
            return "DUP_ID"
        self._items[enemy.ident] = enemy
        self._order.append(enemy.ident)
        if enemy.active:
            self._active += 1
        return None

    def get(self, ident):
        """Look up an enemy or return None."""
        return self._items.get(ident)

    def all(self):
        """Return entities in deterministic spawn order."""
        return [self._items[key] for key in self._order]

    def active_count(self):
        """Count enemies that have not been downed."""
        return self._active

    def total(self):
        """Count every spawned enemy, including downed ones."""
        return len(self._items)

    def down_count(self):
        """Count eliminated enemies."""
        return len(self._items) - self._active

    def kind_counts(self):
        """Tabulate every entity by domain kind."""
        counts = {}
        for enemy in self._items.values():
            counts[enemy.kind] = counts.get(enemy.kind, 0) + 1
        return counts

    def snapshot(self):
        """Return a detached entity list for the journal."""
        return [self._items[key] for key in self._order]

    def restore(self, enemies):
        """Replace the table from a restored journal snapshot."""
        self._items = {enemy.ident: enemy for enemy in enemies}
        self._order = [enemy.ident for enemy in enemies]
        self._active = sum(1 for enemy in enemies if enemy.active)
