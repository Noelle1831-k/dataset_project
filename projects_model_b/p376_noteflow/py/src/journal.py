"""Bounded transaction history with clone-based state restoration."""

from domain import FlowError
from registry import Registry


class JournalLog:
    """Records pre-mutation snapshots for exact backwards replay."""

    def __init__(self, limit=512):
        self.limit = limit
        self.states = []

    def record(self, registry):
        if len(self.states) >= self.limit:
            self.states.pop(0)
        self.states.append(registry.snapshot())

    def depth(self):
        return len(self.states)

    def rollback(self, count):
        """Undo count mutations and return the target snapshot, if any."""
        if count < 0 or count > len(self.states):
            raise FlowError("RANGE")
        if count == 0:
            return None
        index = len(self.states) - count
        restored = self.states[index].snapshot()
        del self.states[index:]
        return restored
