"""Transactional revision log with snapshot-replay rollback support."""

ADD = "ADD"
MODIFY = "MODIFY"
DELETE = "DELETE"


class Entry:
    """One recorded mutation: the state before and after the change."""

    __slots__ = ("action", "body_id", "before", "after")

    def __init__(self, action, body_id, before, after):
        self.action = action
        self.body_id = body_id
        self.before = before
        self.after = after


class Journal:
    """Append-only log of catalog mutations that supports reverse replay."""

    def __init__(self):
        self._entries = []

    def record(self, action, body_id, before, after):
        """Append a mutation entry to the log."""
        self._entries.append(Entry(action, body_id, before, after))

    def revisions(self):
        """Return the number of live journal entries."""
        return len(self._entries)

    def revisions_for(self, body_id):
        """Return how many live entries mention an identifier."""
        total = 0
        for entry in self._entries:
            if entry.body_id == body_id:
                total += 1
        return total

    def rollback(self, registry, steps):
        """Undo up to `steps` entries; return remaining revisions or None."""
        if not self._entries:
            return None
        undone = 0
        while undone < steps and self._entries:
            entry = self._entries.pop()
            if entry.before is None:
                registry.remove(entry.body_id)
            else:
                registry.replace(entry.before)
            undone += 1
        return len(self._entries)
