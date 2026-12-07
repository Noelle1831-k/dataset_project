"""Transaction journal with bounded snapshot history and rollback replay."""

MAX_ENTRIES = 64


class JournalLog:
    """Bounded pre-state snapshot log used to replay undo operations."""

    def __init__(self, limit=MAX_ENTRIES):
        self.limit = limit
        self.entries = []

    def depth(self):
        """Number of rollback steps currently available."""
        return len(self.entries)

    def record(self, label, snapshot):
        """Append the pre-state snapshot for one mutation."""
        self.entries.append({"label": label, "state": snapshot})
        if len(self.entries) > self.limit:
            del self.entries[0]

    def rollback(self, steps, registry):
        """Restore the pre-state of the n-th most recent mutation."""
        if not self.entries:
            raise ValueError("ROLLBACK_EMPTY")
        if steps < 1 or steps > len(self.entries):
            raise ValueError("ROLLBACK_RANGE")
        snapshot = self.entries[-steps]["state"]
        del self.entries[-steps:]
        registry.load(snapshot)
        return {
            "steps": steps,
            "shots": registry.count_shots(),
            "athletes": registry.count_athletes(),
        }

    def labels(self):
        """Recent mutation labels, oldest first, for audit-style output."""
        return [entry["label"] for entry in self.entries]
