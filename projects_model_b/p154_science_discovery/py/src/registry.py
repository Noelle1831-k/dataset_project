"""Indexed experiment repository and aggregate counters."""
from domain import STATUS_REMOVED


class Registry:
    """Stable id-indexed store used by every command."""
    CAPACITY = 512

    def __init__(self):
        self._items = {}

    def add(self, experiment):
        if experiment.ident in self._items or len(self._items) >= self.CAPACITY:
            return False
        self._items[experiment.ident] = experiment
        return True

    def get(self, ident):
        return self._items.get(ident)

    def put(self, experiment):
        self._items[experiment.ident] = experiment

    def all(self):
        return list(self._items.values())

    def count(self):
        return len(self._items)

    def visible_count(self):
        total = 0
        for experiment in self._items.values():
            if experiment.status != STATUS_REMOVED:
                total += 1
        return total
