"""Bounded mutation history and deterministic snapshot rollback."""

MAX_SNAPSHOTS = 64


class Journal:
    """A stack of pre-mutation registry snapshots."""

    def __init__(self):
        self.states = []

    def clear(self):
        """Discard all history, as done by INIT."""
        self.states = []

    def size(self):
        """Return the number of restorable mutations."""
        return len(self.states)

    def push(self, registry):
        """Record state immediately before a successful mutation."""
        self.states.append(registry.snapshot())
        if len(self.states) > MAX_SNAPSHOTS:
            del self.states[0]

    def rollback(self, registry, steps):
        """Restore up to steps snapshots and report the actual count."""
        actual = 0
        while actual < steps and self.states:
            registry.restore(self.states.pop())
            actual += 1
        return actual
