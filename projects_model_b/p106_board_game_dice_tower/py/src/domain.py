"""Domain entities and deterministic dice derivation."""

MAX_DICE = 6
MAX_SIDES = 12
MAX_SEED = 9999
PERFECT = "perfect"
ACTIVE = "active"


class Config:
    """Immutable tower configuration created by INIT."""

    def __init__(self, tower, dice, sides, seed):
        self.tower = tower
        self.dice = dice
        self.sides = sides
        self.seed = seed

    def signature(self):
        return "%s:%d:%d:%d" % (self.tower, self.dice, self.sides, self.seed)


class Roll:
    """A recorded set of dice plus derived aggregate values."""

    def __init__(self, roll_id, player, player_id, values, sides):
        self.roll_id = roll_id
        self.player = player
        self.player_id = player_id
        self.values = list(values)
        self.total = sum(self.values)
        self.best = max(self.values)
        self.perfect = all(value == sides for value in self.values)

    def csv(self):
        return ",".join(str(value) for value in self.values)


def derive_die(config, sequence, player_id, die_index):
    """Derive one die face from stable integer inputs (no RNG)."""
    raw = config.seed * 131 + sequence * 97 + player_id * 53
    raw += die_index * 29 + len(config.tower) * 17 + config.sides * 7
    return raw % config.sides + 1


def build_roll(config, roll_id, player, player_id, sequence):
    """Build a complete roll from the active configuration."""
    values = []
    index = 0
    while index < config.dice:
        values.append(derive_die(config, sequence, player_id, index))
        index += 1
    return Roll(roll_id, player, player_id, values, config.sides)


def is_perfect(roll):
    return roll.perfect


def valid_face(face, sides):
    return 1 <= face <= sides
