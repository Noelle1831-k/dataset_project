"""Transaction journal with full-state snapshots and replay rollback."""
from registry import Registry


class JournalLog:
    """Append-only history of post-mutation snapshots."""

    def __init__(self):
        self._snapshots = []
        self._actions = []

    def record(self, registry, action):
        """Store the state reached after one successful mutation."""
        self._snapshots.append(registry.snapshot())
        self._actions.append(action)

    def depth(self):
        return len(self._snapshots)

    def last_action(self):
        """Return the latest action token or an empty marker."""
        return self._actions[-1] if self._actions else "NONE"

    def rollback(self, registry, steps):
        """Undo exactly `steps` transactions and restore the prior state."""
        if steps < 1:
            raise ValueError("BAD_ARG")
        if not self._snapshots:
            raise ValueError("EMPTY")
        if steps > len(self._snapshots):
            raise ValueError("BAD_ARG")
        target = len(self._snapshots) - steps
        del self._snapshots[target:]
        del self._actions[target:]
        if target == 0:
            registry.restore({})
        else:
            registry.restore(self._snapshots[target - 1])
        return steps, len(self._snapshots)


def create_journal():
    """Construct an empty journal for a fresh engine."""
    return JournalLog()
