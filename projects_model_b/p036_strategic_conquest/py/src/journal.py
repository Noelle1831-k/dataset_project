"""Journal of pre-mutation snapshots supporting bounded rollback replay."""
from registry import Registry


class JournalLog:
    """A last-in-first-out history of campaign state transactions."""

    def __init__(self):
        self.entries: list[tuple[str, tuple]] = []

    def clear(self) -> None:
        """Discard history, normally when a new world is initialized."""
        self.entries = []

    def record(self, label: str, registry: Registry) -> None:
        """Store the state immediately before a mutation."""
        self.entries.append((label, registry.snapshot()))

    def rollback(self, registry: Registry, steps: int) -> tuple[str | None, int]:
        """Restore N mutations at once; leave state untouched on range errors."""
        if not self.entries:
            return "ERR EMPTY", 0
        if steps > len(self.entries):
            return "ERR RANGE", 0
        snapshot = self.entries[-steps][1]
        registry.restore(snapshot)
        del self.entries[-steps:]
        return None, len(self.entries)

    def depth(self) -> int:
        """Expose the number of replayable transactions."""
        return len(self.entries)
