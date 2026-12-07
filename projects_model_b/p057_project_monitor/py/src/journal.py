"""LIFO mutation journal storing project images for exact undo."""

from dataclasses import dataclass


@dataclass(frozen=True)
class JournalEntry:
    """One undoable successful mutation."""

    kind: str
    ident: str
    project: object


class JournalLog:
    """Append-only history that supports reverse replay."""

    def __init__(self):
        self.entries = []

    def record_register(self, ident):
        """Remember that a fresh project was created."""
        self.entries.append(JournalEntry("register", ident, None))

    def record_snapshot(self, kind, project):
        """Remember the pre-mutation image of an existing project."""
        self.entries.append(JournalEntry(kind, project.ident, project))

    def pop(self):
        """Take the latest entry for reverse replay."""
        return self.entries.pop()

    def remaining(self):
        """Number of mutations still available for rollback."""
        return len(self.entries)

    def is_empty(self):
        """Tell whether there is anything to undo."""
        return len(self.entries) == 0
