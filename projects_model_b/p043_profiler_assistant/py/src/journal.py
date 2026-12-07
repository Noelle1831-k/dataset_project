"""Undo journal recording every successful registry mutation."""

from dataclasses import dataclass


@dataclass
class JournalEntry:
    """Mutation kind, target id, and pre-mutation record if any."""

    operation: str
    identifier: str
    before: object


class JournalLog:
    """LIFO history supporting deterministic multi-step rollback."""

    def __init__(self):
        self.entries = []

    def remaining(self):
        """Return the number of undoable mutations."""
        return len(self.entries)

    def record_register(self, identifier):
        """Record that a new identifier was inserted."""
        self.entries.append(JournalEntry("REGISTER", identifier, None))

    def record_update(self, before):
        """Record the record state preceding an update."""
        self.entries.append(JournalEntry("UPDATE", before.id, before))

    def record_remove(self, before):
        """Record the record state preceding a removal."""
        self.entries.append(JournalEntry("REMOVE", before.id, before))

    def undo(self, repository, steps):
        """Replay snapshots backwards; return the count actually undone."""
        undone = 0
        while undone < steps and self.entries:
            entry = self.entries.pop()
            if entry.operation == "REGISTER":
                repository.force_remove(entry.identifier)
            else:
                repository.force_insert(entry.before)
            undone += 1
        return undone
