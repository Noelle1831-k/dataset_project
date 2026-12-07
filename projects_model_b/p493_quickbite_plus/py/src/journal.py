"""Transaction snapshots and reverse replay for catalog mutations."""

import registry


class Journal:
    """An append-only stack of pre-mutation registry snapshots."""

    def __init__(self):
        self.history = []
        self.rollback_count = 0

    def record(self, snapshot):
        self.history.append(snapshot)

    def size(self):
        return len(self.history)

    def rollbacks(self):
        return self.rollback_count

    def rollback(self, reg, steps):
        """Restore up to `steps` snapshots and return the number replayed."""
        if not self.history or steps <= 0:
            return 0
        actual = min(steps, len(self.history))
        for _ in range(actual):
            state = self.history.pop()
            reg.restore(state)
        self.rollback_count += 1
        return actual

    def peek(self):
        """Read the newest snapshot without consuming it, for diagnostics."""
        return self.history[-1] if self.history else None


def journal_brief(journal):
    """A compact deterministic tuple used by tests and report tooling."""
    return journal.size(), journal.rollbacks()
