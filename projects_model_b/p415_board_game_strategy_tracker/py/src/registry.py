"""Indexed in-memory strategy repository."""


class Repository:
    """Insertion-neutral repository with id lookup and counters."""

    def __init__(self):
        self._items = {}

    def has(self, ident):
        return ident in self._items

    def add(self, strategy):
        self._items[strategy.ident] = strategy

    def get(self, ident):
        return self._items.get(ident)

    def values(self):
        return list(self._items.values())

    def count(self):
        return len(self._items)

    def total_moves(self):
        total = 0
        for strategy in self._items.values():
            total += strategy.moves
        return total

    def total_score(self):
        total = 0
        for strategy in self._items.values():
            total += strategy.score
        return total
