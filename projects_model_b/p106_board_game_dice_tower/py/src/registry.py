"""Indexed repository for tower configuration, players, and rolls."""


class Registry:
    """Repository with ordered ids and stable player indices."""

    def __init__(self):
        self.config = None
        self.rolls = {}
        self.ordered = []
        self.players = {}
        self.next_player = 1
        self.total_sum = 0

    def reset(self, config):
        """Replace all state with a fresh INIT configuration."""
        self.config = config
        self.rolls = {}
        self.ordered = []
        self.players = {}
        self.next_player = 1
        self.total_sum = 0

    def initialized(self):
        return self.config is not None

    def player_id(self, name):
        """Return a stable player id, allocating one on first sight."""
        if name not in self.players:
            self.players[name] = self.next_player
            self.next_player += 1
        return self.players[name]

    def add(self, roll):
        self.rolls[roll.roll_id] = roll
        self.ordered.append(roll.roll_id)
        self.total_sum += roll.total

    def get(self, roll_id):
        return self.rolls.get(roll_id)

    def active_count(self):
        return len(self.ordered)

    def all_rolls(self):
        return [self.rolls[rid] for rid in self.ordered]

    def restore(self, ordered, players, next_player, sequence, next_roll):
        """Restore an ordered repository view captured by the journal."""
        self.ordered = list(ordered)
        self.rolls = {rid: self.rolls[rid] for rid in self.ordered}
        self.players = dict(players)
        self.next_player = next_player
        self.total_sum = sum(self.rolls[rid].total for rid in self.ordered)
        return sequence, next_roll
