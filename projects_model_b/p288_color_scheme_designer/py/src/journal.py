"""Mutation journal and deterministic snapshot rollback."""
from dataclasses import dataclass
from typing import List, Tuple

from domain import Color
from registry import Repository


@dataclass(frozen=True)
class Frame:
    """One reversible transaction: a label plus the state before mutation."""
    label: str
    snapshot: Tuple[Color, ...]


class JournalLog:
    """LIFO transaction history used for bounded multi-step rollback."""

    def __init__(self, limit: int = 10000) -> None:
        self._frames: List[Frame] = []
        self._limit = limit

    def record(self, label: str, snapshot: Tuple[Color, ...]) -> None:
        """Remember the pre-state of a successful mutation."""
        self._frames.append(Frame(label, snapshot))
        if len(self._frames) > self._limit:
            self._frames.pop(0)

    def available(self) -> int:
        """Count currently reversible transactions."""
        return len(self._frames)

    def rewind(self, steps: int, repo: Repository) -> int:
        """Restore up to `steps` snapshots and return the actual count."""
        actual = 0
        while actual < steps and self._frames:
            frame = self._frames.pop()
            repo.restore(frame.snapshot)
            actual += 1
        return actual

    def labels(self) -> List[str]:
        """Journal labels in chronological order, useful for diagnostics."""
        return [frame.label for frame in self._frames]
