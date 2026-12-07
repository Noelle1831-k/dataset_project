"""Bounded inverse-operation journal used for deterministic rollback."""

from dataclasses import dataclass

MAX_ENTRIES = 256


@dataclass
class JournalEntry:
    """One reversible mutation and the prior asset state it needs."""

    op: str
    ident: str
    asset: object = None


class JournalLog:
    """A bounded stack of inverse operations."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Drop all history after an INIT reset."""
        self.entries = []

    def append(self, entry):
        """Record an inverse operation, evicting the oldest at the bound."""
        self.entries.append(entry)
        if len(self.entries) > MAX_ENTRIES:
            self.entries.pop(0)

    def record_add(self, ident):
        """An add is undone by removing the same identifier."""
        self.append(JournalEntry("add", ident))

    def record_update(self, asset):
        """An update stores a copy of the previous mutable fields."""
        self.append(JournalEntry("update", asset.ident, asset))

    def record_remove(self, asset):
        """A remove stores the complete prior asset for restoration."""
        self.append(JournalEntry("remove", asset.ident, asset))

    def pop_last(self, count):
        """Remove and return the newest count entries for reverse replay."""
        if count < 1 or count > len(self.entries):
            return None
        taken = self.entries[-count:]
        del self.entries[-count:]
        return taken

    def size(self):
        """Current number of retained inverse operations."""
        return len(self.entries)
