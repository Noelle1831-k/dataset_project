"""Indexed in-memory repository for disk entries."""
from domain import DiskEntry

MAX_ENTRIES = 2048


class Registry:
    """Path-keyed repository with aggregate counters."""

    def __init__(self):
        self._items = {}

    def put(self, entry: DiskEntry) -> bool:
        if entry.path not in self._items and len(self._items) >= MAX_ENTRIES:
            return False
        self._items[entry.path] = entry
        return True

    def get(self, path: str):
        return self._items.get(path)

    def discard(self, path: str) -> bool:
        return self._items.pop(path, None) is not None

    def entries(self):
        return list(self._items.values())

    def count(self) -> int:
        return len(self._items)

    def total(self) -> int:
        total = 0
        for entry in self._items.values():
            total += entry.size
        return total
