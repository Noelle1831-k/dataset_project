"""Mutation journal: bounded before-image log with rollback replay."""
from collections import deque

from domain import restore

MAX_ENTRIES = 256


class JournalLog:
    """Append-only (bounded) history of state-changing puzzle operations."""

    def __init__(self, limit=MAX_ENTRIES):
        self.limit = limit
        self.entries = deque()
        self.sequence = 0

    def record(self, pid, before):
        """Push a before-image for a mutation, trimming the oldest overflow."""
        self.entries.append((self.sequence, pid, before))
        self.sequence += 1
        while len(self.entries) > self.limit:
            self.entries.popleft()

    def size(self):
        """Number of replayable mutations."""
        return len(self.entries)

    def latest(self):
        """Newest entry or None when the log is empty."""
        return self.entries[-1] if self.entries else None

    def undo(self, repo, count):
        """Replay newest first-images backwards, returning how many applied."""
        applied = 0
        while applied < count and self.entries:
            _seq, pid, before = self.entries.pop()
            piece = repo.get(pid)
            if piece is None:
                continue
            restore(piece, before)
            applied += 1
        repo.recount()
        return applied

    def clear(self):
        """Drop all history (used when a fresh board is registered)."""
        self.entries.clear()
        self.sequence = 0
