"""Indexed in-memory repository for traffic segment snapshots."""
from domain import STATUSES


class RegistryError(Exception):
    """Repository rejection with a stable protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Registry:
    """Maintains unique segments plus derived status counters."""

    def __init__(self):
        self._items = {}

    def add(self, segment):
        if segment.id in self._items:
            raise RegistryError("DUP")
        self._items[segment.id] = segment

    def get(self, segment_id):
        return self._items.get(segment_id)

    def remove(self, segment_id):
        segment = self._items.pop(segment_id, None)
        if segment is None:
            raise RegistryError("NOT_FOUND")
        return segment

    def restore(self, segment):
        """Insert or overwrite a snapshot during rollback replay."""
        self._items[segment.id] = segment

    def all_segments(self):
        """Return a stable id-sorted view independent of insertion order."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)

    def status_counts(self):
        counts = {status: 0 for status in STATUSES}
        for segment in self._items.values():
            counts[segment.status] += 1
        return counts

    def is_empty(self):
        return not self._items
