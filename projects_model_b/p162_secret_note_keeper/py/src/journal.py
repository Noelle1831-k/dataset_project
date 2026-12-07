"""Append-only transaction history used for snapshot replay."""

from dataclasses import dataclass
from typing import Optional

from domain import Note

ADD = "ADD"
EDIT = "EDIT"
DELETE = "DELETE"


@dataclass(frozen=True)
class HistoryEntry:
    """One mutation. The note is the prior state for EDIT/DELETE or the new ADD."""
    kind: str
    note: Note


class JournalLog:
    """LIFO transaction log with bounded replay support."""

    def __init__(self):
        self._entries = []

    def record(self, kind, note):
        """Append a snapshot immediately after a successful mutation."""
        self._entries.append(HistoryEntry(kind, note))

    def size(self):
        """Count replayable transactions."""
        return len(self._entries)

    def can_replay(self, steps):
        """Guard against an undo larger than the available history."""
        return 0 < steps <= len(self._entries)

    def pop(self):
        """Return the latest entry for one reverse replay step."""
        if not self._entries:
            return None
        return self._entries.pop()

    def last_kind(self):
        """Expose the latest transaction kind, or None."""
        return self._entries[-1].kind if self._entries else None

    def clear(self):
        """Drop history; provided for lifecycle completeness."""
        self._entries.clear()
