"""Bounded transaction journal and rollback replay support."""

MAX_JOURNAL = 8192


class Journal:
    """LIFO mutation history holding complete pre-change snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, kind, territory_id, before=None):
        """Append one undo record: create, update or delete."""
        if len(self.entries) >= MAX_JOURNAL:
            return False
        self.entries.append((kind, territory_id, before))
        return True

    def available(self):
        """Report how many undo records remain."""
        return len(self.entries)

    def pop_steps(self, steps):
        """Pop up to a requested number of records in reverse chronological order."""
        taken = []
        for _ in range(steps):
            if not self.entries:
                break
            taken.append(self.entries.pop())
        return taken
