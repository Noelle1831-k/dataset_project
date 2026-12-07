"""Indexed player repository with aggregate counters."""
from domain import Player


class Registry:
    """Dictionary-backed roster preserving insertion-independent id order."""

    def __init__(self):
        self._players = {}

    def add(self, player):
        self._players[player.player_id] = player

    def has(self, player_id):
        return player_id in self._players

    def get(self, player_id):
        return self._players.get(player_id)

    def remove(self, player_id):
        return self._players.pop(player_id, None)

    def count(self):
        return len(self._players)

    def players(self):
        return [self._players[key] for key in sorted(self._players)]

    def total(self, metric_name):
        total = 0
        for player in self._players.values():
            total += player.metric(metric_name)
        return total

    def snapshot(self):
        state = {}
        for key, player in self._players.items():
            state[key] = player.copy()
        return state

    def restore(self, state):
        self._players = {}
        for key, player in state.items():
            self._players[key] = player.copy()

    def contains_name(self, name):
        for player in self._players.values():
            if player.name == name:
                return True
        return False
