"""Mutation history with before/after snapshots and inverse replay."""

from dataclasses import dataclass
from typing import List, Optional

from domain import Quest
from registry import Registry

REGISTER = "REGISTER"
UPDATE = "UPDATE"
REMOVE = "REMOVE"


@dataclass
class Entry:
    """One successful mutation and the snapshots needed to reverse it."""

    kind: str
    qid: str
    before: Optional[Quest]
    after: Optional[Quest]


class JournalLog:
    """A bounded transaction log; undo restores the exact previous entity."""

    def __init__(self, limit: int = 64) -> None:
        self._entries: List[Entry] = []
        self._limit = limit

    def record(self, kind: str, before: Optional[Quest],
               after: Optional[Quest]) -> None:
        """Append a completed transaction, dropping the oldest beyond the limit."""
        self._entries.append(Entry(kind, after.qid if after else before.qid,
                                   before, after))
        if len(self._entries) > self._limit:
            del self._entries[0]

    def available(self) -> int:
        """Return how many mutations can still be undone."""
        return len(self._entries)

    def undo_last(self, registry: Registry) -> bool:
        """Reverse the newest transaction in the repository."""
        if not self._entries:
            return False
        entry = self._entries.pop()
        if entry.before is None:
            registry.delete(entry.qid)
        else:
            registry.put(entry.before)
        return True

    def recent(self, count: int) -> List[Entry]:
        """Expose the newest entries for inspection without removing them."""
        if count <= 0:
            return []
        return self._entries[-count:]
