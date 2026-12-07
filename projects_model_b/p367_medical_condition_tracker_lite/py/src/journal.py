"""Transactional history snapshots and reverse replay."""

MAX_JOURNAL = 900


class JournalEntry:
    """A mutation plus the complete record state that preceded it."""

    def __init__(self, operation, identifier, before):
        self.operation = operation
        self.identifier = identifier
        self.before = before.clone() if before is not None else None


class JournalLog:
    """LIFO mutation journal supporting deterministic rollback."""

    def __init__(self):
        self._entries = []

    def count(self):
        return len(self._entries)

    def has_capacity(self):
        return len(self._entries) < MAX_JOURNAL

    def record(self, operation, identifier, before):
        if not self.has_capacity():
            return False
        self._entries.append(JournalEntry(operation, identifier, before))
        return True

    def rewind(self, registry, steps):
        """Undo steps newest-first; callers validate the requested count."""
        if steps <= 0:
            return "ERR ARG"
        if steps > len(self._entries):
            return "ERR EMPTY"
        for _ in range(steps):
            entry = self._entries.pop()
            if entry.before is None:
                registry.remove(entry.identifier)
            else:
                registry.replace(entry.before.clone())
        return None
