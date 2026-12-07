"""Indexed roster repository with inexpensive aggregate helpers."""

from domain import Player


class Registry:
    """A dictionary-backed player index owned by a game state."""

    def __init__(self, store):
        self.store = store

    def add(self, player):
        if player.player_id in self.store:
            return False
        self.store[player.player_id] = player
        return True

    def get(self, player_id):
        return self.store.get(player_id)

    def has(self, player_id):
        return player_id in self.store

    def all(self):
        return list(self.store.values())

    def size(self):
        return len(self.store)

    def total_wage(self):
        total = 0
        for player in self.store.values():
            total += player.wage
        return total

    def clear(self):
        self.store.clear()
