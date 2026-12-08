"""Indexed unit repository and aggregate counters for the campaign."""
from domain import STATUSES


class Registry:
    """Dictionary-backed repository with deterministic aggregate helpers."""

    def __init__(self):
        self.units = {}

    def clear(self):
        self.units.clear()

    def add(self, unit):
        if unit.uid in self.units:
            return False
        self.units[unit.uid] = unit
        return True

    def get(self, uid):
        return self.units.get(uid)

    def remove(self, uid):
        if uid not in self.units:
            return False
        del self.units[uid]
        return True

    def all(self):
        return [self.units[key] for key in sorted(self.units)]

    def count(self):
        return len(self.units)

    def total_upkeep(self):
        total = 0
        for unit in self.units.values():
            total += unit.upkeep
        return total

    def total_power(self):
        total = 0
        for unit in self.units.values():
            total += unit.power
        return total

    def count_status(self, status):
        total = 0
        for unit in self.units.values():
            if unit.status == status:
                total += 1
        return total

    def status_counts(self):
        counts = {}
        for status in STATUSES:
            counts[status] = self.count_status(status)
        return counts

    def snapshot(self):
        return {key: unit.copy() for key, unit in self.units.items()}

    def restore(self, units):
        self.units = {key: unit.copy() for key, unit in units.items()}
