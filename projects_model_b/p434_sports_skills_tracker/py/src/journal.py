"""Mutation journal and deterministic rollback replay."""


class Journal:
    """LIFO stack of complete repository snapshots."""

    def __init__(self):
        self.states = []

    def record(self, state):
        self.states.append(state)

    def size(self):
        return len(self.states)

    def undo(self, steps):
        """Restore the state preceding the last `steps` mutations."""
        if steps < 1 or steps > len(self.states):
            return None
        state = self.states[-steps]
        del self.states[-steps:]
        return state

    def is_empty(self):
        return not self.states

    def peek(self):
        if not self.states:
            return None
        return self.states[-1]

    def clear(self):
        self.states = []
