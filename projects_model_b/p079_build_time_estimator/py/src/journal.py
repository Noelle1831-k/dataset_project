"""Transaction journal with full pre-operation snapshots and replay."""
from dataclasses import dataclass


@dataclass(frozen=True)
class JournalEntry:
    """One successful mutation and the registry state before it."""

    operation: str
    ident: str
    snapshot: dict


class JournalLog:
    """Append-only history supporting multi-step deterministic rollback."""

    def __init__(self):
        self._entries = []

    def record(self, operation, ident, snapshot):
        """Record a mutation's operation label, identifier, and prior state."""
        self._entries.append(
            JournalEntry(operation=operation, ident=ident, snapshot=dict(snapshot))
        )

    def depth(self):
        """Number of replayable mutations."""
        return len(self._entries)

    def describe_last(self):
        """Describe the newest entry for diagnostics or inspection."""
        if not self._entries:
            return "NONE"
        entry = self._entries[-1]
        return f"{entry.operation}:{entry.ident}"

    def revert(self, steps):
        """Restore the snapshot from steps mutations ago and drop that suffix."""
        if steps < 1:
            return None, "BAD_ARG"
        if steps > len(self._entries):
            return None, "UNDERFLOW"
        target = self._entries[-steps].snapshot
        del self._entries[-steps:]
        return dict(target), None
