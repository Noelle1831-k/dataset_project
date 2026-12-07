"""Indexed meeting-record repository with aggregate counters."""

from typing import Dict, List, Optional

from domain import MeetingRecord


class Registry:
    """Primary key map over active meeting records."""

    def __init__(self) -> None:
        self._records: Dict[str, MeetingRecord] = {}
        self.registrations = 0
        self.removals = 0

    def get(self, record_id: str) -> Optional[MeetingRecord]:
        """Look up one active record."""
        return self._records.get(record_id)

    def has(self, record_id: str) -> bool:
        """Report whether an active record exists."""
        return record_id in self._records

    def put(self, record: MeetingRecord) -> None:
        """Insert or replace a record."""
        if record.id not in self._records:
            self.registrations += 1
        self._records[record.id] = record

    def remove(self, record_id: str) -> bool:
        """Remove an active record if present."""
        if record_id not in self._records:
            return False
        del self._records[record_id]
        self.removals += 1
        return True

    def count(self) -> int:
        """Number of active records."""
        return len(self._records)

    def records(self) -> List[MeetingRecord]:
        """Active records without an ordering guarantee."""
        return list(self._records.values())

    def ordered(self) -> List[MeetingRecord]:
        """Active records by date then identifier."""
        return sorted(self._records.values(), key=lambda rec: (rec.date, rec.id))

    def stats(self) -> Dict[str, int]:
        """Lifetime mutation counters."""
        return {
            "active": self.count(),
            "registrations": self.registrations,
            "removals": self.removals,
        }
