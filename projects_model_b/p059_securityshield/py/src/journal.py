"""Transactional history log supporting inverse replay."""
from __future__ import annotations

from dataclasses import dataclass


@dataclass
class JournalEntry:
    """One successful mutation and the state that preceded it."""

    op: str
    identifier: str
    previous: dict[str, object] | None


class JournalLog:
    """LIFO log of snapshots, never reordered or written to disk."""

    def __init__(self) -> None:
        self._entries: list[JournalEntry] = []

    def size(self) -> int:
        return len(self._entries)

    def record(self, op: str, identifier: str, previous: dict[str, object] | None) -> None:
        self._entries.append(JournalEntry(op, identifier, previous))

    def pop(self) -> JournalEntry | None:
        if not self._entries:
            return None
        return self._entries.pop()

    def clear(self) -> None:
        self._entries.clear()
