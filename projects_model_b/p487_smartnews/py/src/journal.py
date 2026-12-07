"""Bounded transaction journal and snapshot replay."""

from collections import deque

from lexer import CliError

JOURNAL_CAPACITY = 64


class JournalLog:
    """Stores pre-mutation registry snapshots in chronological order."""

    def __init__(self, capacity=JOURNAL_CAPACITY):
        self._snapshots = deque(maxlen=capacity)

    def capture(self, registry):
        """Record a complete state before applying one mutation."""
        self._snapshots.append(registry.snapshot())

    def size(self):
        """Current number of replayable snapshots."""
        return len(self._snapshots)

    def rollback(self, amount=1):
        """Replay the newest snapshots and return the oldest restored state."""
        if not self._snapshots:
            raise CliError("EMPTY")
        wanted = min(amount, len(self._snapshots))
        state = None
        for _ in range(wanted):
            state = self._snapshots.pop()
        return state, wanted
