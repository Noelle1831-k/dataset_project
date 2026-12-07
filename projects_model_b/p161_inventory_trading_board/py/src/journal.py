"""Bounded transaction journal with snapshot capture and replay rollback."""

import domain


class JournalLog:
    def __init__(self):
        self.snaps = []

    def capture(self, registry):
        # Record the pre-mutation state; the oldest entry ages out when full.
        if len(self.snaps) >= domain.MAX_JOURNAL:
            self.snaps.pop(0)
        self.snaps.append(registry.snapshot())

    def depth(self):
        return len(self.snaps)

    def can_replay(self, steps):
        # A replay is possible only when the requested depth is stored.
        return steps >= 1 and steps <= len(self.snaps)

    def rollback(self, registry, steps):
        # Restore the snapshot that precedes the last `steps` mutations.
        depth = len(self.snaps)
        if steps > depth:
            return None, "ERR EMPTY depth=%d" % depth
        target = depth - steps
        snapshot = self.snaps[target]
        registry.restore(snapshot)
        del self.snaps[target:]
        remaining = len(self.snaps)
        return remaining, None
