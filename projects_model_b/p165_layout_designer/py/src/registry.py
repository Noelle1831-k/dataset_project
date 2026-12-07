"""Indexed element repository with deterministic aggregate counters."""

from domain import CANVAS_H, CANVAS_W


class Registry:
    """Ordered primary store keyed by element id."""

    def __init__(self):
        self._items = {}

    def add(self, element):
        self._items[element.eid] = element

    def get(self, eid):
        return self._items.get(eid)

    def require(self, eid):
        return self._items[eid]

    def contains(self, eid):
        return eid in self._items

    def remove(self, eid):
        del self._items[eid]

    def count(self):
        return len(self._items)

    def all(self):
        """Return elements in stable id order."""
        return [self._items[key] for key in sorted(self._items)]

    def state(self):
        """Return a shallow immutable snapshot suitable for rollback."""
        return dict(self._items)

    def restore(self, state):
        self._items = dict(state)

    def total_area(self):
        total = 0
        for element in self._items.values():
            total += element.area
        return total

    def kind_counts(self):
        counts = {"box": 0, "text": 0, "image": 0}
        for element in self._items.values():
            counts[element.kind] += 1
        return counts

    def bounds(self):
        """Return bounding box as (min_x, min_y, width, height)."""
        if not self._items:
            return (0, 0, 0, 0)
        min_x = CANVAS_W
        min_y = CANVAS_H
        max_x = 0
        max_y = 0
        for element in self._items.values():
            min_x = min(min_x, element.x)
            min_y = min(min_y, element.y)
            max_x = max(max_x, element.right)
            max_y = max(max_y, element.bottom)
        return (min_x, min_y, max_x - min_x, max_y - min_y)
