"""Indexed repository of arena combatants and lookup helpers."""

class Registry:
    def __init__(self):
        self.players = []

    def find(self, pid):
        for player in self.players:
            if player.pid == pid:
                return player
        return None

    def add(self, player):
        if self.find(player.pid) is not None:
            return False
        self.players.append(player)
        return True

    def remove(self, pid):
        for index, player in enumerate(self.players):
            if player.pid == pid:
                return self.players.pop(index)
        return None

    def snapshot(self):
        return [player.clone() for player in self.players]

    def restore(self, players):
        self.players = [player.clone() for player in players]

    def active_count(self):
        total = 0
        for player in self.players:
            if player.status == "ACTIVE":
                total += 1
        return total

    def down_count(self):
        return len(self.players) - self.active_count()
