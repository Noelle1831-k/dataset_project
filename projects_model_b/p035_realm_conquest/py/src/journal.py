"""Transaction snapshots and deterministic rollback replay."""

from registry import Registry


class Snapshot:
    """One immutable post-mutation revision."""

    def __init__(self, step, state):
        self.step = step
        self.state = state


class Journal:
    """Append-only revision log truncated by rollback."""

    def __init__(self):
        self.entries = []

    def current_step(self):
        """Return the newest committed revision, or zero when empty."""
        return self.entries[-1].step if self.entries else 0

    def record(self, step, registry):
        """Store a detached full state after a successful mutation."""
        self.entries.append(Snapshot(step, registry.snapshot()))

    def restore(self, step):
        """Choose the state at a revision and discard newer entries."""
        if step == 0:
            self.entries = []
            return {"realms": {}, "armies": {}}
        chosen = None
        kept = []
        for entry in self.entries:
            if entry.step <= step:
                kept.append(entry)
            if entry.step == step:
                chosen = entry
        if chosen is None:
            return None
        self.entries = kept
        return chosen.state

    def replay(self, step):
        """Restore a registry from journal history without side effects."""
        state = self.restore(step)
        if state is None:
            return None
        restored = Registry()
        restored.restore(state)
        return restored
