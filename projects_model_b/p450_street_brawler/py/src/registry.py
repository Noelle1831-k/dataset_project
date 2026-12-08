"""Indexed fighter repository and deterministic aggregate counters."""
from domain import active


class Registry:
    """Identifier-keyed repository with clone-safe snapshots."""

    def __init__(self):
        self._items = {}

    def reset(self):
        """Drop every fighter."""
        self._items = {}

    def add(self, fighter):
        """Insert a fighter; callers check uniqueness first."""
        self._items[fighter.id] = fighter

    def find(self, fighter_id):
        """Return a fighter or None."""
        return self._items.get(fighter_id)

    def all(self):
        """Return fighters in lexicographic identifier order."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)

    def snapshot(self):
        """Produce an independent list of fighter copies."""
        return [fighter.clone() for fighter in self.all()]

    def restore(self, fighters):
        """Replace contents from a snapshot list."""
        self._items = {}
        for fighter in fighters:
            self._items[fighter.id] = fighter.clone()

    def active_count(self):
        total = 0
        for fighter in self._items.values():
            if active(fighter):
                total += 1
        return total

    def total_score(self):
        total = 0
        for fighter in self._items.values():
            total += fighter.score
        return total
