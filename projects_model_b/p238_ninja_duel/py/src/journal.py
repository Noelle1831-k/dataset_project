"""Bounded snapshot journal powering deterministic rollback replay."""
from typing import List, Tuple

from domain import JOURNAL_LIMIT
from lexer import LexError
from registry import Registry


class JournalLog:
    """Stack of pre-mutation registry snapshots, capped at JOURNAL_LIMIT."""

    def __init__(self) -> None:
        self.frames: List[Tuple[str, dict]] = []

    def push(self, label: str, state: dict) -> None:
        if len(self.frames) >= JOURNAL_LIMIT:
            self.frames.pop(0)
        self.frames.append((label, state))

    def depth(self) -> int:
        return len(self.frames)

    def labels(self) -> List[str]:
        return [label for label, _ in self.frames]

    def rollback(self, registry: Registry, count: int) -> int:
        if count <= 0:
            raise LexError("ARG")
        if count > len(self.frames):
            raise LexError("LIMIT")
        state = self.frames[-count][1]
        del self.frames[len(self.frames) - count:]
        registry.restore(state)
        return len(self.frames)
