"""Bounded undo journal storing complete pre-operation state snapshots."""


class Journal:
    """LIFO transaction history with deterministic rollback replay."""

    def __init__(self):
        self.entries = []

    def capture(self, registry, preferences):
        """Record pre-change values only after a command has validated."""
        self.entries.append((registry.snapshot(), dict(preferences)))
        if len(self.entries) > 4096:
            self.entries.pop(0)

    def rollback(self, count, registry, preferences):
        """Restore up to count snapshots and report how many were applied."""
        applied = 0
        while applied < count and self.entries:
            snapshot, old_preferences = self.entries.pop()
            registry.restore(snapshot)
            preferences.clear()
            preferences.update(old_preferences)
            applied += 1
        return applied

    def depth(self):
        return len(self.entries)
