"""Case-normalized in-memory player repository with copyable state snapshots."""

from copy import deepcopy


class Repository:
    """Indexed player store preserving insertion order only for snapshots."""

    def __init__(self):
        self._players = {}

    def add(self, player):
        """Insert a player, returning false for an existing identifier."""
        if player.name in self._players:
            return False
        self._players[player.name] = player
        return True

    def get(self, name):
        """Look up a canonical player name without raising on absence."""
        return self._players.get(name)

    def remove(self, name):
        """Delete a player and report whether the key existed."""
        if name not in self._players:
            return False
        del self._players[name]
        return True

    def count(self):
        """Return the number of live registered profiles."""
        return len(self._players)

    def all_players(self):
        """Expose every player for deterministic search and aggregation."""
        return list(self._players.values())

    def copy_state(self):
        """Deep-copy the registry so journal entries stay immutable."""
        return deepcopy(self._players)

    def restore(self, snapshot):
        """Replace live state with a previously journaled deep copy."""
        self._players = deepcopy(snapshot)
