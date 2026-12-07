"""Indexed in-memory threat repository and aggregate counters."""

from domain import STATUSES


class Registry:
    """Owns unique threat records and status aggregates."""

    def __init__(self):
        self.records = {}

    def size(self):
        """Return the number of active records."""
        return len(self.records)

    def get(self, record_id):
        """Look up one record, or None when absent."""
        return self.records.get(record_id)

    def add(self, record):
        """Insert a fresh record; return False on duplicate id."""
        if record["id"] in self.records:
            return False
        self.records[record["id"]] = record
        return True

    def put(self, record):
        """Insert or replace a record during state restoration."""
        self.records[record["id"]] = record

    def delete(self, record_id):
        """Delete an existing record, returning success."""
        return self.records.pop(record_id, None) is not None

    def values(self):
        """Return all records in deterministic id order."""
        return [self.records[key] for key in sorted(self.records)]

    def status_counts(self):
        """Count records in each canonical state."""
        counts = {status: 0 for status in STATUSES}
        for record in self.records.values():
            counts[record["status"]] += 1
        return counts
