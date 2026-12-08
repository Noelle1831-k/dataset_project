"""Undo journal holding pre-mutation repository snapshots."""
from typing import Dict, List, Optional


class JournalLog:
    """Append-only snapshot stack; rollback consumes one or more entries."""

    def __init__(self) -> None:
        self._snapshots: List[Dict[str, object]] = []

    def record(self, snapshot: Dict[str, object]) -> None:
        """Store the state that existed immediately before a mutation."""
        self._snapshots.append(snapshot)

    def size(self) -> int:
        """Count available undo entries."""
        return len(self._snapshots)

    def is_empty(self) -> bool:
        """Whether rollback is currently impossible."""
        return not self._snapshots

    def rewind(self, steps: int) -> Optional[Dict[str, object]]:
        """Restore the snapshot N mutations back and discard newer entries."""
        if steps < 1 or steps > len(self._snapshots):
            return None
        index = len(self._snapshots) - steps
        target = self._snapshots[index]
        del self._snapshots[index:]
        return target

    def depth(self) -> int:
        """Alias used by reports and tests for readable journal depth."""
        return len(self._snapshots)
