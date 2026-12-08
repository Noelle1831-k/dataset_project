"""Indexed player repository and aggregate access helpers."""

from domain import clone_player


class Registry:
    """Map-backed player store with deterministic insertion-preserving snapshots."""

    def __init__(self):
        self.players = {}

    def add(self, player):
        """Insert a player, returning False when the identifier is taken."""
        if player.pid in self.players:
            return False
        self.players[player.pid] = player
        return True

    def get(self, pid):
        """Look up a player or return None."""
        return self.players.get(pid)

    def remove(self, pid):
        """Delete a known player, returning the removed entity."""
        return self.players.pop(pid, None)

    def all_players(self):
        """Return players in stable registration order."""
        return list(self.players.values())

    def count(self):
        """Number of currently registered players."""
        return len(self.players)

    def snapshot(self):
        """Capture a deep copy suitable for journal replay."""
        return {pid: clone_player(player) for pid, player in self.players.items()}

    def restore(self, snapshot):
        """Replace live state with an independent copy of a snapshot."""
        self.players = {pid: clone_player(player) for pid, player in snapshot.items()}

    def totals(self):
        """Aggregate the three tracked counters over the registry."""
        goals = sum(player.goals for player in self.players.values())
        assists = sum(player.assists for player in self.players.values())
        saves = sum(player.saves for player in self.players.values())
        return goals, assists, saves
