"""Colony entities, immutable catalogs and invariant helpers."""

BASE_CAPACITY = 10
MAX_LEVEL = 5

PLANETS = {
    "mars": {"credits": 1000, "alloy": 300, "food": 220, "research": 0,
             "pop": 10, "morale": 5500},
    "europa": {"credits": 900, "alloy": 240, "food": 200, "research": 10,
               "pop": 9, "morale": 6000},
    "terra": {"credits": 850, "alloy": 220, "food": 260, "research": 0,
              "pop": 10, "morale": 5000},
}

BUILD_SPECS = {
    "hab": {"credits": 120, "alloy": 40},
    "lab": {"credits": 180, "alloy": 30},
    "extractor": {"credits": 150, "alloy": 60},
    "solar": {"credits": 140, "alloy": 20},
}


class GameError(Exception):
    """A recoverable domain error rendered on a single ERR line."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


class Structure:
    """A constructed facility with a stable numeric identifier."""

    def __init__(self, ident, kind, level=1):
        self.id = ident
        self.kind = kind
        self.level = level

    def label(self):
        return "S%d" % self.id


def structure_output(kind, level, planet):
    """Return the facility's one-number tick contribution."""
    if kind == "hab":
        return 8 * level
    if kind == "lab":
        return level + 2 + (1 if planet == "europa" else 0)
    if kind == "extractor":
        return 2 * level + 3 + (1 if planet == "mars" else 0)
    return level + 4


class ColonyState:
    """Mutable scalar state; the registry owns the structure collection."""

    def __init__(self, name, planet):
        start = PLANETS[planet]
        self.name = name
        self.planet = planet
        self.credits = start["credits"]
        self.alloy = start["alloy"]
        self.food = start["food"]
        self.research = start["research"]
        self.pop = start["pop"]
        self.morale = start["morale"]
        self.turn = 0
        self.built = 0
        self.upgraded = 0
        self.rollbacks = 0
        self.alerts = 0
        self.shortages = 0
        self.overcrowded = 0

    def snapshot(self):
        """Serialize every scalar needed for a faithful rewind."""
        return {
            "credits": self.credits, "alloy": self.alloy, "food": self.food,
            "research": self.research, "pop": self.pop, "morale": self.morale,
            "turn": self.turn, "built": self.built, "upgraded": self.upgraded,
            "rollbacks": self.rollbacks, "alerts": self.alerts,
            "shortages": self.shortages, "overcrowded": self.overcrowded,
        }

    def restore(self, snap):
        """Copy a snapshot produced by snapshot()."""
        for key, value in snap.items():
            setattr(self, key, value)
