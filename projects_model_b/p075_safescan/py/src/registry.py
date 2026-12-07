"""Indexed record repository with aggregate counters."""

from domain import (
    ScanRecord,
    MAX_FILES,
    STATUS_CLEAN,
    STATUS_SUSPECT,
    STATUS_INFECTED,
)


def clone_record(rec):
    """Copy a record so journal snapshots stay isolated."""
    return ScanRecord(rec.rid, rec.path, rec.size_kb, rec.risk, rec.quarantine, rec.digest)


class Registry:
    """Dict-backed repository capped at MAX_FILES records."""

    def __init__(self):
        self._records = {}

    def size(self):
        return len(self._records)

    def insert(self, rec):
        """Insert a record; False on duplicate id, OverflowError when full."""
        if rec.rid in self._records:
            return False
        if len(self._records) >= MAX_FILES:
            raise OverflowError("registry full")
        self._records[rec.rid] = rec
        return True

    def get(self, rid):
        return self._records.get(rid)

    def remove(self, rid):
        if rid not in self._records:
            return None
        return self._records.pop(rid)

    def records(self):
        """All live records as a flat list."""
        return list(self._records.values())

    def snapshot(self):
        """Deep-copied record list for the journal."""
        return [clone_record(rec) for rec in self._records.values()]

    def restore(self, snap):
        """Replace the working set from a journal snapshot."""
        self._records = {rec.rid: clone_record(rec) for rec in snap}

    def counts(self):
        """Status counters (quarantine tracked separately)."""
        out = {"clean": 0, "suspect": 0, "infected": 0, "quarantined": 0}
        for rec in self._records.values():
            if rec.quarantine:
                out["quarantined"] += 1
            if rec.risk <= 3000:
                out["clean"] += 1
            elif rec.risk <= 7000:
                out["suspect"] += 1
            else:
                out["infected"] += 1
        return out
