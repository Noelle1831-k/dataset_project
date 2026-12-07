"""Mutation snapshots and inverse replay."""


class JournalLog:
    """LIFO journal storing enough state to invert each mutation."""

    def __init__(self):
        self.entries = []

    def record_add(self, ident):
        """Record that a newly tracked id should disappear on undo."""
        self.entries.append({"kind": "add", "id": ident})

    def record_before(self, entity):
        """Record the complete entity state preceding an update/remove."""
        self.entries.append({"kind": "before", "entity": entity})

    def size(self):
        """Number of replayable mutations."""
        return len(self.entries)

    def rollback(self, registry, steps):
        """Undo up to steps mutations and return the applied count."""
        applied = 0
        while applied < steps and self.entries:
            entry = self.entries.pop()
            if entry["kind"] == "add":
                registry.discard(entry["id"])
            else:
                registry.put(entry["entity"])
            applied += 1
        return applied

    def clear(self):
        """Discard all replay history."""
        self.entries = []
