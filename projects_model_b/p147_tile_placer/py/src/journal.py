"""Mutation journal and exact rollback service."""

from dataclasses import dataclass


@dataclass
class JournalEntry:
    """One labelled mutation together with its pre-action image."""

    action: str
    detail: str
    before: dict


class JournalLog:
    """Append-only history whose entries can be replayed backwards."""

    def __init__(self):
        self.entries = []

    def record(self, registry, action, detail):
        """Capture state before a mutation and append the entry."""
        self.entries.append(JournalEntry(action, detail, registry.snapshot()))

    def count(self):
        """Return the number of currently replayable mutations."""
        return len(self.entries)

    def rollback(self, registry, steps):
        """Undo a bounded number of mutations in last-in-first-out order."""
        if steps < 0 or steps > len(self.entries):
            raise ValueError("RANGE")
        remaining = steps
        while remaining > 0:
            entry = self.entries.pop()
            registry.restore(entry.before)
            remaining -= 1
        registry.rollbacks += 1
        return steps

    def last_action(self):
        """Describe the newest retained mutation for diagnostics."""
        if not self.entries:
            return "NONE"
        return self.entries[-1].action

    def clear(self):
        """Discard history when INIT starts a fresh table."""
        self.entries = []
