"""Transaction history snapshots and rollback replay."""

from dataclasses import dataclass

from lexer import fail


@dataclass
class StateSnapshot:
    """A detached copy of the mutable league state."""

    teams: dict
    contracts: dict
    matches: int
    goals: int


class JournalLog:
    """A stack of pre-mutation snapshots for exact undo."""

    def __init__(self):
        self._snapshots = []

    def capture(self, registry):
        """Capture live state before attempting a mutation."""
        teams, contracts, matches, goals = registry.export_state()
        return StateSnapshot(teams, contracts, matches, goals)

    def commit(self, snapshot):
        """Commit a pre-state snapshot only after a successful mutation."""
        self._snapshots.append(snapshot)

    def depth(self):
        """Return the number of replayable mutations."""
        return len(self._snapshots)

    def rollback(self, registry, steps):
        """Undo exactly steps mutations, or fail without changing state."""
        if steps < 1 or steps > len(self._snapshots):
            fail("ROLLBACK", "history depth")
        target = self._snapshots[-steps]
        registry.restore_state(target.teams, target.contracts, target.matches, target.goals)
        del self._snapshots[-steps:]
        return "OK ROLLBACK steps={} remaining={}".format(steps, len(self._snapshots))
