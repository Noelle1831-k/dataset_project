"""Snapshot journal used for deterministic rollback replay."""
class JournalLog:
    """Keeps one immutable state snapshot after each successful mutation."""
    def __init__(self, initial_state=None):
        base = dict(initial_state or {})
        self.snapshots = [base]
        self.actions = []

    def record(self, action, state):
        self.snapshots.append(state)
        self.actions.append(action)
        return len(self.snapshots) - 1

    def version(self):
        return len(self.snapshots) - 1

    def rollback(self, steps):
        """Move back `steps` versions and discard newer snapshots."""
        if steps < 0 or steps >= len(self.snapshots):
            return None
        target = len(self.snapshots) - 1 - steps
        state = self.snapshots[target]
        self.snapshots = self.snapshots[:target + 1]
        self.actions = self.actions[:target]
        return state, target

    def last_action(self):
        return self.actions[-1] if self.actions else "BASE"
