"""Indexed athlete repository and team-level counters."""

from domain import restore_athlete

STARTING_BUDGET = 100000


class Registry:
    """Owns roster identity, budget, and snapshot-safe aggregate state."""

    def __init__(self):
        self.budget = STARTING_BUDGET
        self._players = {}

    def has(self, ident):
        """Return whether an athlete id is currently registered."""
        return ident in self._players

    def add(self, athlete):
        """Insert an athlete after the operation layer checked uniqueness."""
        if athlete.ident in self._players:
            return False
        self._players[athlete.ident] = athlete
        return True

    def get(self, ident):
        """Look up one athlete, returning None when absent."""
        return self._players.get(ident)

    def remove(self, ident):
        """Remove and return an athlete, or None when absent."""
        return self._players.pop(ident, None)

    def all(self):
        """Return roster members in stable id order."""
        return [self._players[key] for key in sorted(self._players)]

    def size(self):
        """Return the current roster size."""
        return len(self._players)

    def snapshot(self):
        """Capture budget and all athlete fields for journal replay."""
        players = tuple(player.as_tuple() for player in self.all())
        return (self.budget, players)

    def restore(self, state):
        """Replace current state from a previously captured snapshot."""
        budget, players = state
        self.budget = budget
        self._players = {
            values[0]: restore_athlete(values)
            for values in players
        }
