"""Snapshot journal: every applied mutation records the prior registry state."""


class JournalLog:
    """LIFO stack of full pre-mutation snapshots plus a churn counter.

    A snapshot is pushed before the mutation lands, so rewinding one step
    restores exactly the state that preceded that single mutation.
    """

    def __init__(self):
        self._snapshots = []
        self._revisions = 0

    def _copy(self, state):
        copied = {}
        for tid in state:
            copied[tid] = state[tid].clone()
        return copied

    def record(self, state):
        """Push a private copy of the pre-mutation state."""
        self._snapshots.append(self._copy(state))
        self._revisions += 1

    def depth(self):
        """Number of rewindable mutations currently held."""
        return len(self._snapshots)

    def revisions(self):
        """Total mutations applied since start-up, never decremented."""
        return self._revisions

    def rewind(self, steps):
        """Pop steps snapshots and return the oldest popped state.

        Each snapshot is a complete state, so the last popped snapshot is
        exactly the state the registry must be restored to.
        """
        if steps <= 0:
            return {}
        restored = {}
        for _ in range(steps):
            restored = self._snapshots.pop()
        return restored
