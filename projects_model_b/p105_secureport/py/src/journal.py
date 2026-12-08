"""Transactional snapshot journal and rollback replay."""


class JournalLog:
    """Bounded-by-use stack of complete registry states."""

    def __init__(self):
        """Start with no committed undo points."""
        self.states = []
        self.actions = []

    def record_state(self, action, state):
        """Record a committed mutation and its pre-mutation snapshot."""
        self.states.append(state)
        self.actions.append(action)

    def depth(self):
        """Return the number of available undo points."""
        return len(self.states)

    def history(self):
        """Expose committed action labels in chronological order."""
        return list(self.actions)

    def rollback(self, repository, steps):
        """Restore the last `steps` states, or fail when depth is short."""
        if steps < 1 or steps > len(self.states):
            return None
        for _ in range(steps):
            state = self.states.pop()
            self.actions.pop()
            repository.restore(state)
        return steps
