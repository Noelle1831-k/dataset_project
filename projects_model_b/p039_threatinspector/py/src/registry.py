"""Indexed in-memory repository with deterministic aggregate counters."""

from domain import VERDICTS, KINDS, copy_record, is_alert

MAX_RECORDS = 1000


class Registry:
    """Primary record store keyed by threat identifier."""

    def __init__(self):
        self.records = {}
        self.kind_counts = {kind: 0 for kind in KINDS}
        self.verdict_counts = {verdict: 0 for verdict in VERDICTS}
        self.alerts = 0

    def __len__(self):
        return len(self.records)

    def get(self, record_id):
        """Lookup without exposing insertion order."""
        return self.records.get(record_id)

    def contains(self, record_id):
        return record_id in self.records

    def _adjust(self, record, delta):
        self.kind_counts[record.kind] += delta
        self.verdict_counts[record.verdict] += delta
        self.alerts += delta if is_alert(record) else 0

    def insert(self, record):
        """Add a fresh record or fail on duplicate/capacity."""
        if record.id in self.records:
            raise ValueError("DUPLICATE")
        if len(self.records) >= MAX_RECORDS:
            raise ValueError("CAPACITY")
        self.records[record.id] = record
        self._adjust(record, 1)

    def replace(self, record):
        """Replace an existing record and repair aggregate deltas."""
        old = self.records[record.id]
        self._adjust(old, -1)
        self.records[record.id] = record
        self._adjust(record, 1)

    def remove(self, record_id):
        """Delete an existing record or return None."""
        record = self.records.pop(record_id, None)
        if record is not None:
            self._adjust(record, -1)
        return record

    def snapshot(self):
        """Stable, detached copy used by the journal."""
        return [copy_record(self.records[key]) for key in sorted(self.records)]

    def restore(self, records):
        """Rebuild all indexes from a journal snapshot."""
        self.records = {}
        self.kind_counts = {kind: 0 for kind in KINDS}
        self.verdict_counts = {verdict: 0 for verdict in VERDICTS}
        self.alerts = 0
        for record in records:
            self.records[record.id] = copy_record(record)
            self._adjust(record, 1)

    def ordered(self):
        """All records in canonical id order."""
        return [self.records[key] for key in sorted(self.records)]
