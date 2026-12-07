"""Mutation snapshots and reverse-order rollback support."""

from dataclasses import dataclass


@dataclass(frozen=True)
class Snapshot:
    """The full value of one identifier immediately before a mutation."""

    ident: int
    snippet: object


class Journal:
    """LIFO history of pre-mutation entity states."""

    def __init__(self, capacity=4096):
        self._entries = []
        self._capacity = capacity

    def record(self, ident, snippet):
        if len(self._entries) >= self._capacity:
            raise ValueError("journal full")
        self._entries.append(Snapshot(ident, snippet))

    def length(self):
        return len(self._entries)

    def take(self, steps):
        """Pop up to steps snapshots in newest-first order."""
        if steps > len(self._entries):
            return None
        out = []
        for _ in range(steps):
            out.append(self._entries.pop())
        return out

    def clear(self):
        self._entries.clear()
