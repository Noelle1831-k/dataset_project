"""Mutation journal with deterministic snapshot replay."""

class JournalError(Exception):
    """Raised when a requested rollback has no corresponding snapshot."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code

class JournalLog:
    """Stack of prior registry states, one per accepted mutation."""

    def __init__(self, registry):
        self._registry = registry
        self._snapshots = []

    def capture(self):
        """Record the state immediately before a mutation."""
        self._snapshots.append(self._registry.snapshot())

    def depth(self):
        """Return the number of available undo levels."""
        return len(self._snapshots)

    def rollback(self, steps):
        """Restore a prior snapshot and discard the replayed tail."""
        if steps < 1:
            raise JournalError("BAD_ARG")
        if steps > len(self._snapshots):
            raise JournalError("EMPTY")
        target = self._snapshots[-steps]
        self._registry.restore(target)
        del self._snapshots[-steps:]
        return steps

    def entries(self):
        """Expose lightweight descriptors for diagnostics and reports."""
        result = []
        index = 0
        for shot in self._snapshots:
            result.append({"index": index, "cars": len(shot)})
            index += 1
        return result
