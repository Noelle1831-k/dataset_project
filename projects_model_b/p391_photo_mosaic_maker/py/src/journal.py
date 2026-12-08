"""Append-only cell mutation journal with deterministic replay undo."""
from registry import Repository


class JournalLog:
    """Per-mosaic stack of (cell, previous tile, placed tile) entries."""

    def __init__(self):
        self.entries = {}

    def record(self, mid, cell, prev, nxt):
        stack = self.entries.get(mid)
        if stack is None:
            stack = []
            self.entries[mid] = stack
        stack.append((cell, prev, nxt))

    def depth(self, mid):
        stack = self.entries.get(mid)
        if stack is None:
            return 0
        return len(stack)

    def clear(self, mid):
        if mid in self.entries:
            del self.entries[mid]

    def rollback(self, registry, mid, k):
        """Replay up to k entries backwards; return the number reverted."""
        stack = self.entries.get(mid)
        if not stack:
            return 0
        mosaic = registry.mosaic(mid)
        reverted = 0
        while stack and reverted < k:
            cell, prev, nxt = stack.pop()
            if nxt is not None:
                registry.tile(nxt).stock += 1
            if prev is not None:
                registry.tile(prev).stock -= 1
            mosaic.cells[cell] = prev
            reverted += 1
        return reverted

    def history(self, mid):
        return list(self.entries.get(mid, []))


def undo_placements(journal, registry, mid, k):
    """Module-level wrapper used by the operation engine."""
    return journal.rollback(registry, mid, k)
