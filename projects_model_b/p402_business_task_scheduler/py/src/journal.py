"""Mutation journal holding detached pre-state snapshots for exact rollback."""

from dataclasses import dataclass


@dataclass
class JournalEntry:
    sequence: int
    action: str
    state: dict


class JournalLog:
    """Append-only checkpoint list used by ROLLBACK."""

    def __init__(self):
        self.entries = []

    def record(self, action, registry):
        """Append the state that existed immediately before a mutation."""
        sequence = len(self.entries) + 1
        self.entries.append(JournalEntry(sequence, action, registry.snapshot()))

    def depth(self):
        """Number of currently undoable mutations."""
        return len(self.entries)

    def undo(self, steps, registry):
        """Restore the snapshot before the requested number of mutations."""
        total = len(self.entries)
        if steps <= 0 or steps > total:
            return False, 0, total
        target = total - steps
        saved = self.entries[target]
        registry.restore(saved.state)
        del self.entries[target:]
        return True, steps, len(self.entries)

    def last_action(self):
        """Return the most recent action name, or an empty string."""
        if not self.entries:
            return ""
        return self.entries[-1].action
