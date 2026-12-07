"""Bounded transaction journal with whole-registry snapshot replay."""
from collections import deque

HISTORY_CAP = 200


class JournalLog:
    """Keep pre-change snapshots so stateful commands can be undone."""

    def __init__(self):
        self._entries = deque()

    def record(self, registry, action, target):
        """Store the state before a successful mutation."""
        self._entries.append({
            "action": action,
            "target": target,
            "snapshot": registry.snapshot(),
        })
        while len(self._entries) > HISTORY_CAP:
            self._entries.popleft()

    def undo(self, registry, steps):
        """Restore the snapshot from `steps` mutations ago."""
        if not self._entries or steps > len(self._entries):
            return False
        snapshot = self._entries[-steps]["snapshot"]
        registry.restore(snapshot)
        for _ in range(steps):
            self._entries.pop()
        return True

    def depth(self):
        """Return rollback history currently available."""
        return len(self._entries)

    def latest(self):
        """Describe the newest journal entry, if any."""
        if not self._entries:
            return None
        entry = self._entries[-1]
        return entry["action"], entry["target"]
