"""Domain tables, kingdom state and invariant helpers for Kingdom Conquest."""

from dataclasses import dataclass, field

WORLD = (
    (1, "Greenfields", 40, 25, 120),
    (2, "Riverwatch", 70, 40, 200),
    (3, "Iron_Hills", 110, 60, 320),
    (4, "Sun_Coast", 150, 85, 450),
    (5, "Frost_Pass", 200, 110, 600),
    (6, "Ember_Plain", 260, 140, 800),
    (7, "Crownlands", 340, 190, 1100),
    (8, "Ashen_Throne", 430, 250, 1500),
)

BUILDING_COSTS = {
    "farm": (20, 40, 0),
    "market": (30, 60, 0),
    "lumber": (50, 20, 0),
    "barracks": (50, 70, 0),
}
UNIT_COSTS = {"infantry": (15, 10), "archer": (25, 15), "cavalry": (40, 25)}
UNIT_POWER = {"infantry": 3, "archer": 5, "cavalry": 8}
BUILDING_FIELD = {"farm": "farm", "market": "market", "lumber": "lumber", "barracks": "barracks"}
UNIT_FIELD = {"infantry": "inf", "archer": "arc", "cavalry": "cav"}
DEVELOP_KINDS = ("farm", "market", "lumber", "barracks", "infantry", "archer", "cavalry")
SORT_KEYS = ("def", "income", "loot", "id")
RESOURCE_MAX = 1_000_000


@dataclass
class State:
    """Mutable kingdom state; every numeric field is a non-negative integer."""

    inited: bool = False
    turn: int = 0
    gold: int = 0
    food: int = 0
    wood: int = 0
    pop: int = 0
    land: int = 0
    owned: list = field(default_factory=list)
    farm: int = 0
    market: int = 0
    lumber: int = 0
    barracks: int = 0
    inf: int = 0
    arc: int = 0
    cav: int = 0
    wins: int = 0
    losses: int = 0
    marches: int = 0
    develops: int = 0
    steps: int = 0
    undos: int = 0

    def clone(self):
        """Return an independent copy used by journal snapshots."""
        copy = State(
            self.inited, self.turn, self.gold, self.food, self.wood, self.pop,
            self.land, list(self.owned), self.farm, self.market, self.lumber,
            self.barracks, self.inf, self.arc, self.cav, self.wins, self.losses,
            self.marches, self.develops, self.steps, self.undos,
        )
        return copy


def new_state(gold=600, food=400, wood=300, pop=120, land=6):
    """Build a fresh initialized kingdom with the canonical starting economy."""
    return State(True, 1, gold, food, wood, pop, land)


def troop_total(state):
    return state.inf + state.arc + state.cav


def army_capacity(state):
    return 50 + state.land * 10 + state.barracks * 20


def province(tid):
    """Return the immutable world row for a province id, or None."""
    for row in WORLD:
        if row[0] == tid:
            return row
    return None


def is_owned(state, tid):
    return tid in state.owned


def score(state):
    return (
        state.gold + state.food + state.wood + 2 * state.pop + 25 * state.land
        + 4 * troop_total(state) + 250 * len(state.owned)
        + 20 * state.farm + 25 * state.market + 15 * state.lumber
        + 40 * state.barracks
    )


def owned_count(state):
    return len(state.owned)


def invariant(state):
    """Check the non-negative-resource contract after every mutation."""
    values = (state.gold, state.food, state.wood, state.pop, state.land,
              state.farm, state.market, state.lumber, state.barracks,
              state.inf, state.arc, state.cav)
    return all(v >= 0 for v in values)
