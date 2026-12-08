"""Transactional undo journal and reverse-patch replay support."""
from __future__ import annotations

from dataclasses import dataclass

from domain import Card


@dataclass
class JournalEntry:
    """One reversible mutation snapshot."""

    kind: str
    card_id: str
    card: Card | None = None


class JournalLog:
    """Ordered stack of undo entries for successful mutations."""

    def __init__(self) -> None:
        self.entries: list[JournalEntry] = []

    def record(self, kind: str, card_id: str, card: Card | None = None) -> None:
        """Append an undo snapshot after a successful operation."""
        self.entries.append(JournalEntry(kind, card_id, card))

    def depth(self) -> int:
        """Return the number of currently reversible operations."""
        return len(self.entries)

    def replay(self, steps: int) -> list[JournalEntry]:
        """Pop `steps` entries, newest first, for inverse application."""
        popped: list[JournalEntry] = []
        for _ in range(steps):
            popped.append(self.entries.pop())
        return popped

    def clear(self) -> None:
        """Discard history, primarily for isolated test harness resets."""
        self.entries.clear()
