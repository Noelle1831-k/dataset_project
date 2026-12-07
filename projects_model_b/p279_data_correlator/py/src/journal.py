"""Bounded transaction journal with snapshot replay."""

from registry import Repository


class JournalLog:
    """A LIFO history of repository snapshots."""

    def __init__(self, capacity=128):
        self.capacity = capacity
        self._frames = []

    def depth(self):
        """Return the number of undoable frames."""
        return len(self._frames)

    def record(self, payload):
        """Push a frozen state, discarding the oldest frame if full."""
        if len(self._frames) >= self.capacity:
            self._frames.pop(0)
        self._frames.append(payload)

    def peek(self):
        """Return the newest frame without consuming it."""
        return self._frames[-1] if self._frames else None

    def undo(self, repository, limit):
        """Replay up to limit snapshots and return the applied count."""
        applied = 0
        while applied < limit and self._frames:
            payload = self._frames.pop()
            repository.restore(payload)
            applied += 1
        return applied

    def summary(self):
        """Return a stable journal depth summary."""
        return "frames=%d capacity=%d" % (len(self._frames), self.capacity)


def create_journal(capacity=128):
    """Construct a bounded journal for the operation engine."""
    return JournalLog(capacity)


def replay_frames(repository, frames):
    """Replay an explicit frame list from oldest to newest."""
    for payload in frames:
        repository.restore(payload)
    return len(frames)


def journal_is_empty(journal):
    """Predicate used by rollback policy checks."""
    return journal.depth() == 0
