"""Append-only mutation journal with backwards snapshot replay."""

from dataclasses import dataclass


@dataclass
class JournalEntry:
    """One reversible mutation: op name, target id and previous state."""

    op: str
    eid: str
    prev: object


class JournalLog:
    """Bounded history of mutations, newest entry on top."""

    def __init__(self, limit=20000):
        self._entries = []
        self._limit = limit

    def record(self, op, eid, prev):
        """Append a snapshot taken before the mutation is applied."""
        self._entries.append(JournalEntry(op=op, eid=eid, prev=prev))
        if len(self._entries) > self._limit:
            del self._entries[0]
        return self._entries[-1]

    def pop(self):
        """Remove and return the newest entry, or None when empty."""
        if not self._entries:
            return None
        return self._entries.pop()

    def size(self):
        """Current number of replayable entries."""
        return len(self._entries)

    def last_op(self):
        """Name of the most recent mutation, for audit output."""
        if not self._entries:
            return "NONE"
        return self._entries[-1].op

    def history(self, limit=5):
        """Most recent op labels, oldest first."""
        tail = self._entries[-limit:]
        return [entry.op for entry in tail]

    def clear(self):
        """Drop the whole history (used by the EXIT path)."""
        self._entries = []
