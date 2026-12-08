"""Transactional snapshot journal supporting exact multi-step rollback."""
from typing import Dict, List

from domain import ScaleEntity
from lexer import CommandError


class JournalLog:
    """Append-only checkpoints of registry state before each mutation."""

    def __init__(self) -> None:
        self._checkpoints: List[Dict[str, ScaleEntity]] = []

    def record(self, snapshot: Dict[str, ScaleEntity]) -> None:
        """Capture the pre-mutation registry image."""
        self._checkpoints.append(dict(snapshot))

    def size(self) -> int:
        """Number of undoable mutations."""
        return len(self._checkpoints)

    def restore_last(self) -> Dict[str, ScaleEntity]:
        """Pop the newest checkpoint for replay."""
        if not self._checkpoints:
            raise CommandError("HISTORY")
        return self._checkpoints.pop()

    def peek_steps(self, steps: int) -> None:
        """Verify a rollback is possible before changing anything."""
        if steps < 0:
            raise CommandError("RANGE")
        if steps > len(self._checkpoints):
            raise CommandError("HISTORY")

    def discard_all(self) -> None:
        """Clear history after a complete rollback."""
        self._checkpoints.clear()
