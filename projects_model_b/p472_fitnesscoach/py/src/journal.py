"""Bounded snapshot journal and rollback replay."""
DEPTH = 16


class JournalLog:
    """LIFO history of registry snapshots taken before each mutation."""

    def __init__(self):
        self.entries = []

    def push(self, snapshot, label, step):
        self.entries.append({"snapshot": snapshot, "label": label, "step": step})
        if len(self.entries) > DEPTH:
            del self.entries[0]

    def pop(self):
        """Most recent entry, or None when history is exhausted."""
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        return len(self.entries)

    def labels(self):
        """Chronological labels, handy for audit-style inspection."""
        return [entry["label"] for entry in self.entries]

    def restore(self, registry, snapshot):
        """Replay a snapshot into the live registry object."""
        registry.exercises = snapshot.exercises
        registry.clients = snapshot.clients
