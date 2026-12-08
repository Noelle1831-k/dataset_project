"""Indexed repository of error records with deterministic ordering."""
from typing import Dict, List, Optional
from domain import ErrorRecord


class Registry:
    """Primary in-memory store; project indexes are maintained on insert."""

    def __init__(self) -> None:
        self._items: Dict[str, ErrorRecord] = {}
        self._projects: Dict[str, List[str]] = {}
        self._order: List[str] = []
        self.tick = 0

    def has(self, error_id: str) -> bool:
        """Check presence without exposing storage."""
        return error_id in self._items

    def add(self, record: ErrorRecord) -> bool:
        """Insert a unique record and update its project index."""
        if record.error_id in self._items:
            return False
        self._items[record.error_id] = record
        self._projects.setdefault(record.project, []).append(record.error_id)
        self._order.append(record.error_id)
        return True

    def get(self, error_id: str) -> Optional[ErrorRecord]:
        """Lookup a record by normalized identifier."""
        return self._items.get(error_id)

    def all(self) -> List[ErrorRecord]:
        """Return records in insertion order, never the internal list."""
        return [self._items[key] for key in self._order]

    def count(self) -> int:
        """Number of stored records."""
        return len(self._order)

    def project_count(self, project: str) -> int:
        """Number of records indexed under a project."""
        return len(self._projects.get(project, ()))

    def project_total(self) -> int:
        """Number of distinct projects currently indexed."""
        return len(self._projects)

    def bump_tick(self) -> int:
        """Advance logical time by one mutation."""
        self.tick += 1
        return self.tick

    def snapshot(self) -> Dict[str, object]:
        """Create a detached plain-data copy for the journal."""
        return {"tick": self.tick, "records": [item.to_dict() for item in self.all()]}

    def restore(self, snapshot: Dict[str, object]) -> None:
        """Replace all indexes with a journal snapshot."""
        self._items = {}
        self._projects = {}
        self._order = []
        self.tick = int(snapshot["tick"])
        for data in snapshot["records"]:
            record = ErrorRecord.from_dict(data)
            self._items[record.error_id] = record
            self._projects.setdefault(record.project, []).append(record.error_id)
            self._order.append(record.error_id)
