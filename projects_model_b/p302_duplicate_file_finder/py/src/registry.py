"""Indexed active-file repository with snapshots and aggregate counters."""

import domain


class Repository:
    """Dictionary-backed inventory keyed by file identifier."""

    def __init__(self):
        self._items = {}
        self.added_total = 0

    def __len__(self):
        """Return the active record count."""
        return len(self._items)

    def contains(self, ident):
        """Check whether an identifier is active."""
        return ident in self._items

    def get(self, ident):
        """Look up one record or return None."""
        return self._items.get(ident)

    def add(self, record):
        """Insert a record and update aggregate counters."""
        self._items[record.id] = record
        self.added_total += 1
        return record

    def replace(self, record):
        """Replace an existing record, preserving the identifier."""
        self._items[record.id] = record
        return record

    def remove(self, ident):
        """Delete and return an existing record."""
        return self._items.pop(ident, None)

    def active_records(self):
        """Return active records in identifier order."""
        return [self._items[key] for key in sorted(self._items)]

    def total_bytes(self):
        """Aggregate active logical bytes."""
        total = 0
        for record in self._items.values():
            total += record.size
        return total

    def snapshot(self):
        """Capture a shallow immutable-era copy for journal replay."""
        return dict(self._items)

    def restore(self, snapshot):
        """Replace current state with a previously captured snapshot."""
        self._items = dict(snapshot)

    def counts(self):
        """Return stable aggregate counters for command replies."""
        return len(self._items), self.added_total
