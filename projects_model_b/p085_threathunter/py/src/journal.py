"""Mutation journal with reverse-order state restoration."""


class JournalLog:
    """Stores before-images for the most recent mutations."""

    def __init__(self):
        self.entries = []

    def push(self, record_id, before):
        """Record an entity's prior state; None means it did not exist."""
        self.entries.append((record_id, dict(before) if before is not None else None))

    def size(self):
        """Return the number of undo entries."""
        return len(self.entries)

    def is_empty(self):
        """Report whether no undo history is available."""
        return not self.entries

    def rollback(self, registry, steps):
        """Restore the last `steps` mutations without recording new history."""
        for _ in range(steps):
            record_id, before = self.entries.pop()
            if before is None:
                registry.delete(record_id)
            else:
                registry.put(dict(before))
