"""Indexed vault repository and lookup helpers."""

from domain import DomainError


class Registry:
    """Primary key index over vault records, including archived rows."""

    def __init__(self):
        self._rows = {}

    def get_any(self, ident):
        """Return a record regardless of its active flag."""
        return self._rows.get(ident)

    def get_active(self, ident):
        """Return an active record or raise NOT_FOUND."""
        row = self._rows.get(ident)
        if row is None or not row.active:
            raise DomainError("NOT_FOUND")
        return row

    def has_active(self, ident):
        """Report whether an ID is currently occupied."""
        row = self._rows.get(ident)
        return row is not None and row.active

    def put(self, record):
        """Insert or replace a record by its primary key."""
        self._rows[record.ident] = record

    def erase(self, ident):
        """Drop the row at an ID, used when undoing a new registration."""
        self._rows.pop(ident, None)

    def active_rows(self):
        """Return active records in stable ID order."""
        return sorted((row for row in self._rows.values() if row.active),
                      key=lambda row: row.ident)

    def active_count(self):
        """Count currently active vault rows."""
        total = 0
        for row in self._rows.values():
            if row.active:
                total += 1
        return total

    def service_count(self):
        """Count distinct services represented by active rows."""
        names = set()
        for row in self._rows.values():
            if row.active:
                names.add(row.service)
        return len(names)
