"""Transaction history and snapshot-based rollback."""
from typing import List, Tuple
from lexer import CommandError


class JournalLog:
    """Stores pre-mutation snapshots in chronological order."""

    def __init__(self) -> None:
        self._entries: List[Tuple[str, dict]] = []

    def record(self, snapshot: dict, label: str) -> None:
        """Append the state that preceded a successful mutation."""
        self._entries.append((label, snapshot))

    def size(self) -> int:
        """Number of undoable mutations."""
        return len(self._entries)

    def labels(self) -> List[str]:
        """Expose history labels for inspection without changing state."""
        return [label for label, _ in self._entries]

    def rollback(self, amount: int, registry) -> Tuple[int, int]:
        """Restore the snapshot before the latest amount mutations."""
        if amount < 1 or amount > len(self._entries):
            raise CommandError("RANGE")
        start = len(self._entries) - amount
        snapshot = self._entries[start][1]
        del self._entries[start:]
        registry.restore(snapshot)
        return amount, len(self._entries)
