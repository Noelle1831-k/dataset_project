"""Core player container, indexing, snapshots and state restoration."""


def clone_player(player):
    """Copy the mutable fields so history snapshots are independent."""
    return {
        "id": player["id"],
        "name": player["name"],
        "goals": player["goals"],
        "assists": player["assists"],
        "saves": player["saves"],
    }


class Store:
    """A player roster indexed by integer id and ordered by id when scanned."""

    def __init__(self):
        self.players = {}

    def reset(self):
        self.players = {}

    def has(self, player_id):
        return player_id in self.players

    def get(self, player_id):
        return self.players.get(player_id)

    def add(self, player_id, name, goals, assists, saves):
        self.players[player_id] = {
            "id": player_id,
            "name": name,
            "goals": goals,
            "assists": assists,
            "saves": saves,
        }

    def update(self, player_id, goals, assists, saves):
        player = self.players[player_id]
        player["goals"] = goals
        player["assists"] = assists
        player["saves"] = saves

    def remove(self, player_id):
        del self.players[player_id]

    def all_players(self):
        """Return a deterministic ascending-id list of the current records."""
        return [self.players[key] for key in sorted(self.players)]

    def count(self):
        return len(self.players)

    def snapshot(self):
        return [clone_player(player) for player in self.all_players()]

    def restore(self, snapshot):
        self.players = {}
        for saved in snapshot:
            self.players[saved["id"]] = clone_player(saved)
