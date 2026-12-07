"""Snapshot journal used by the rollback command."""

from dataclasses import dataclass

from lexer import LexError

MAX_HISTORY = 64


@dataclass
class JournalEntry:
    """A full repository snapshot taken before one mutation."""

    snapshot: dict
    revision: int
    label: str


class JournalLog:
    """Bounded undo stack with a monotonic revision counter."""

    def __init__(self):
        self.entries = []
        self.revision = 0

    def capture(self, snapshot, label):
        entry = JournalEntry(snapshot, self.revision, label)
        self.entries.append(entry)
        if len(self.entries) > MAX_HISTORY:
            del self.entries[0]
        self.revision += 1
        return entry.revision

    def available(self):
        return len(self.entries)

    def rollback(self, repository, steps):
        if not self.entries:
            raise LexError("E_EMPTY", "rollback history")
        restored = min(steps, len(self.entries))
        chosen = self.entries[-restored].snapshot
        del self.entries[-restored:]
        repository.restore(chosen)
        self.revision += 1
        return restored, self.revision
