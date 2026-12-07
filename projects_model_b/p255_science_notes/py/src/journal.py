"""Transactional journal: bounded snapshots and deterministic rollback."""
from registry import Repository


class JournalLog:
    """A bounded stack of pre-mutation repository snapshots."""

    def __init__(self, limit=64):
        self.limit = limit
        self.states = []

    def record(self, repo):
        """Capture state before a mutation, dropping the oldest when full."""
        if len(self.states) >= self.limit:
            self.states.pop(0)
        self.states.append(repo.snapshot())

    def rollback(self, repo, steps):
        """Restore the state preceding the last steps mutations."""
        count = min(steps, len(self.states))
        if count == 0:
            return 0
        state = self.states[len(self.states) - count]
        repo.restore(state)
        del self.states[len(self.states) - count:]
        return count

    def depth(self):
        return len(self.states)
