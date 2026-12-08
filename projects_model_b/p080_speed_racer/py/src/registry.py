"""Indexed racer repository with deterministic iteration and snapshot support."""
from domain import racer_from_record


class Registry:
    """Repository keyed by canonical racer id."""
    def __init__(self):
        self._items = {}

    def has(self, racer_id):
        return racer_id in self._items

    def add(self, racer):
        """Insert a racer, returning False rather than overwriting a duplicate."""
        if racer.racer_id in self._items:
            return False
        self._items[racer.racer_id] = racer
        return True

    def get(self, racer_id):
        return self._items.get(racer_id)

    def all(self):
        """Return racers sorted by id so every scan starts from identical state."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)

    def total_points(self):
        total = 0
        for racer in self._items.values():
            total += racer.points
        return total

    def snapshot(self):
        return [racer.record() for racer in self.all()]

    def restore(self, records):
        """Replace all state from an immutable journal snapshot."""
        rebuilt = {}
        for record in records:
            racer = racer_from_record(record)
            if racer is None:
                raise ValueError("corrupt snapshot")
            rebuilt[racer.racer_id] = racer
        self._items = rebuilt
