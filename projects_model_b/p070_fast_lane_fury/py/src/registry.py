"""Indexed racer repository and mutation revision tracking."""

from domain import Racer


class Registry:
    """Identifier-indexed garage with snapshot-friendly aggregate views."""

    def __init__(self):
        self._entries = {}
        self.revision = 0

    def register(self, racer: Racer) -> bool:
        """Insert a new racer, rejecting duplicate identifiers."""
        if racer.ident in self._entries:
            return False
        self._entries[racer.ident] = racer
        return True

    def get(self, ident: str):
        return self._entries.get(ident)

    def remove(self, ident: str) -> bool:
        return self._entries.pop(ident, None) is not None

    def all_racers(self) -> list:
        return list(self._entries.values())

    def count(self) -> int:
        return len(self._entries)

    def total_runs(self) -> int:
        return sum(entry.runs for entry in self._entries.values())

    def total_points(self) -> int:
        return sum(entry.points for entry in self._entries.values())

    def bump_revision(self) -> int:
        self.revision += 1
        return self.revision

    def snapshot(self) -> dict:
        """Return an isolated state image suitable for journal storage."""
        return {
            "rev": self.revision,
            "racers": [entry.snapshot() for entry in self._entries.values()],
        }

    def restore(self, state: dict) -> None:
        """Replace all state from a journal image."""
        self._entries = {}
        for item in state["racers"]:
            racer = Racer.restore(item)
            self._entries[racer.ident] = racer
        self.revision = state["rev"]
