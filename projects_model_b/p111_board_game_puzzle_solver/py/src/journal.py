"""Undo snapshot stack and lightweight transactional event history."""

MAX_SNAPSHOTS = 1000


class Snapshot:
    """Pre-play values required to reverse one committed move."""

    def __init__(self, piece_id, budget_remaining, score, moves):
        self.piece_id = piece_id
        self.budget_remaining = budget_remaining
        self.score = score
        self.moves = moves


class JournalLog:
    """LIFO snapshot store paired with an append-only command event list."""

    def __init__(self):
        self._snapshots = []
        self._events = []

    def reset(self):
        """Forget all rollback frames and prior events."""
        self._snapshots = []
        self._events = []

    def record(self, action, piece_id, tick):
        """Append a compact transaction event for auditability."""
        self._events.append((action, piece_id, tick))
        if len(self._events) > 2000:
            self._events = self._events[-2000:]

    def push(self, snapshot):
        """Store a rollback frame before a play commits."""
        if len(self._snapshots) >= MAX_SNAPSHOTS:
            raise ValueError("journal capacity")
        self._snapshots.append(snapshot)

    def pop(self):
        """Remove and return the newest frame, or None when empty."""
        if not self._snapshots:
            return None
        return self._snapshots.pop()

    def depth(self):
        """Return the number of currently reversible plays."""
        return len(self._snapshots)

    def event_count(self):
        """Return the retained transaction event count."""
        return len(self._events)
