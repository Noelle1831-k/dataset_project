"""Transaction journal with snapshot capture and reverse replay."""

import copy
from lexer import InputError


class JournalLog:
    """Ordered state-change records used by deterministic rollback."""

    def __init__(self):
        self.entries = []

    def record(self, kind, uid, before):
        """Append a mutation, copying the prior user state defensively."""
        snapshot = copy.deepcopy(before) if before is not None else None
        self.entries.append({"kind": kind, "uid": uid, "before": snapshot})

    def size(self):
        """Return the number of replayable transactions."""
        return len(self.entries)

    def rollback(self, registry, requested):
        """Undo the newest transactions and return the applied count."""
        if not self.entries:
            raise InputError("EMPTY", "journal")
        applied = requested if requested < len(self.entries) else len(self.entries)
        for _ in range(applied):
            entry = self.entries.pop()
            if entry["before"] is None:
                registry.remove(entry["uid"])
            else:
                registry.put(entry["before"])
        return applied
