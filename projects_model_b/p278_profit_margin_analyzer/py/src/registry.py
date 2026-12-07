"""Indexed in-memory repository with stable lookup and aggregate counters."""


class Registry:
    """Owns entity records and exposes only deterministic collection helpers."""

    def __init__(self):
        self._items = {}

    def count(self):
        return len(self._items)

    def find(self, entity_id):
        return self._items.get(entity_id)

    def contains(self, entity_id):
        return entity_id in self._items

    def add(self, entity):
        if entity.id in self._items:
            return False
        self._items[entity.id] = entity
        return True

    def replace(self, entity):
        if entity.id not in self._items:
            return False
        self._items[entity.id] = entity
        return True

    def remove(self, entity_id):
        if entity_id not in self._items:
            return False
        del self._items[entity_id]
        return True

    def entities(self):
        return list(self._items.values())

    def totals(self):
        revenue = 0
        cost = 0
        for entity in self._items.values():
            revenue += entity.revenue
            cost += entity.cost
        return revenue, cost

    def loss_count(self):
        return sum(1 for entity in self._items.values() if entity.profit < 0)
