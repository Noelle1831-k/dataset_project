"""Snapshot history and deterministic rollback replay."""


class JournalLog:
    """Append-only stack of pre-mutation registry snapshots."""

    def __init__(self, initial_state):
        self._frames = [("init", dict(initial_state))]

    def record(self, label, state):
        self._frames.append((label, dict(state)))

    def depth(self):
        return len(self._frames) - 1

    def labels(self):
        return [label for label, _ in self._frames[1:]]

    def rollback(self, steps, registry):
        """Restore the state preceding `steps` committed mutations."""
        if steps < 1 or steps > self.depth():
            return 0
        target = len(self._frames) - 1 - steps
        registry.restore(self._frames[target][1])
        del self._frames[target + 1 :]
        return steps

    def replay(self, registry):
        """Restore the oldest frame, discarding all history."""
        registry.restore(self._frames[0][1])
        del self._frames[1:]
        return 0
