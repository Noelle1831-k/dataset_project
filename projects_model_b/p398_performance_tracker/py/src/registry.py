"""Indexed athlete repository with lifecycle counters."""

from domain import Player


class Registry:
    """Case-sensitive athlete index preserving insertion order."""

    def __init__(self):
        self._players = {}
        self.registered_total = 0
        self.removed_total = 0
        self.update_total = 0

    def add(self, player):
        """Insert a player, rejecting duplicate names."""
        if player.name in self._players:
            return False
        self._players[player.name] = player
        self.registered_total += 1
        return True

    def get(self, name):
        """Look up a player by exact name."""
        return self._players.get(name)

    def require(self, name):
        """Return an existing player or None."""
        return self._players.get(name)

    def remove(self, name):
        """Delete a player and count the lifecycle event."""
        player = self._players.pop(name, None)
        if player is not None:
            self.removed_total += 1
        return player

    def note_update(self):
        """Count one accepted metric mutation."""
        self.update_total += 1

    def size(self):
        """Number of currently registered athletes."""
        return len(self._players)

    def names(self):
        """Stable insertion-ordered names."""
        return list(self._players.keys())

    def all_players(self):
        """Return all live Player entities."""
        return list(self._players.values())

    def sport_names(self, sport):
        """Live players belonging to one sport."""
        return [p for p in self._players.values() if p.sport == sport]
