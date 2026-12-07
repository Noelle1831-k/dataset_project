"""Mutation history and snapshot-based rollback replay."""

from lexer import LexError
from domain import copy_record


class Journal:
    """Bounded undo history holding detached registry snapshots."""

    def __init__(self):
        self.snapshots = []
        self.mutations = 0
        self.rollbacks = 0
        self.restored = 0

    def capture(self, records):
        """Record the complete pre-mutation state."""
        self.snapshots.append([copy_record(record) for record in records])
        self.mutations += 1

    def depth(self):
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore the state preceding the oldest undone mutation."""
        if steps < 1 or steps > len(self.snapshots):
            raise LexError("RANGE")
        target = self.snapshots[len(self.snapshots) - steps]
        registry.restore(target)
        self.snapshots = self.snapshots[: len(self.snapshots) - steps]
        self.rollbacks += 1
        self.restored += steps
        return steps
