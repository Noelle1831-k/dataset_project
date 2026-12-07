"""Indexed player repository and aggregate counters."""


class Registry:
    """Dictionary-backed combatant store keyed by player id."""

    def __init__(self):
        self.players = {}

    def clear(self):
        self.players = {}

    def add(self, player):
        self.players[player.id] = player

    def get(self, pid):
        return self.players.get(pid)

    def remove(self, pid):
        if pid in self.players:
            del self.players[pid]
            return True
        return False

    def replace(self, players):
        self.players = {player.id: player for player in players}

    def all_sorted(self):
        return [self.players[key] for key in sorted(self.players)]

    def count(self):
        return len(self.players)

    def alive(self):
        return [player for player in self.players.values() if player.hp > 0]

    def dead_count(self):
        return len([player for player in self.players.values() if player.hp <= 0])

    def total_kills(self):
        total = 0
        for player in self.players.values():
            total += player.kills
        return total
