"""Indexed repository and aggregate counters for squad units."""
from domain import ACTIVE, KIA


class Repository:
    """Capacity-bounded unit store with stable insertion ordering."""

    def __init__(self, capacity=64):
        self.capacity = capacity
        self.units = {}

    def clear(self, capacity=64):
        """Reset storage and install a new capacity."""
        self.capacity = capacity
        self.units = {}

    def get(self, eid):
        """Look up a unit without throwing on absent identifiers."""
        return self.units.get(eid)

    def add(self, unit):
        """Insert a unit; the caller has already checked duplicates."""
        if len(self.units) >= self.capacity:
            return False
        self.units[unit.eid] = unit
        return True

    def remove(self, eid):
        """Delete a stored unit and report whether it existed."""
        if eid not in self.units:
            return False
        del self.units[eid]
        return True

    def ordered(self):
        """Return units in insertion order for deterministic reports."""
        return list(self.units.values())

    def counts(self):
        """Aggregate total, active and killed-in-action counts."""
        units = self.ordered()
        active = sum(1 for unit in units if unit.status == ACTIVE)
        return len(units), active, len(units) - active

    def snapshot(self):
        """Capture mutable unit fields for journal replay."""
        from domain import unit_snapshot
        return tuple(unit_snapshot(unit) for unit in self.units.values())

    def restore(self, snap):
        """Rebuild the dictionary from a previously captured snapshot."""
        from domain import Unit
        self.units = {row[0]: Unit(*row) for row in snap}
