"""Undo stack recording inverse operations for species and run mutations."""


class HistoryEntry:
    """One reversible state change."""

    def __init__(self, kind, sid, previous):
        self.kind = kind
        self.sid = sid
        self.previous = previous


class History:
    """LIFO stack of reversible operations, capped to keep memory bounded."""

    def __init__(self, limit=1024):
        self.stack = []
        self.limit = limit

    def clear(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def record_species(self, sid, previous):
        """Remember prior species parameters (None means it did not exist)."""
        entry = HistoryEntry("SPECIES", sid, previous)
        self._push(entry)

    def record_run(self, rec):
        """Remember a run record so UNDO can retract it."""
        entry = HistoryEntry("RUN", rec.run_id, rec)
        self._push(entry)

    def _push(self, entry):
        if len(self.stack) >= self.limit:
            self.stack.pop(0)
        self.stack.append(entry)

    def peek(self):
        if len(self.stack) == 0:
            return None
        return self.stack[-1]

    def pop(self):
        if len(self.stack) == 0:
            return None
        return self.stack.pop()

    def undo(self, store):
        """Apply the inverse of the top entry. Returns kind or None."""
        entry = self.pop()
        if entry is None:
            return None
        if entry.kind == "RUN":
            removed = store.pop_run()
            if removed is None:
                return None
            return "RUN"
        if entry.previous is None:
            store.remove_species(entry.sid)
        else:
            store.put_species(entry.previous)
        return "SPECIES"
