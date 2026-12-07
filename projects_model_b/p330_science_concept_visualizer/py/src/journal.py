"""Mutation journal used for deterministic rollback replay."""
from dataclasses import dataclass


@dataclass(frozen=True)
class JournalEntry:
    """A prior entity state plus the mutation kind that changed it."""

    kind: str
    concept_id: str
    before: object


class JournalLog:
    """Append-only history of successful state mutations."""

    def __init__(self):
        self._entries = []

    def record(self, kind, concept_id, before):
        """Append one successful mutation snapshot."""
        self._entries.append(JournalEntry(kind, concept_id, before))

    def size(self):
        """Return the number of rollbackable mutations."""
        return len(self._entries)

    def is_empty(self):
        """Return whether no mutation can be rolled back."""
        return not self._entries

    def pop_last(self):
        """Remove and return the newest journal entry."""
        if not self._entries:
            return None
        return self._entries.pop()

    def clear(self):
        """Discard all history after a wholesale state reset."""
        self._entries.clear()

    def kinds(self):
        """Return mutation kinds in recording order for diagnostics."""
        return [entry.kind for entry in self._entries]
