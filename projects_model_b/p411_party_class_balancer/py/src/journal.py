"""Mutation history and deterministic rollback replay."""


class JournalLog:
    """Stores a complete pre-mutation snapshot for each successful change."""

    def __init__(self):
        self.entries = []

    def record(self, registry, label):
        """Capture registry state before applying a mutation."""
        state = registry.snapshot()
        self.entries.append({"state": state, "label": label})

    def depth(self):
        """Return the number of replayable mutations."""
        return len(self.entries)

    def rollback(self, registry, amount):
        """Undo up to amount mutations and return the number applied."""
        if not self.entries:
            return 0
        applied = min(amount, len(self.entries))
        target = self.entries[-applied]["state"]
        registry.restore(target)
        del self.entries[-applied:]
        return applied

    def labels(self):
        """Return labels in chronological order for diagnostics."""
        return [record["label"] for record in self.entries]
