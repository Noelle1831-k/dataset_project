"""Indexed entity repository with aggregate security counters."""
from domain import Entity


class Registry:
    """Primary store keyed by scan id, with open/quarantine/critical counts."""

    def __init__(self):
        self._items = {}
        self.total = 0
        self.open_count = 0
        self.quarantined_count = 0
        self.critical_count = 0

    def _bump(self, entity, delta):
        self.total += delta
        if entity.status == "OPEN":
            self.open_count += delta
        if entity.status == "QUARANTINED":
            self.quarantined_count += delta
        if entity.risk >= 800:
            self.critical_count += delta

    def get(self, scan_id):
        return self._items.get(scan_id)

    def exists(self, scan_id):
        return scan_id in self._items

    def add(self, entity):
        if entity.scan_id in self._items:
            return False
        self._items[entity.scan_id] = entity
        self._bump(entity, 1)
        return True

    def replace(self, entity):
        old = self._items.get(entity.scan_id)
        if old is None:
            return False
        self._bump(old, -1)
        self._items[entity.scan_id] = entity
        self._bump(entity, 1)
        return True

    def remove(self, scan_id):
        entity = self._items.pop(scan_id, None)
        if entity is None:
            return None
        self._bump(entity, -1)
        return entity

    def all_entities(self):
        return list(self._items.values())

    def count(self):
        return len(self._items)

    def snapshot_counts(self):
        """Expose counters as a plain tuple for report formatting."""
        return (self.total, self.open_count,
                self.quarantined_count, self.critical_count)
