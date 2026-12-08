"""Indexed record repository: id store, name index and aggregate counters."""
from __future__ import annotations

from domain import STATUS_ACTIVE, STATUS_ARCHIVED


class Registry:
    """Id-indexed record store with a live name index."""

    def __init__(self):
        self.by_id = {}
        self.by_name = {}
        self.issued = 0

    def allocate(self):
        """Reserve the next never-reused record identifier."""
        self.issued += 1
        return self.issued

    def get(self, rid):
        """Look up a record by id, or None."""
        return self.by_id.get(rid)

    def find(self, name):
        """Look up a record by its unique slot name, or None."""
        rid = self.by_name.get(name)
        if rid is None:
            return None
        return self.by_id.get(rid)

    def insert(self, record):
        """Index a new or restored record under both id and name."""
        self.by_id[record.rid] = record
        self.by_name[record.name] = record.rid
        if record.rid > self.issued:
            self.issued = record.rid
        return record

    def drop(self, rid):
        """Unindex a record entirely (used by rollback replay)."""
        record = self.by_id.pop(rid, None)
        if record is not None and self.by_name.get(record.name) == rid:
            del self.by_name[record.name]
        return record

    def rename(self, record, new_name):
        """Re-point the name index after a successful rename."""
        if self.by_name.get(record.name) == record.rid:
            del self.by_name[record.name]
        record.name = new_name
        self.by_name[new_name] = record.rid

    def records(self):
        """All stored records ordered by ascending id."""
        return [self.by_id[rid] for rid in sorted(self.by_id)]

    def active(self):
        """All records whose status is ACTIVE, ordered by id."""
        return [rec for rec in self.records() if rec.status == STATUS_ACTIVE]

    def count(self, status=None):
        """Count all records or only those in one status bucket."""
        if status is None:
            return len(self.by_id)
        return sum(1 for rec in self.by_id.values() if rec.status == status)

    def totals(self):
        """Report (live, archived, issued) aggregate counters."""
        return (self.count(STATUS_ACTIVE), self.count(STATUS_ARCHIVED), self.issued)
