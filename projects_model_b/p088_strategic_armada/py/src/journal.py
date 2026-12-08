"""Snapshot journal and transactional rewind support."""
from __future__ import annotations
import copy

class JournalLog:
    """Stores pre-mutation fleet snapshots."""
    def __init__(self) -> None:
        self.entries: list[tuple[str, dict]] = []

    def record(self, snapshot: dict, label: str) -> None:
        """Append a detached snapshot before a mutation."""
        self.entries.append((label, copy.deepcopy(snapshot)))

    def size(self) -> int:
        """Number of reversible operations."""
        return len(self.entries)

    def rewind(self, steps: int, apply) -> int:
        """Restore the snapshot preceding the last `steps` mutations."""
        actual = min(steps, len(self.entries))
        if actual == 0:
            return 0
        snapshot = copy.deepcopy(self.entries[-actual][1])
        del self.entries[-actual:]
        apply(snapshot)
        return actual
