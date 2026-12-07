"""Transaction journal holding pre-mutation snapshots for deterministic undo."""

from copy import deepcopy

JOURNAL_LIMIT = 64


class JournalLog:
    """Stack of labelled snapshots with bounded retention."""

    def __init__(self):
        self.records = []

    def clear(self):
        """Discard all rollback history."""
        self.records = []

    def capture(self, operation, state, buildings):
        """Record a deep copy before a state-changing operation."""
        self.records.append({
            "operation": operation,
            "state": deepcopy(state),
            "buildings": deepcopy(buildings),
        })
        if len(self.records) > JOURNAL_LIMIT:
            self.records.pop(0)

    def depth(self):
        """Return the number of available rollback points."""
        return len(self.records)

    def undo(self, steps):
        """Restore the requested snapshot and drop newer history."""
        if steps <= 0 or steps > len(self.records):
            return None
        index = len(self.records) - steps
        snapshot = self.records[index]
        self.records = self.records[:index]
        return deepcopy(snapshot)

    def last_operation(self):
        """Describe the newest journal entry without consuming it."""
        if not self.records:
            return "none"
        return self.records[-1]["operation"]
