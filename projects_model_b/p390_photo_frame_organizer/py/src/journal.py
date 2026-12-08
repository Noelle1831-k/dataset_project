"""Versioned transaction journal with deterministic snapshot rollback."""

from domain import Frame
from registry import Registry


class JournalLog:
    """A snapshot log whose index is the public catalog version."""

    def __init__(self) -> None:
        self._snapshots: list[list[Frame]] = [[]]
        self._kinds: list[str] = ["init"]

    def version(self) -> int:
        """Return the latest committed version number."""
        return len(self._snapshots) - 1

    def record(self, registry: Registry, kind: str) -> int:
        """Append a post-operation snapshot and return its new version."""
        self._snapshots.append(registry.snapshot())
        self._kinds.append(kind)
        return self.version()

    def history_size(self) -> int:
        """Expose the number of committed journal entries."""
        return len(self._snapshots)

    def read(self, version: int) -> list[Frame] | None:
        """Read an immutable snapshot by exact version index."""
        if version < 0 or version >= len(self._snapshots):
            return None
        return self._snapshots[version]

    def operation(self, version: int) -> str:
        """Return the operation kind attached to a version."""
        if version < 0 or version >= len(self._kinds):
            return "unknown"
        return self._kinds[version]

    def rollback(self, registry: Registry, target: int) -> int | None:
        """Restore a snapshot, appending a new version when time moves backward."""
        snap = self.read(target)
        if snap is None:
            return None
        registry.restore(snap)
        if target == self.version():
            return target
        return self.record(registry, "rollback")
