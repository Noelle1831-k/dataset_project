"""Indexed repository of coverage records with aggregate counters."""


class Repository:
    """A dictionary-backed registry keyed by stable file identifier."""

    def __init__(self):
        self._records = {}

    def count(self):
        """Return the number of registered files."""
        return len(self._records)

    def get(self, file_id):
        """Look up one record without raising on misses."""
        return self._records.get(file_id)

    def add(self, record):
        """Insert a record whose identifier is not already present."""
        if record is None or record.file_id in self._records:
            return False
        self._records[record.file_id] = record
        return True

    def update(self, record):
        """Replace an existing record in place."""
        if record is None or record.file_id not in self._records:
            return False
        self._records[record.file_id] = record
        return True

    def remove(self, file_id):
        """Delete and return a record, or None when absent."""
        return self._records.pop(file_id, None)

    def all_records(self):
        """Return a snapshot list suitable for deterministic sorting."""
        return list(self._records.values())

    def line_totals(self):
        """Aggregate declared and covered source lines."""
        total = 0
        covered = 0
        for record in self._records.values():
            total += record.total
            covered += record.covered
        return total, covered

    def ids(self):
        """Return identifiers in lexical order for stable diagnostics."""
        return sorted(self._records.keys())
