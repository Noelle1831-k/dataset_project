"""Entity-snapshot journal and reverse replay for rollback."""

from dataclasses import dataclass


@dataclass
class JournalEntry:
    """One committed mutation and the state immediately before it."""

    action: str
    ident: str
    before: object


class JournalLog:
    """A last-in-first-out transaction history."""

    def __init__(self):
        self._entries = []

    def __len__(self):
        return len(self._entries)

    def record(self, action, entity, before):
        """Commit a successful state-changing operation."""
        self._entries.append(JournalEntry(action, entity.ident, before))

    def rollback(self, registry, amount):
        """Replay up to amount entries in reverse and return applied count."""
        applied = 0
        while applied < amount and self._entries:
            entry = self._entries.pop()
            if entry.action == "create":
                registry.drop(entry.ident)
            elif entry.action == "update":
                registry.restore(entry.before)
            else:
                registry.restore(entry.before)
            applied += 1
        return applied

    def remaining(self):
        """Report how many transactions remain undoable."""
        return len(self._entries)

    def last_action(self):
        """Return the most recent action or EMPTY."""
        if not self._entries:
            return "EMPTY"
        return self._entries[-1].action
