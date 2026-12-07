"""Transactional snapshot journal used by UNDO replay."""


class JournalLog:
    """Per-run stacks of mutable state snapshots plus lifetime counters."""

    def __init__(self):
        self._stacks = {}
        self._records = 0

    def record(self, run_id, saved):
        """Push a pre-move snapshot for a run."""
        stack = self._stacks.setdefault(run_id, [])
        stack.append(dict(saved))
        self._records += 1

    def depth(self, run_id):
        """Number of undoable moves currently held for a run."""
        return len(self._stacks.get(run_id, ()))

    def can_revert(self, run_id, count):
        """Check that a complete rollback request is satisfiable."""
        return count >= 1 and self.depth(run_id) >= count

    def revert(self, run_id, count):
        """Pop and return snapshots in reverse chronological order."""
        stack = self._stacks.get(run_id, [])
        replayed = []
        for _ in range(count):
            replayed.append(stack.pop())
        return replayed

    def total_records(self):
        """Expose the lifetime number of recorded move transactions."""
        return self._records
