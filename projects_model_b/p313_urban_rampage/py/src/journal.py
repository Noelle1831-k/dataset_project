"""Transaction journal holding pre-mutation snapshots for ROLLBACK."""

MAX_DEPTH = 64


class JournalLog:
    """Bounded snapshot stack with replay-to-depth semantics."""

    def __init__(self, depth=MAX_DEPTH):
        self.depth = depth
        self.entries = []

    def capture(self, registry):
        """Record state before a mutation, trimming the oldest entry."""
        self.entries.append(registry.snapshot())
        if len(self.entries) > self.depth:
            self.entries.pop(0)

    def size(self):
        """Current number of stored snapshots."""
        return len(self.entries)

    def peek_turn(self):
        """Turn of the newest snapshot, or -1 when empty."""
        if not self.entries:
            return -1
        camp = self.entries[-1]["campaign"]
        return camp.turn if camp is not None else -1

    def replay(self, registry, steps):
        """Restore the state preceding the last `steps` mutations."""
        if not self.entries:
            return (False, "ERR EMPTY")
        if steps > len(self.entries):
            return (False, "ERR EMPTY depth=%d" % len(self.entries))
        target = self.entries[len(self.entries) - steps]
        registry.restore(target)
        for _ in range(steps):
            self.entries.pop()
        turn = target["campaign"].turn if target["campaign"] is not None else 0
        return (True, turn)
