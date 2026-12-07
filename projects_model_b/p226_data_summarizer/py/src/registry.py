"""Indexed observation repository and aggregate counters."""

from lexer import LineError

MAX_RECORDS = 300


class Registry:
    """A primary-keyed collection with a reversible revision marker."""

    def __init__(self):
        self.records = {}
        self.revision = 0

    def get(self, oid):
        """Look up a record by integer id, returning None when absent."""
        return self.records.get(oid)

    def add(self, record):
        """Insert a new record and advance the state revision."""
        if len(self.records) >= MAX_RECORDS:
            raise LineError("CAPACITY")
        self.records[record.oid] = record
        self.revision += 1

    def update(self, record):
        """Replace an existing record and advance the state revision."""
        self.records[record.oid] = record
        self.revision += 1

    def remove(self, oid):
        """Delete an existing record and advance the state revision."""
        del self.records[oid]
        self.revision += 1

    def ordered(self):
        """Return records sorted by id for stable baseline scans."""
        return [self.records[key] for key in sorted(self.records)]

    def snapshot(self):
        """Capture a shallow immutable-record state for journaling."""
        return (dict(self.records), self.revision)

    def restore(self, snapshot):
        """Restore a previously captured state and its revision."""
        records, revision = snapshot
        self.records = dict(records)
        self.revision = revision
