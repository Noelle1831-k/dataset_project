"""Indexed repository for coverage units and aggregate counters."""

from domain import DomainError


class Registry:
    """Owns the ordered-by-id record index."""

    def __init__(self):
        self._units = {}
        self.mutations = 0

    def contains(self, uid):
        return uid in self._units

    def get(self, uid):
        unit = self._units.get(uid)
        if unit is None:
            raise DomainError("NOT_FOUND")
        return unit

    def add(self, unit):
        if unit.uid in self._units:
            raise DomainError("DUP_ID")
        self._units[unit.uid] = unit
        self.mutations += 1

    def replace(self, unit):
        if unit.uid not in self._units:
            raise DomainError("NOT_FOUND")
        self._units[unit.uid] = unit
        self.mutations += 1

    def remove(self, uid):
        if uid not in self._units:
            raise DomainError("NOT_FOUND")
        del self._units[uid]
        self.mutations += 1

    def units(self):
        return [self._units[key] for key in sorted(self._units)]

    def size(self):
        return len(self._units)

    def totals(self):
        return sum(unit.total for unit in self._units.values()), sum(
            unit.covered for unit in self._units.values()
        )

    def snapshot(self):
        return dict(self._units)

    def restore(self, state):
        self._units = dict(state)
        self.mutations += 1
