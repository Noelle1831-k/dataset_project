"""Checkpoint journal and deterministic rollback replay."""
import copy

MAX_SNAPSHOTS = 1100


class JournalLog:
    """Stack of detached game-state snapshots."""

    def __init__(self):
        self._snapshots = []

    def record(self, state):
        """Append a deep copy and enforce the fixed capacity."""
        if len(self._snapshots) >= MAX_SNAPSHOTS:
            return "CAP"
        self._snapshots.append(copy.deepcopy(state))
        return None

    def depth(self):
        """Return the number of restorable checkpoints."""
        return len(self._snapshots)

    def can_rollback(self, steps):
        """Reject rolls that would move before the INIT checkpoint."""
        return 1 <= steps < len(self._snapshots)

    def rollback(self, steps):
        """Restore the state `steps` checkpoints back and truncate history."""
        if not self.can_rollback(steps):
            return None
        index = len(self._snapshots) - 1 - steps
        state = copy.deepcopy(self._snapshots[index])
        del self._snapshots[index + 1:]
        return state
