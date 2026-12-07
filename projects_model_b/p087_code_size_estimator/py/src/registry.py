"""Indexed module repository with aggregate counters."""

from domain import CAPACITY


class Registry:
    """Dictionary-backed module store with deterministic ordering helpers."""

    def __init__(self):
        self._items = {}
        self._mutations = 0

    def count(self):
        return len(self._items)

    def has(self, record_id):
        return record_id in self._items

    def get(self, record_id):
        return self._items.get(record_id)

    def add(self, module):
        """Insert a new module, rejecting duplicates and capacity overflow."""
        if module.id in self._items or len(self._items) >= CAPACITY:
            return False
        self._items[module.id] = module
        self._mutations += 1
        return True

    def put(self, module):
        self._items[module.id] = module
        self._mutations += 1

    def remove(self, record_id):
        if record_id not in self._items:
            return False
        del self._items[record_id]
        self._mutations += 1
        return True

    def snapshot(self, record_id):
        return self._items.get(record_id)

    def restore(self, record_id, before):
        """Restore one pre-mutation value or delete a newly-created record."""
        if before is None:
            self._items.pop(record_id, None)
        else:
            self._items[record_id] = before

    def items(self):
        return list(self._items.values())

    def total(self, field):
        value = 0
        for module in self._items.values():
            value += getattr(module, field)
        return value
