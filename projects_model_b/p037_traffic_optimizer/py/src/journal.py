"""Mutation history snapshots and deterministic rollback replay."""
MAX_HISTORY = 1000


class JournalLog:
    """Keep pre-mutation repository snapshots in commit order."""

    def __init__(self):
        self.stack = []

    def remember(self, registry):
        """Record a snapshot before a successful mutation."""
        self.stack.append(registry.snapshot())
        if len(self.stack) > MAX_HISTORY:
            del self.stack[0]

    def rollback(self, registry, steps):
        """Restore the state before the last n mutations."""
        if steps <= 0:
            raise ValueError("ARG")
        if steps > len(self.stack):
            raise ValueError("NO_HISTORY")
        state = None
        for _ in range(steps):
            state = self.stack.pop()
        registry.restore(state)
        total, _, _ = registry.counts()
        return [f"OK ROLLBACK steps={steps} roads={total}"]

    def depth(self):
        """Number of available undo steps."""
        return len(self.stack)
