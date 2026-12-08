"""Journal of successful mutations with full pre-operation snapshots."""

from dataclasses import dataclass


@dataclass
class JournalEntry:
    """One undoable transaction and the registry state before it ran."""

    seq: int
    command: str
    snapshot: dict


class JournalLog:
    """Append-only transaction history supporting bounded rollback replay."""

    def __init__(self):
        self.entries = []

    def record(self, command, registry):
        """Record a pre-mutation snapshot and return its sequence number."""
        seq = len(self.entries) + 1
        self.entries.append(JournalEntry(seq, command, registry.snapshot()))
        return seq

    def size(self):
        """Number of undoable successful mutations."""
        return len(self.entries)

    def rollback(self, steps, registry):
        """Restore state before the Nth-last mutation and truncate history."""
        if steps < 1 or steps > len(self.entries):
            return None
        target = self.entries[-steps]
        registry.restore(target.snapshot)
        del self.entries[len(self.entries) - steps:]
        return target.seq, registry.count()
