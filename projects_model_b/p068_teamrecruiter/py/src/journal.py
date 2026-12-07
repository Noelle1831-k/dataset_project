"""Transaction journal with compact full-state snapshots and replay rollback."""
from domain import clone_player


class JournalLog:
    """A stack of immutable club snapshots used for deterministic UNDO."""

    def __init__(self):
        self._snapshots = []

    def size(self):
        """Number of snapshots including the initial state."""
        return len(self._snapshots)

    def reset(self, state):
        """Begin a new journal from the current state after INIT."""
        self._snapshots = [self._copy_state(state)]

    def record(self, state):
        """Append a post-operation state after a successful mutation."""
        self._snapshots.append(self._copy_state(state))
        return len(self._snapshots) - 1

    def depth(self):
        """Number of undoable state-changing operations."""
        if not self._snapshots:
            return 0
        return len(self._snapshots) - 1

    def rollback(self, steps):
        """Restore a prior snapshot and discard the superseded tail."""
        if steps < 1 or steps > self.depth():
            return None
        target = len(self._snapshots) - 1 - steps
        restored = self._copy_state(self._snapshots[target])
        self._snapshots = self._snapshots[: target + 1]
        return restored

    def _copy_state(self, state):
        """Clone budget and player records so snapshots never alias live state."""
        return {
            "budget": int(state["budget"]),
            "players": [clone_player(player) for player in state["players"]],
        }
