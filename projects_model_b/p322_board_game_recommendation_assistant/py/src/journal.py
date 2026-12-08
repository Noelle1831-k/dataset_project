"""Transaction snapshots and deterministic rollback replay."""
from dataclasses import dataclass
from domain import DomainError

HISTORY_LIMIT = 512


@dataclass(frozen=True)
class Snapshot:
    games: tuple
    pref: object


class JournalLog:
    """Retains bounded before-images of successful mutations."""

    def __init__(self):
        self._entries = []

    @property
    def available(self):
        return len(self._entries)

    def capture(self, games, pref):
        self._entries.append(Snapshot(tuple(games), pref))
        if len(self._entries) > HISTORY_LIMIT:
            del self._entries[0]

    def rollback(self, steps, registry):
        available = len(self._entries)
        if available == 0:
            raise DomainError("EMPTY_HISTORY")
        if steps < 1 or steps > available:
            raise DomainError("RANGE", f"steps={steps} available={available}")
        target = self._entries[-steps]
        registry.restore(target.games)
        del self._entries[-steps:]
        return target, len(self._entries)
