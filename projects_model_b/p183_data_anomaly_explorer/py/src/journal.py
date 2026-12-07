"""Transactional undo history and reverse replay."""

from dataclasses import dataclass

from domain import clone_dataset, Dataset


@dataclass
class JournalEntry:
    """One successful mutation and the state needed to reverse it."""

    kind: str
    ident: str
    snapshot: object = None


class Journal:
    """Bounded stack of mutation records."""

    def __init__(self):
        self._entries = []

    def record_create(self, ident):
        """Remember that a new dataset was inserted."""
        self._entries.append(JournalEntry("CREATE", ident, None))

    def record_update(self, dataset):
        """Remember the exact pre-update dataset."""
        self._entries.append(JournalEntry("UPDATE", dataset.ident, clone_dataset(dataset)))

    def record_remove(self, dataset):
        """Remember a removed dataset for exact restoration."""
        self._entries.append(JournalEntry("REMOVE", dataset.ident, clone_dataset(dataset)))

    def count(self):
        """Return the number of reverseable mutations."""
        return len(self._entries)

    def rollback(self, registry, steps):
        """Atomically replay reverse operations; return -1 when too short."""
        if steps < 1 or steps > len(self._entries):
            return -1
        restored = 0
        while restored < steps:
            entry = self._entries.pop()
            if entry.kind == "CREATE":
                registry.remove(entry.ident)
            else:
                registry.put(entry.snapshot)
            restored += 1
        return restored

    def latest_ident(self):
        """Expose the most recent mutation id, or None when empty."""
        return self._entries[-1].ident if self._entries else None
