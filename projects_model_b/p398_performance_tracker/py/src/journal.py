"""Per-player update history and deterministic rollback replay."""

from domain import METRICS


class JournalLog:
    """Bounded update snapshots retained for athlete corrections."""

    def __init__(self):
        self._entries = {}
        self.replay_total = 0

    def record(self, name, before, after):
        """Append a detached before/after transition."""
        self._entries.setdefault(name, []).append((dict(before), dict(after)))

    def depth(self, name):
        """Number of retained update transitions for a player."""
        return len(self._entries.get(name, []))

    def clear(self, name):
        """Discard history when an athlete is removed."""
        self._entries.pop(name, None)

    def rollback(self, player, steps):
        """Replay the earliest reachable snapshot and trim its tail."""
        entries = self._entries.get(player.name, [])
        actual = min(steps, len(entries))
        if actual == 0:
            return 0
        base = entries[-actual][0]
        player.restore({key: base[key] for key in METRICS})
        del entries[-actual:]
        self.replay_total += actual
        return actual

    def latest_after(self, name):
        """Most recent recorded snapshot, if any."""
        entries = self._entries.get(name, [])
        if not entries:
            return None
        return dict(entries[-1][1])
