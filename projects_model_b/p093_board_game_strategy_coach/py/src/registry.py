"""Indexed player repository with aggregate resource accounting."""

from domain import CAPACITY


class Registry:
    """Ordered dictionary-backed store for the twelve player slots."""

    def __init__(self):
        self.players = {}

    def clear(self):
        """Discard every indexed player."""
        self.players.clear()

    def get(self, ident):
        """Return a player or None."""
        return self.players.get(ident)

    def add(self, player):
        """Insert a new player, respecting identity and capacity."""
        if player.ident in self.players or len(self.players) >= CAPACITY:
            return False
        self.players[player.ident] = player
        return True

    def put(self, player):
        """Insert or replace a player during state restoration."""
        self.players[player.ident] = player

    def remove(self, ident):
        """Delete an existing player and report success."""
        if ident not in self.players:
            return False
        del self.players[ident]
        return True

    def values(self):
        """Return insertion-ordered player entities."""
        return list(self.players.values())

    def total_resources(self):
        """Sum the resources held by all indexed players."""
        total = 0
        for player in self.players.values():
            total += player.res
        return total

    def count(self):
        """Return the number of indexed players."""
        return len(self.players)
