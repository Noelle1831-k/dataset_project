"""Undo journal recording successful mutations only."""
from dataclasses import dataclass

MAX_HISTORY = 10_000


@dataclass(frozen=True)
class JournalEntry:
    """One reversible mutation and the state that preceded it."""

    action: str
    file_id: str
    before: object


class JournalLog:
    """A bounded stack of successful operation snapshots."""

    def __init__(self):
        self._entries = []

    def depth(self):
        """Number of mutations currently available for rollback."""
        return len(self._entries)

    def record(self, action, file_id, before):
        """Append a successful mutation, retaining pre-state."""
        if len(self._entries) >= MAX_HISTORY:
            return False
        self._entries.append(JournalEntry(action, file_id, before))
        return True

    def undo(self, repository, count):
        """Revert the newest count entries and return how many were applied."""
        reverted = 0
        while reverted < count and self._entries:
            entry = self._entries.pop()
            if entry.action == "REGISTER":
                repository.remove(entry.file_id)
            else:
                repository.update(entry.before)
            reverted += 1
        return reverted

    def last_action(self):
        """Return the newest journal action, or None when empty."""
        if not self._entries:
            return None
        return self._entries[-1].action

    def clear(self):
        """Discard all rollback history, normally for controlled resets."""
        self._entries = []
