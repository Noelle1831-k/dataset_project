"""Snapshot journal and deterministic multi-step rollback replay."""
class Journal:
    """A stack of pre-mutation registry snapshots."""
    def __init__(self):
        self.states = []

    def checkpoint(self, registry):
        self.states.append(registry.snapshot())

    def depth(self):
        return len(self.states)

    def can_rollback(self, steps):
        """Return whether the requested undo depth is currently available."""
        return 1 <= steps <= len(self.states)

    def rollback(self, registry, steps):
        """Restore the state preceding the requested number of mutations."""
        if steps < 1 or steps > len(self.states):
            return None
        restored = None
        for _ in range(steps):
            restored = self.states.pop()
        if restored is None:
            return None
        registry.restore(restored)
        return len(self.states)
