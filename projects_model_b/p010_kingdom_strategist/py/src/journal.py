"""Transaction journal with snapshot recording and replay rollback."""


class Journal:
    """LIFO history of complete pre-mutation state snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, action, snapshot):
        """Store a pre-mutation snapshot immediately before applying an op."""
        self.entries.append({"action": action, "state": snapshot})

    def count(self):
        return len(self.entries)

    def undo(self, steps):
        """Return the state preceding the requested number of operations."""
        if steps <= 0 or steps > len(self.entries):
            return None
        mark = len(self.entries) - steps
        state = self.entries[mark]["state"]
        del self.entries[mark:]
        return state

    def labels(self):
        return [entry["action"] for entry in self.entries]
