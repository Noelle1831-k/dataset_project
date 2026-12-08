"""Mutation journal: snapshots, event history, and rollback replay."""

from registry import Registry


class JournalLog:
    """LIFO snapshot history for deterministic undo operations."""

    def __init__(self):
        self._events = []
        self._snapshots = []

    def record(self, event: str, ident: str, registry: Registry) -> None:
        """Record the pre-mutation image and a compact event label."""
        self._events.append({"event": event, "id": ident})
        self._snapshots.append(registry.snapshot())

    def depth(self) -> int:
        return len(self._snapshots)

    def last_event(self) -> dict | None:
        return self._events[-1] if self._events else None

    def rollback(self, steps: int):
        """Pop the requested number of images and return the oldest target."""
        if steps < 1 or steps > len(self._snapshots):
            return None
        target = None
        for _ in range(steps):
            target = self._snapshots.pop()
            self._events.pop()
        return target

    def clear(self) -> None:
        self._events = []
        self._snapshots = []
