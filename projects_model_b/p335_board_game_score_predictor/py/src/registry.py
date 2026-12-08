"""Indexed player repository and per-game score ledger."""

from domain import build_player


class Registry:
    """Owns profile indexes and observed-score aggregates."""

    def __init__(self):
        self.players = {}
        self.score_ledger = {}

    def count(self):
        """Return total registered profiles."""
        return len(self.players)

    def has(self, player_id):
        """Report whether a profile handle is already registered."""
        return player_id in self.players

    def find(self, player_id):
        """Look up a profile or return None."""
        return self.players.get(player_id)

    def add(self, player_id, game_code, skill_bp, strategy):
        """Insert a new profile and initialize its game score bucket."""
        if player_id in self.players:
            return None
        player = build_player(player_id, game_code, skill_bp, strategy)
        self.players[player_id] = player
        self.score_ledger.setdefault(game_code, [])
        return player

    def remove(self, player_id):
        """Remove a profile; callers guarantee rollback ordering."""
        player = self.players.pop(player_id, None)
        if player is None:
            return False
        if player.matches == 0 and not self.score_ledger.get(player.game_code):
            self.score_ledger.pop(player.game_code, None)
        return True

    def players_for_game(self, game_code):
        """Return matching profiles in deterministic handle order."""
        selected = []
        for player_id in sorted(self.players):
            player = self.players[player_id]
            if player.game_code == game_code:
                selected.append(player)
        return selected

    def append_score(self, game_code, score):
        """Append one observation to the game's metric stream."""
        self.score_ledger.setdefault(game_code, []).append(score)

    def pop_score(self, game_code):
        """Remove the newest observation for an exact undo replay."""
        bucket = self.score_ledger.get(game_code)
        if not bucket:
            return None
        return bucket.pop()

    def scores_for(self, game_code):
        """Expose a copy of observed scores for safe statistical use."""
        return list(self.score_ledger.get(game_code, []))
