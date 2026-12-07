"""Mutation history and deterministic rollback replay."""

from lexer import InputError


class JournalLog:
    """Stores state snapshots preceding each successful mutation."""

    def __init__(self):
        self._snapshots = []

    def record(self, registry):
        """Append the pre-mutation state before an operation commits."""
        self._snapshots.append(registry.snapshot())

    def depth(self):
        """Return how many mutations are currently reversible."""
        return len(self._snapshots)

    def rollback(self, registry, count):
        """Restore the snapshot count actions back and discard its suffix."""
        if count < 1 or count > len(self._snapshots):
            raise InputError("RANGE")
        target = self._snapshots[-count]
        registry.restore(target)
        del self._snapshots[-count:]
        return registry
