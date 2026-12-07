"""Bounded mutation journal with newest-first undo records."""
from registry import clone_road

MAX_HISTORY = 1024


class JournalLog:
    """Store inverse information for add, remove and update operations."""

    def __init__(self):
        self._entries = []

    def __len__(self):
        return len(self._entries)

    def record_add(self, road):
        self._append("add", road)

    def record_remove(self, road):
        self._append("remove", road)

    def record_update(self, road):
        self._append("update", road)

    def _append(self, kind, road):
        if len(self._entries) >= MAX_HISTORY:
            del self._entries[0]
        self._entries.append((kind, clone_road(road)))

    def rewind(self, count):
        """Detach the newest `count` records, returned newest first."""
        if not self._entries:
            return "EMPTY_JOURNAL", None
        if count > len(self._entries):
            return "ROLLBACK_RANGE", None
        undone = []
        for _ in range(count):
            undone.append(self._entries.pop())
        return None, undone
