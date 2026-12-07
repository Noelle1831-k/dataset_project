"""Per-record mutation history and rollback snapshot storage."""

from typing import Dict, List, Optional

from domain import MeetingRecord

Snapshot = Optional[MeetingRecord]


class JournalLog:
    """LIFO snapshot stacks, keyed by record id."""

    def __init__(self) -> None:
        self._stacks: Dict[str, List[Snapshot]] = {}

    def record(self, record_id: str, snapshot: Snapshot) -> None:
        """Record the state immediately before a mutation."""
        stack = self._stacks.setdefault(record_id, [])
        stack.append(snapshot.clone() if snapshot is not None else None)

    def depth(self, record_id: str) -> int:
        """Available rewind points for a record."""
        return len(self._stacks.get(record_id, []))

    def consume(self, record_id: str, steps: int) -> Optional[List[Snapshot]]:
        """Atomically pop snapshots in newest-first order."""
        stack = self._stacks.get(record_id, [])
        if steps < 1 or len(stack) < steps:
            return None
        taken: List[Snapshot] = []
        for _ in range(steps):
            taken.append(stack.pop())
        return taken

    def snapshot_depth_total(self) -> int:
        """Total live snapshots across all records."""
        return sum(len(stack) for stack in self._stacks.values())
