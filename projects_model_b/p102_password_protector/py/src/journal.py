"""Transaction journal with newest-first snapshot replay."""

from domain import DomainError


class JournalEntry:
    """One reversible mutation and the exact row state before it."""

    def __init__(self, kind, ident, previous):
        self.kind = kind
        self.ident = ident
        self.previous = previous


class JournalLog:
    """Bounded-by-input undo history for registry mutations."""

    def __init__(self):
        self._entries = []

    def capture(self, kind, ident, previous):
        """Record the pre-mutation record (None means no prior row)."""
        snapshot = previous.clone() if previous is not None else None
        self._entries.append(JournalEntry(kind, ident, snapshot))

    def size(self):
        """Return the number of replayable mutations."""
        return len(self._entries)

    def rollback(self, registry, steps):
        """Undo up to `steps` entries, stopping safely on an empty journal."""
        if steps < 1 or steps > len(self._entries):
            raise DomainError("EMPTY")
        done = 0
        while done < steps:
            entry = self._entries.pop()
            if entry.previous is None:
                registry.erase(entry.ident)
            else:
                registry.put(entry.previous.clone())
            done += 1
        return done
