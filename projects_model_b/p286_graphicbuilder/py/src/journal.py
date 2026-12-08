"""Bounded transaction history and restore logic."""
from collections import deque

JOURNAL_LIMIT = 64


class JournalLog:
    """Stack of pre-mutation repository snapshots."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.snapshots = deque(maxlen=limit)

    def record(self, repo):
        self.snapshots.append(repo.snapshot())

    def discard_last(self):
        if self.snapshots:
            self.snapshots.pop()

    def depth(self):
        return len(self.snapshots)

    def undo(self, repo, steps=1):
        if steps < 1 or len(self.snapshots) < steps:
            return False
        state = None
        for _ in range(steps):
            state = self.snapshots.pop()
        repo.restore(state)
        return True
