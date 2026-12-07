"""Indexed in-memory player repository with aggregate helpers."""
from domain import clone_player


class Registry:
    """Insertion-ordered player map with an explicit ID index."""

    def __init__(self):
        self._players = []
        self._index = {}

    def clear(self):
        """Remove every player while keeping the repository usable."""
        self._players = []
        self._index = {}

    def count(self):
        """Return the current roster size."""
        return len(self._players)

    def get(self, player_id):
        """Look up a live player record by ID, or None when absent."""
        return self._index.get(player_id)

    def add(self, player):
        """Append a player; the caller has already enforced unique IDs."""
        self._index[player["id"]] = player
        self._players.append(player)
        return True

    def remove(self, player_id):
        """Delete a player by ID and return the removed record."""
        player = self._index.pop(player_id, None)
        if player is not None:
            self._players.remove(player)
        return player

    def all_players(self):
        """Expose the insertion-ordered live records for read-only scans."""
        return list(self._players)

    def snapshot_players(self):
        """Deep-copy records for a journal snapshot."""
        return [clone_player(player) for player in self._players]

    def restore(self, players):
        """Replace the roster from a previously captured snapshot."""
        self.clear()
        for player in players:
            self.add(clone_player(player))

    def total_skill(self):
        """Accumulate live skill ratings for coarse repository statistics."""
        total = 0
        for player in self._players:
            total += player["skill"]
        return total

    def role_counts(self):
        """Count players per role using a plain dictionary accumulator."""
        counts = {}
        for player in self._players:
            role = player["role"]
            counts[role] = counts.get(role, 0) + 1
        return counts
