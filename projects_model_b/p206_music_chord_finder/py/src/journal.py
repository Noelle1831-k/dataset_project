"""Bounded transaction history and state rollback."""
from domain import validate_number

MAX_HISTORY = 64


class JournalLog:
    """Stores pre-mutation snapshots in chronological order."""

    def __init__(self):
        self._history = []

    def record(self, snapshot):
        """Append a snapshot just before a successful mutation."""
        if len(self._history) >= MAX_HISTORY:
            self._history.pop(0)
        self._history.append(snapshot)

    def available(self):
        """Count of currently replayable snapshots."""
        return len(self._history)

    def rollback(self, registry, steps):
        """Restore the snapshot taken before the last N mutations."""
        if steps < 1 or steps > len(self._history):
            return ["ERR NO_HISTORY"]
        target = self._history[-steps]
        del self._history[-steps:]
        registry.restore(target)
        return [f"OK ROLLBACK steps={steps} count={registry.count()}"]
