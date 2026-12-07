"""Checkpoint history used by the ROLLBACK command."""


class JournalLog:
    """A linear stack of complete registry snapshots."""

    def __init__(self):
        self.states = []

    def commit(self, registry):
        """Record the post-mutation state as a new checkpoint."""
        self.states.append(registry.clone())

    def depth(self):
        return max(0, len(self.states) - 1)

    def rollback(self, registry, steps):
        """Restore the state preceding the last `steps` mutations."""
        if steps < 1:
            return None
        if not self.states or steps > self.depth():
            return None
        target = len(self.states) - 1 - steps
        restored = self.states[target].clone()
        registry.items = restored.items
        del self.states[target + 1:]
        return target
