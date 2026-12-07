"""Indexed arena roster with lookup and aggregate counter helpers."""

from domain import ALIVE, DOWN, clone_roster, clone_player


class Registry:
    """The sole mutable roster; journal restores replace the whole dictionary."""

    def __init__(self):
        self.players = {}
        self._name_index = {}

    def contains_id(self, pid):
        """Whether the primary key already exists."""
        return pid in self.players

    def contains_name(self, name):
        """Case-sensitive duplicate-name guard."""
        return name in self._name_index

    def get(self, pid):
        """Return a live entity or None without creating placeholder records."""
        return self.players.get(pid)

    def add(self, player):
        """Insert a validated entity and update both indexes."""
        self.players[player.id] = player
        self._name_index[player.name] = player.id

    def count(self):
        """Current roster size."""
        return len(self.players)

    def all_players(self):
        """Roster view in stable id order for aggregate calculations."""
        return [self.players[pid] for pid in sorted(self.players)]

    def alive_count(self):
        """Count combatants whose status is alive."""
        total = 0
        for player in self.players.values():
            if player.status == ALIVE:
                total += 1
        return total

    def down_count(self):
        """Count combatants eliminated in the current timeline."""
        total = 0
        for player in self.players.values():
            if player.status == DOWN:
                total += 1
        return total

    def total_score(self):
        """Sum every score with integer arithmetic."""
        total = 0
        for player in self.players.values():
            total += player.score
        return total

    def team_count(self, team):
        """Count members of one controlled team token."""
        total = 0
        for player in self.players.values():
            if player.team == team:
                total += 1
        return total

    def snapshot(self):
        """Create an independent copy suitable for a journal frame."""
        return clone_roster(self.players)

    def restore(self, roster):
        """Replace the roster from a previously captured frame."""
        self.players = clone_roster(roster)
        self._name_index = {}
        for pid, player in self.players.items():
            self._name_index[clone_player(player).name] = pid
