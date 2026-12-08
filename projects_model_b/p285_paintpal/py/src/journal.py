"""Snapshot history and deterministic multi-step rollback replay."""

from registry import Repository


class JournalLog:
    """Stores pre-mutation snapshots in chronological order."""

    def __init__(self):
        self._frames = []

    def depth(self):
        return len(self._frames)

    def capture(self, registry):
        self._frames.append(registry.snapshot())

    def rollback(self, registry, steps):
        available = len(self._frames)
        effective = steps if steps < available else available
        if effective <= 0:
            return 0
        target_index = available - effective
        target = self._frames[target_index]
        registry.restore(target)
        del self._frames[target_index:]
        return effective

    def clear(self):
        self._frames = []

    def replay_summary(self):
        return {"depth": len(self._frames),
                "oldest": self._frames[0] if self._frames else None}


def build_workspace():
    """Compose the shared registry and journal used by the engine."""
    return Repository(), JournalLog()
