"""Undo journal: one compact snapshot per successful mutation."""
from dataclasses import dataclass


@dataclass(frozen=True)
class Undo:
    """Enough state to reverse exactly one registry mutation."""
    operation: str
    ident: str
    prior: object = None


class JournalLog:
    """LIFO history used by ROLLBACK."""

    def __init__(self):
        self._entries = []
        self._applied = 0

    def record(self, operation, ident, prior=None):
        """Push an operation snapshot onto the undo stack."""
        self._entries.append(Undo(operation, ident, prior))
        self._applied += 1

    def pop(self):
        """Pop the newest undo entry, or None when history is empty."""
        if not self._entries:
            return None
        return self._entries.pop()

    def depth(self):
        """Number of reversible mutations currently held."""
        return len(self._entries)

    def applied(self):
        """Total number of recorded successful changes."""
        return self._applied
