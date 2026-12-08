"""Indexed in-memory repository of conversion rules."""
from domain import Record


class Repository:
    """A dictionary-backed entity store with detached snapshots."""

    def __init__(self):
        self._records = {}

    def add(self, record):
        """Insert a record, rejecting an existing identifier."""
        if record.ident in self._records:
            raise ValueError("DUPLICATE")
        self._records[record.ident] = record

    def get(self, ident):
        """Look up a record, returning None rather than throwing."""
        return self._records.get(ident)

    def remove(self, ident):
        """Remove and return a record, or None when absent."""
        return self._records.pop(ident, None)

    def count(self):
        """Number of currently registered records."""
        return len(self._records)

    def records(self):
        """Detached records ordered by identifier."""
        return [self._records[key].copy() for key in sorted(self._records)]

    def total_uses(self):
        """Aggregate conversion counter across the repository."""
        total = 0
        for record in self._records.values():
            total += record.uses
        return total

    def snapshot(self):
        """Capture complete mutable state for the journal."""
        return {key: value.copy() for key, value in self._records.items()}

    def restore(self, snapshot):
        """Replace all state with a previously captured snapshot."""
        self._records = {key: value.copy() for key, value in snapshot.items()}
