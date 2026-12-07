"""Bounded transaction history with snapshot capture and replay."""

from lexer import ParseError

MAX_HISTORY = 256


class JournalLog:
    """LIFO snapshot log; each successful mutation captures its pre-state."""

    def __init__(self):
        self.snapshots = []

    def record(self, registry):
        """Capture a deep clone before a committed mutation."""
        if len(self.snapshots) >= MAX_HISTORY:
            self.snapshots.pop(0)
        self.snapshots.append(registry.clone())

    def remaining(self):
        """Number of rollback steps currently available."""
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Pop up to `steps` snapshots and return the restored registry."""
        if not self.snapshots:
            raise ParseError("EMPTY")
        actual = min(steps, len(self.snapshots))
        restored = registry
        for _ in range(actual):
            restored = self.snapshots.pop()
        return restored, actual

    def clear(self):
        """Discard history, used by deterministic test harness resets."""
        self.snapshots = []
