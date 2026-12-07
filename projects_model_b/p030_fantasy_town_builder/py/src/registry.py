"""Indexed repository for town buildings and aggregate counters."""

from domain import building_value


class BuildingRegistry:
    """Maintain id and grid indexes over building dictionaries."""

    def __init__(self):
        self._items = {}
        self._cells = {}

    def reset(self, buildings=None):
        """Replace contents, optionally restoring a snapshot list."""
        self._items = {}
        self._cells = {}
        for item in buildings or []:
            self.add(item)

    def add(self, building):
        """Insert a pre-validated building into both indexes."""
        self._items[building["id"]] = building
        self._cells[(building["x"], building["y"])] = building["id"]

    def remove(self, identifier):
        """Remove a building and release its grid cell."""
        item = self._items.pop(identifier, None)
        if item is not None:
            self._cells.pop((item["x"], item["y"]), None)
        return item

    def find(self, identifier):
        """Look up a building by identifier."""
        return self._items.get(identifier)

    def occupied(self, x_coord, y_coord):
        """Report whether a grid cell already contains a building."""
        return (x_coord, y_coord) in self._cells

    def count(self):
        """Return the number of registered buildings."""
        return len(self._items)

    def items(self):
        """Return building references ordered by identifier."""
        return [self._items[key] for key in sorted(self._items)]

    def by_type(self):
        """Aggregate counts by archetype for summaries and tests."""
        counts = {}
        for item in self._items.values():
            counts[item["type"]] = counts.get(item["type"], 0) + 1
        return counts

    def total_value(self):
        """Sum market values across all registered buildings."""
        return sum(building_value(item) for item in self._items.values())
