"""Indexed fighter repository with aggregate counters and snapshots."""
from domain import Player


class Registry:
    """Owns the current fighters and the monotonically advancing arena tick."""

    def __init__(self):
        self.players = {}
        self.tick = 0

    def reset(self):
        self.players = {}
        self.tick = 0

    def add(self, player):
        if player.pid in self.players:
            return "DUP_ID"
        self.players[player.pid] = player
        return None

    def find(self, pid):
        return self.players.get(pid)

    def count(self):
        return len(self.players)

    def alive_count(self):
        total = 0
        for player in self.players.values():
            if player.alive():
                total += 1
        return total

    def total_kos(self):
        total = 0
        for player in self.players.values():
            total += player.kos
        return total

    def ordered(self):
        return sorted(self.players.values(), key=lambda player: player.pid)

    def snapshot(self):
        """Capture a detached copy of every mutable field plus the tick."""
        return {"tick": self.tick,
                "players": {pid: player.copy()
                            for pid, player in self.players.items()}}

    def restore(self, snapshot):
        self.tick = snapshot["tick"]
        self.players = {pid: player.copy()
                        for pid, player in snapshot["players"].items()}
