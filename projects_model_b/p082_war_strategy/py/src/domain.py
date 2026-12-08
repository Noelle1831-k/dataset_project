"""Territory entities, terrain constants, and domain invariants."""

from lexer import ProtocolError, BAD_ARG, optional_int, text_arg

# Terrain table: defensive basis points and per-recruit gold cost.
TERRAINS = {
    "plains": {"def_bp": 10000, "train_cost": 5},
    "hills": {"def_bp": 12500, "train_cost": 7},
    "forest": {"def_bp": 11500, "train_cost": 6},
    "coast": {"def_bp": 10500, "train_cost": 6},
}

REGISTER_KEYS = {
    "id", "owner", "terrain", "income", "troops", "defense", "fort",
    "develop", "gold",
}
MAX_GOLD = 100000000


class Territory:
    """A mutable province record with scalar resource fields."""

    __slots__ = ("tid", "owner", "terrain", "income", "troops", "defense",
                 "fort", "develop", "gold")

    def __init__(self, tid, owner, terrain, income, troops, defense, fort,
                 develop, gold):
        self.tid = tid
        self.owner = owner
        self.terrain = terrain
        self.income = income
        self.troops = troops
        self.defense = defense
        self.fort = fort
        self.develop = develop
        self.gold = gold

    def clone(self):
        """Return an independent copy suitable for a rollback snapshot."""
        return Territory(self.tid, self.owner, self.terrain, self.income,
                         self.troops, self.defense, self.fort, self.develop,
                         self.gold)


def build_territory(args):
    """Validate REGISTER arguments and construct a normalized Territory."""
    for key in args:
        if key not in REGISTER_KEYS:
            raise ProtocolError(BAD_ARG, "unknown " + key)
    tid = text_arg(args, "id")
    owner = text_arg(args, "owner")
    if "terrain" not in args or args["terrain"] not in TERRAINS:
        raise ProtocolError(BAD_ARG, "terrain")
    terrain = args["terrain"]
    income = optional_int(args, "income", 100, 0, 10000)
    troops = optional_int(args, "troops", 100, 0, 1000000)
    defense = optional_int(args, "defense", 50, 0, 1000000)
    fort = optional_int(args, "fort", 0, 0, 5)
    develop = optional_int(args, "develop", 0, 0, 5)
    gold = optional_int(args, "gold", 1000, 0, MAX_GOLD)
    return Territory(tid, owner, terrain, income, troops, defense, fort,
                     develop, gold)


def defense_bp(terrain):
    """Return the terrain defensive multiplier in basis points."""
    return TERRAINS[terrain]["def_bp"]


def train_cost(terrain):
    """Return the gold cost of training one troop on this terrain."""
    return TERRAINS[terrain]["train_cost"]


def combat_defense(territory):
    """Compute the integer defensive power before terrain scaling."""
    return (territory.defense + territory.troops * 100
            + territory.fort * 2000 + territory.develop * 500)
