"""Bounded transaction snapshots and rollback replay."""
from typing import List

from domain import Trip


class JournalLog:
    """Stack of pre-mutation registry images."""

    def __init__(self, capacity: int = 500) -> None:
        self._history: List[List[Trip]] = []
        self._capacity = capacity

    def record(self, state: List[Trip]) -> None:
        if len(self._history) >= self._capacity:
            del self._history[0]
        self._history.append(list(state))

    def depth(self) -> int:
        return len(self._history)

    def rollback(self, steps: int) -> List[Trip]:
        if steps < 1 or steps > len(self._history):
            raise ValueError("ERR_BAD_ROLLBACK")
        target: List[Trip] = []
        for _ in range(steps):
            target = self._history.pop()
        return target

    def clear(self) -> None:
        self._history.clear()
