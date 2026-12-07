"""Transaction history, snapshot records, and compensating replay."""
from dataclasses import dataclass

from domain import DomainError


@dataclass(frozen=True)
class Change:
    """One reversible mutation and the state needed to undo it."""

    action: str
    song_id: str
    before: object


class JournalLog:
    """LIFO transaction ledger with a fixed memory ceiling."""

    def __init__(self, capacity=1000):
        self.capacity = capacity
        self.changes = []

    def record(self, action, song_id, before):
        """Append a snapshot record and enforce the retention ceiling."""
        self.changes.append(Change(action, song_id, before))
        while len(self.changes) > self.capacity:
            self.changes.pop(0)

    def remaining(self):
        """Count journal entries available to ROLLBACK."""
        return len(self.changes)

    def replay(self, registry, steps):
        """Undo newest first after validating the entire requested range."""
        if steps < 1 or steps > len(self.changes):
            raise DomainError("ROLLBACK_RANGE")
        for _ in range(steps):
            event = self.changes.pop()
            if event.action == "REGISTER":
                registry.remove(event.song_id)
            elif event.action == "REMOVE":
                registry.put(event.before)
            elif event.action == "UPDATE":
                registry.put(event.before)
            else:
                raise DomainError("JOURNAL_CORRUPT")
        return steps
