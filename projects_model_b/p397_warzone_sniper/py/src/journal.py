"""Bounded transaction log and rollback snapshot storage."""

import copy

MAX_SNAPSHOTS = 256


class JournalLog:
    """Ring-like history of successful state-changing commands."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Drop all recorded history for a fresh mission."""
        self.entries = []

    def record(self, label, mission, repository):
        """Capture pre-command mission and registry state."""
        if len(self.entries) >= MAX_SNAPSHOTS:
            self.entries.pop(0)
        snapshot = (
            label,
            copy.deepcopy(mission),
            repository.snapshot(),
            repository.added,
            repository.eliminated,
        )
        self.entries.append(snapshot)

    def undo(self):
        """Pop the latest snapshot or report an exhausted history."""
        if not self.entries:
            raise ValueError("EMPTY_HISTORY")
        return self.entries.pop()

    def depth(self):
        """Expose the current rollback depth for diagnostics."""
        return len(self.entries)
