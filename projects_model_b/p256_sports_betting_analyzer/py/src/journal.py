"""Bounded transaction journal holding full registry snapshots."""
from lexer import TokenError

MAX_HISTORY = 32


class JournalLog:
    """Snapshot stack used by ROLLBACK; mutations are captured before commit."""

    def __init__(self):
        self._snapshots = []

    def __len__(self):
        return len(self._snapshots)

    def capture(self, snapshot):
        """Append a deep snapshot, dropping the oldest at capacity."""
        if len(self._snapshots) == MAX_HISTORY:
            del self._snapshots[0]
        self._snapshots.append([match.clone() for match in snapshot])

    def rewind(self, steps):
        """Pop up to `steps` snapshots and return (state, actual_count)."""
        if not self._snapshots:
            raise TokenError("EMPTY")
        actual = min(steps, len(self._snapshots))
        state = None
        for _ in range(actual):
            state = self._snapshots.pop()
        return state, actual

    def depth(self):
        return len(self._snapshots)
