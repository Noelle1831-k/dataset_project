"""Core entity containers, scoring and the mutable game store."""

FIELDS = ("coins", "wood", "stone", "vp")
ACTIONS = ("BUILD", "TRADE", "RECRUIT", "EXPAND")


def score_of(player):
    """Integer score of one player; never negative for valid states."""
    return player.vp * 100 + player.coins * 2 + player.wood * 5 + player.stone * 6


class Player:
    """A single coached board game participant."""

    def __init__(self, pid):
        self.pid = pid
        self.coins = 10
        self.wood = 2
        self.stone = 2
        self.vp = 0

    def get_field(self, field):
        if field == "coins":
            return self.coins
        if field == "wood":
            return self.wood
        if field == "stone":
            return self.stone
        if field == "vp":
            return self.vp
        return score_of(self) if field == "score" else None

    def set_field(self, field, value):
        if field == "coins":
            self.coins = value
        elif field == "wood":
            self.wood = value
        elif field == "stone":
            self.stone = value
        elif field == "vp":
            self.vp = value

    def snapshot(self):
        """Plain dict copy used by the undo stack."""
        return {
            "pid": self.pid,
            "coins": self.coins,
            "wood": self.wood,
            "stone": self.stone,
            "vp": self.vp,
        }

    def restore(self, snap):
        self.coins = snap["coins"]
        self.wood = snap["wood"]
        self.stone = snap["stone"]
        self.vp = snap["vp"]


class Game:
    """Whole match state: players, counters and the mutation history."""

    def __init__(self):
        self.ready = False
        self.players = []
        self.history = []
        self.moves = 0
        self.undos = 0
        self.sets = 0
        self.action_counts = {name: 0 for name in ACTIONS}

    def begin(self, count):
        """Reset the store and materialize the players P1..Pcount."""
        self.__init__()
        for number in range(1, count + 1):
            self.players.append(Player("P" + str(number)))
        self.ready = True

    def find(self, pid):
        for player in self.players:
            if player.pid == pid:
                return player
        return None

    def record(self, entry):
        """Push a JSON-like undo entry, trimming very deep stacks."""
        self.history.append(entry)
        if len(self.history) > 400:
            self.history = self.history[-400:]

    def player_count(self):
        return len(self.players)
