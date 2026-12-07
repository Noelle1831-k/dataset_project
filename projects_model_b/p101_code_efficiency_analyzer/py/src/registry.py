"""Indexed record repository with registration-order bookkeeping."""

from domain import Record


class Registry:
    """Primary key -> record store; sequence numbers are never reused."""

    def __init__(self):
        self._items = {}
        self._seq = 0
        self.mutations = 0

    def next_seq(self):
        """Allocate the next monotonic registration order."""
        self._seq += 1
        return self._seq

    def contains(self, rid):
        """True when the primary key is already taken."""
        return rid in self._items

    def add(self, record):
        """Insert a record, restoring the sequence watermark if needed."""
        if record.rid in self._items:
            return False
        self._items[record.rid] = record
        if record.seq > self._seq:
            self._seq = record.seq
        return True

    def replace(self, record):
        """Overwrite an existing primary key with a snapshot."""
        if record.rid not in self._items:
            return False
        self._items[record.rid] = record
        return True

    def get(self, rid):
        """Lookup by id, or None when absent."""
        return self._items.get(rid, None)

    def remove(self, rid):
        """Delete by id and return the removed record or None."""
        return self._items.pop(rid, None)

    def size(self):
        """Number of live records."""
        return len(self._items)

    def records(self):
        """All live records in registration order."""
        return sorted(self._items.values(), key=lambda rec: rec.seq)

    def ids(self):
        """Sorted primary keys, used by aggregate scans."""
        return sorted(self._items.keys())
