"""Mutation history and deterministic rollback replay."""
from dataclasses import dataclass

from domain import Sample


@dataclass(frozen=True)
class JournalEntry:
    """One reversible repository mutation."""

    kind: str
    current: Sample
    previous: Sample | None = None


class JournalLog:
    """Append-only until a rollback pops entries from the tail."""

    def __init__(self):
        self._entries = []

    def length(self):
        return len(self._entries)

    def record_register(self, sample):
        self._entries.append(JournalEntry("register", sample))

    def record_update(self, previous, current):
        self._entries.append(JournalEntry("update", current, previous))

    def record_remove(self, sample):
        self._entries.append(JournalEntry("remove", sample))

    def peek(self):
        if not self._entries:
            return None
        return self._entries[-1]

    def replay_undo(self, count, registry):
        """Undo the latest entries in LIFO order."""
        undone = 0
        while undone < count and self._entries:
            entry = self._entries.pop()
            if entry.kind == "register":
                registry.remove(entry.current.sample_id)
            elif entry.kind == "update":
                registry.replace(entry.previous)
            elif entry.kind == "remove":
                registry.add(entry.current)
            undone += 1
        return undone
