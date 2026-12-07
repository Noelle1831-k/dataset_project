"""Mutation journal and atomic per-asset snapshot replay."""
from domain import snapshot


class JournalLog:
    """Per-asset stacks of pre-mutation snapshots."""

    def __init__(self):
        self.history = {}

    def record(self, ident, existed, prior):
        """Push the state that existed immediately before a mutation."""
        stack = self.history.setdefault(ident, [])
        stack.append((existed, snapshot(prior) if prior is not None else None))

    def depth(self, ident):
        """Return the number of replayable snapshots for an asset."""
        return len(self.history.get(ident, ()))

    def rollback(self, ident, steps, registry):
        """Atomically replay up to steps snapshots, or return False."""
        stack = self.history.get(ident, [])
        if steps < 1 or len(stack) < steps:
            return False
        for _ in range(steps):
            existed, prior = stack.pop()
            if existed and prior is not None:
                registry.put(prior)
            else:
                registry.remove(ident)
        return True
