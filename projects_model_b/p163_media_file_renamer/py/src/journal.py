"""Transactional snapshots and reverse replay for catalog mutations."""
from domain import clone


class JournalLog:
    """A bounded-by-input stack of before-image transaction maps."""
    def __init__(self):
        self._transactions = []

    def record(self, snapshots):
        """Append one transaction; values are records or None for creation."""
        frozen = {fid: (clone(record) if record is not None else None)
                  for fid, record in snapshots.items()}
        self._transactions.append(frozen)

    def count(self):
        """Number of replayable mutation transactions."""
        return len(self._transactions)

    def rollback(self, steps, registry):
        """Revert up to steps transactions and return the actual count."""
        if steps <= 0 or not self._transactions:
            return 0
        actual = min(steps, len(self._transactions))
        for _ in range(actual):
            snapshots = self._transactions.pop()
            for fid, before in reversed(list(snapshots.items())):
                if before is None:
                    registry.delete(fid)
                else:
                    registry.restore(before)
        return actual
