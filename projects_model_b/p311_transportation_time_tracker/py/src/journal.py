"""Undo journal holding pre-operation entity snapshots."""
from dataclasses import dataclass

from domain import copy_trip


@dataclass(slots=True)
class UndoRecord:
    """A single reversible mutation boundary."""
    tid: str
    existed: bool
    trip: object


class Journal:
    """Bounded history that replays snapshots in reverse order."""

    def __init__(self, capacity=4096):
        self._records = []
        self._capacity = capacity

    def record_absent(self, tid):
        """Remember that an entity did not exist before creation."""
        self._push(UndoRecord(tid, False, None))

    def record_before(self, trip):
        """Snapshot an entity before update, start, complete or removal."""
        self._push(UndoRecord(trip.tid, True, copy_trip(trip)))

    def _push(self, record):
        if len(self._records) >= self._capacity:
            self._records.pop(0)
        self._records.append(record)

    def depth(self):
        """Number of currently reversible operations."""
        return len(self._records)

    def rollback(self, registry, steps):
        """Restore up to steps snapshots and return the restored count."""
        restored = 0
        while self._records and restored < steps:
            record = self._records.pop()
            if record.existed:
                registry.put(record.trip)
            else:
                registry.remove(record.tid)
            restored += 1
        return restored
