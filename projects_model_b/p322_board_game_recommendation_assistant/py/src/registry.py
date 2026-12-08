"""Indexed in-memory repository for catalog entities."""
from domain import DomainError, Game


class GameRegistry:
    """Small repository with an ID index and catalog counters."""

    def __init__(self):
        self._games = {}

    @property
    def total(self):
        return len(self._games)

    def contains(self, game_id):
        return game_id in self._games

    def add(self, game):
        if game.id in self._games:
            raise DomainError("EXISTS", game.id)
        self._games[game.id] = game

    def get(self, game_id):
        game = self._games.get(game_id)
        if game is None:
            raise DomainError("NOT_FOUND", game_id)
        return game

    def replace(self, game):
        if game.id not in self._games:
            raise DomainError("NOT_FOUND", game.id)
        self._games[game.id] = game

    def remove(self, game_id):
        game = self.get(game_id)
        del self._games[game_id]
        return game

    def all_games(self):
        return [self._games[key] for key in sorted(self._games)]

    def restore(self, games):
        self._games = {game.id: game for game in games}

    def theme_count(self):
        seen = set()
        for game in self._games.values():
            seen.update(game.themes)
        return len(seen)

    def max_complexity(self):
        if not self._games:
            return 0
        return max(game.complexity for game in self._games.values())
