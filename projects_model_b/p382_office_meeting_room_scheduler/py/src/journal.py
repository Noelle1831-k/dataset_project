"""Transactional snapshot history and deterministic rollback replay."""

from domain import DomainError, MAX_HISTORY

ERR_RANGE = "RANGE"
ERR_STATE = "STATE"


class JournalLog:
    """Keeps pre-mutation snapshots in bounded chronological order."""

    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.snapshots = []

    def record(self, snapshot):
        """Record one successful state change, dropping the oldest if full."""
        self.snapshots.append(snapshot)
        if len(self.snapshots) > self.limit:
            self.snapshots.pop(0)

    def depth(self):
        """Number of currently reversible mutations."""
        return len(self.snapshots)

    def rollback(self, steps, registry):
        """Restore the state before the last `steps` mutations."""
        if steps <= 0:
            raise DomainError(ERR_RANGE)
        if not self.snapshots:
            raise DomainError(ERR_STATE)
        if steps > len(self.snapshots):
            raise DomainError(ERR_RANGE)
        target = self.snapshots[-steps]
        registry.restore(target)
        del self.snapshots[len(self.snapshots) - steps:]
        return steps
