"""Snapshot journal and inverse replay used by ROLLBACK."""
from dataclasses import dataclass

MAX_HISTORY = 1024


@dataclass
class JournalEntry:
    action: str
    story_id: str
    before: object
    after: object


class JournalLog:
    """Bounded transaction history of successful mutations."""

    def __init__(self):
        self.entries = []

    def record(self, action, story_id, before, after):
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        self.entries.append(JournalEntry(action, story_id, before, after))

    def undo(self, registry, count):
        """Replay the latest snapshots backwards; False when unavailable."""
        if count < 1 or count > len(self.entries):
            return False
        for _ in range(count):
            entry = self.entries.pop()
            if entry.before is None:
                registry.remove(entry.story_id)
            else:
                registry.restore(entry.before)
        return True

    def size(self):
        return len(self.entries)
