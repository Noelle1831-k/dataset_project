"""Bounded transaction journal and rollback support."""
from typing import List, Optional, Tuple

MAX_HISTORY = 256


class Journal:
    """Stores pre-mutation registry snapshots and action labels."""

    def __init__(self) -> None:
        self._snapshots: List[tuple] = []
        self._actions: List[str] = []

    def clear(self) -> None:
        """Drop all rollback history."""
        self._snapshots, self._actions = [], []

    def record(self, action: str, snapshot: tuple) -> None:
        """Save the state immediately before a successful mutation."""
        self._snapshots.append(snapshot)
        self._actions.append(action)
        if len(self._snapshots) > MAX_HISTORY:
            self._snapshots.pop(0)
            self._actions.pop(0)

    def undo(self) -> Optional[Tuple[str, tuple]]:
        """Pop the newest snapshot and return its action label."""
        if not self._snapshots:
            return None
        action = self._actions.pop()
        snapshot = self._snapshots.pop()
        return action, snapshot

    def history(self) -> List[str]:
        """Return remaining action labels in chronological order."""
        return list(self._actions)

    def size(self) -> int:
        """Number of rollback entries currently available."""
        return len(self._snapshots)
