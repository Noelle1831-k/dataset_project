"""Indexed player repository with per-game membership and counters."""

from domain import Player


class Registry:
    """Primary store: id map plus a game -> id index."""

    def __init__(self):
        self.players = {}
        self.games = {}
        self.counters = {"registered": 0, "removed": 0, "updates": 0, "rollbacks": 0}

    def add(self, player):
        """Insert a brand-new player; refuse duplicate ids."""
        if player.pid in self.players:
            return False
        self.players[player.pid] = player
        self.games.setdefault(player.game, []).append(player.pid)
        self.counters["registered"] += 1
        return True

    def get(self, pid):
        """Lookup returning None when the id is absent."""
        return self.players.get(pid)

    def remove(self, pid):
        """Detach a player and drop empty game buckets."""
        player = self.players.pop(pid, None)
        if player is None:
            return None
        bucket = self.games.get(player.game, [])
        if pid in bucket:
            bucket.remove(pid)
        if not bucket:
            self.games.pop(player.game, None)
        self.counters["removed"] += 1
        return player

    def restore(self, pid, name, game, score, plays):
        """Re-attach an entity captured by the journal, counters untouched."""
        player = Player(pid, name, game)
        player.score = score
        player.plays = plays
        self.players[pid] = player
        self.games.setdefault(game, []).append(pid)
        self.counters["rollbacks"] += 1
        return player

    def game_players(self, game):
        """Dense list of players currently registered for one game."""
        bucket = self.games.get(game, [])
        return [self.players[pid] for pid in bucket if pid in self.players]

    def total(self):
        """Number of live players across every game."""
        return len(self.players)

    def has_game(self, game):
        """True when at least one live player belongs to the game."""
        return bool(self.games.get(game))
