"""Indexed in-memory threat repository and aggregate counters."""
from typing import Dict, List, Optional

from domain import Threat

class Registry:
    """Identifier-indexed repository with mutation bookkeeping."""

    def __init__(self) -> None:
        self._records: Dict[str, Threat] = {}
        self._mutation_count = 0

    def has(self, tid: str) -> bool:
        """Return whether an identifier is currently registered."""
        return tid in self._records

    def get(self, tid: str) -> Optional[Threat]:
        """Look up one record without copying it."""
        return self._records.get(tid)

    def add(self, threat: Threat) -> None:
        """Insert a new record."""
        self._records[threat.id] = threat
        self._mutation_count += 1

    def put(self, threat: Threat) -> None:
        """Insert or replace a record (used by updates and replays)."""
        self._records[threat.id] = threat
        self._mutation_count += 1

    def remove(self, tid: str) -> bool:
        """Delete a record, reporting whether it existed."""
        if tid not in self._records:
            return False
        del self._records[tid]
        self._mutation_count += 1
        return True

    def snapshot(self) -> List[Threat]:
        """Return a deterministic defensive copy of all records."""
        return [self._records[key].copy() for key in sorted(self._records)]

    def count(self) -> int:
        """Number of live records."""
        return len(self._records)

    def mutations(self) -> int:
        """Number of successful repository writes."""
        return self._mutation_count

    def status_counts(self) -> Dict[str, int]:
        """Aggregate live records by status."""
        counts: Dict[str, int] = {"OPEN": 0, "MITIGATED": 0, "IGNORED": 0}
        for threat in self._records.values():
            counts[threat.status] += 1
        return counts
