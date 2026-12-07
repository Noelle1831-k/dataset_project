"""REGISTRY: indexed repository of file records and aggregate counters."""
from domain import record_key


class Registry:
    """Primary key -> record store with deterministic projections."""

    def __init__(self):
        self._items = {}

    def contains(self, record_id):
        return record_id in self._items

    def add(self, record):
        """Insert a new record; duplicate identifiers are rejected."""
        if record.id in self._items:
            raise ValueError("EXISTS")
        self._items[record.id] = record

    def put(self, record):
        """Restore or replace a record during journal replay."""
        self._items[record.id] = record

    def get(self, record_id):
        record = self._items.get(record_id)
        if record is None:
            raise ValueError("NOT_FOUND")
        return record

    def discard(self, record_id):
        if record_id not in self._items:
            raise ValueError("NOT_FOUND")
        del self._items[record_id]

    def count(self):
        return len(self._items)

    def total_size(self):
        total = 0
        for record in self._items.values():
            total += record.size
        return total

    def records(self):
        """Return records sorted by the canonical ranking key."""
        return sorted(self._items.values(), key=record_key)
