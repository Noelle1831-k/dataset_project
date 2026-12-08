"""Indexed roster repository with deterministic lookup and counters."""
from domain import Unit, with_stats

MAX_UNITS = 512


class Registry:
    """A compact ordered unit repository; ids are unique by invariant."""

    def __init__(self):
        self.units = []

    def find(self, uid):
        """Return a unit by id or None without exposing an index."""
        for unit in self.units:
            if unit.id == uid:
                return unit
        return None

    def index_of(self, uid):
        """Return the storage position for a known id, else -1."""
        for pos in range(len(self.units)):
            if self.units[pos].id == uid:
                return pos
        return -1

    def add(self, unit):
        """Append a unique unit, returning False when capacity or id fails."""
        if len(self.units) >= MAX_UNITS or self.find(unit.id) is not None:
            return False
        self.units.append(unit)
        return True

    def remove(self, uid):
        """Remove and return a unit, or None when absent."""
        pos = self.index_of(uid)
        if pos < 0:
            return None
        return self.units.pop(pos)

    def update(self, uid, power=None, stamina=None, cost=None):
        """Replace mutable stats and return the changed unit."""
        unit = self.find(uid)
        if unit is None:
            return None
        changed = with_stats(unit, power, stamina, cost)
        self.units[self.index_of(uid)] = changed
        return changed

    def count(self):
        """Number of enlisted units."""
        return len(self.units)

    def active_count(self):
        """Number of currently deployable units."""
        total = 0
        for unit in self.units:
            if unit.active == 1:
                total += 1
        return total

    def total_power(self):
        """Raw power accumulated across the whole roster."""
        total = 0
        for unit in self.units:
            total += unit.power
        return total


def make_registry():
    """Factory used by the operation layer."""
    return Registry()
