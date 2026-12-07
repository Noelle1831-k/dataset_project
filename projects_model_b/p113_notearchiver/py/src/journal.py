"""Mutation journal holding before/after snapshots for replay."""

from domain import clone


class Journal:
    """Append-only stack of snapshot pairs, popped by ROLLBACK."""

    def __init__(self):
        self._records = []

    def record(self, before, after):
        """Store an immutable copy of the pre-mutation and post-mutation state."""
        frozen = clone(before) if before is not None else None
        self._records.append((frozen, after.nid, clone(after)))

    def size(self):
        return len(self._records)

    def undo(self, count, registry):
        """Replay backwards at most `count` steps, returning steps applied."""
        undone = 0
        while undone < count and self._records:
            before, nid, _after = self._records.pop()
            if before is None:
                registry.drop(nid)
            else:
                registry.put(before)
            undone += 1
        return undone
