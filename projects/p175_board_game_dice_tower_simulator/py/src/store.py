"""Core entity containers and lookup/indexing for the dice tower game."""

MAX_TIERS = 8
MAX_PLAYERS = 64
LCG_MOD = 2147483648
LCG_MULT = 1103515245
LCG_INC = 12345


class Player:
    """A board game participant with tokens, score and roll counters."""

    def __init__(self, pid, name):
        self.pid = pid
        self.name = name
        self.tokens = 0
        self.score = 0
        self.rolls = 0

    def clone(self):
        copy = Player(self.pid, self.name)
        copy.tokens = self.tokens
        copy.score = self.score
        copy.rolls = self.rolls
        return copy


class RollRecord:
    """A single resolved roll through the tower."""

    def __init__(self, pid, d1, d2, gain):
        self.pid = pid
        self.d1 = d1
        self.d2 = d2
        self.gain = gain

    def clone(self):
        return RollRecord(self.pid, self.d1, self.d2, self.gain)


class Game:
    """Whole mutable game state: seed, tiers, players, roll log."""

    def __init__(self, seed):
        self.seed = seed
        self.tiers = []
        self.players = []
        self.rolls = []
        self.index = {}

    def has_player(self, pid):
        return pid in self.index

    def get_player(self, pid):
        return self.index.get(pid)

    def add_player(self, pid, name):
        player = Player(pid, name)
        self.players.append(player)
        self.index[pid] = player
        return player

    def add_tier(self, value):
        self.tiers.append(value)
        return len(self.tiers)

    def tier_sum(self):
        total = 0
        for value in self.tiers:
            total += value
        return total

    def capacity_ok(self):
        return len(self.players) < MAX_PLAYERS

    def record_roll(self, record):
        self.rolls.append(record)
        return len(self.rolls)

    def next_die(self):
        """Advance the LCG and return a face in 1..6."""
        self.seed = (self.seed * LCG_MULT + LCG_INC) % LCG_MOD
        return 1 + (self.seed % 6)

    def snapshot(self):
        """Deep-copy the state so it can be replayed by UNDO."""
        state = Game(self.seed)
        for tier in self.tiers:
            state.tiers.append(tier)
        for player in self.players:
            copy = player.clone()
            state.players.append(copy)
            state.index[copy.pid] = copy
        for record in self.rolls:
            state.rolls.append(record.clone())
        return state

    def restore(self, state):
        """Copy a snapshot's contents back into this instance."""
        self.seed = state.seed
        self.tiers = [value for value in state.tiers]
        self.players = []
        self.index = {}
        for player in state.players:
            copy = player.clone()
            self.players.append(copy)
            self.index[copy.pid] = copy
        self.rolls = [record.clone() for record in state.rolls]
