"""Entity catalogs and the mutable empire state container."""

PLANETS = [
    (1, "Terra", 5, 20, 40),
    (2, "Mars", 8, 35, 60),
    (3, "Kepler", 14, 55, 90),
    (4, "Nova", 21, 80, 130),
    (5, "Orion", 30, 120, 200),
    (6, "Void", 42, 180, 300),
]

SHIP_CLASSES = [
    ("SCOUT", 100, 20, 8),
    ("CRUISER", 250, 45, 20),
    ("HAULER", 180, 60, 5),
    ("DREADNOUGHT", 600, 120, 55),
]

TECHS = [
    ("PROPULSION", 60, 2),
    ("WEAPONS", 90, 3),
    ("SHIELDS", 75, 15),
]

MAX_SHIP_ID = 100000


class Game:
    """Whole simulation state plus the undo stack of the empire."""

    def __init__(self):
        self.ready = False
        self.credits = 0
        self.fuel = 0
        self.tick = 0
        self.ships = {}
        self.colonies = {}
        self.tech = {1: 0, 2: 0, 3: 0}
        self.past = []


def reset(game, credits, fuel):
    """Clear every entity and install a fresh INIT state."""
    game.ready = True
    game.credits = credits
    game.fuel = fuel
    game.tick = 0
    game.ships = {}
    game.colonies = {}
    game.tech = {1: 0, 2: 0, 3: 0}
    game.past = []


def planet(pid):
    """Catalog tuple for a planet id, or None."""
    for row in PLANETS:
        if row[0] == pid:
            return row
    return None


def ship_class(index):
    """Catalog tuple for a ship class index, or None."""
    if index < 0 or index >= len(SHIP_CLASSES):
        return None
    return SHIP_CLASSES[index]


def tech_level(game, tid):
    """Current researched level of a tech id."""
    if tid in game.tech:
        return game.tech[tid]
    return 0


def power(game, ship):
    """Derived attack power: base + weapons + propulsion bonuses."""
    row = ship_class(ship["cls"])
    base = row[3]
    return base + tech_level(game, 2) * TECHS[1][2] + tech_level(game, 1) * TECHS[0][2]


def hull_max(game, ship):
    """Derived hull ceiling including retroactive shield research."""
    row = ship_class(ship["cls"])
    return row[2] + tech_level(game, 3) * TECHS[2][2]


def income(game):
    """Per-tick credit income from every established colony."""
    total = 0
    for pid, colony in game.colonies.items():
        row = planet(pid)
        total += row[4] * colony["pop"] // 100
    return total


def total_pop(game):
    """Sum of population across all colonies."""
    total = 0
    for colony in game.colonies.values():
        total += colony["pop"]
    return total


def total_power(game):
    """Sum of derived power across all living ships."""
    total = 0
    for ship in game.ships.values():
        total += power(game, ship)
    return total


def snapshot(game):
    """Deep plain-data copy used by the undo stack."""
    ships = {}
    for sid, ship in game.ships.items():
        ships[sid] = {"id": ship["id"], "cls": ship["cls"], "hull": ship["hull"]}
    colonies = {}
    for pid, colony in game.colonies.items():
        colonies[pid] = {"pid": colony["pid"], "sid": colony["sid"], "pop": colony["pop"]}
    return {
        "credits": game.credits,
        "fuel": game.fuel,
        "tick": game.tick,
        "ships": ships,
        "colonies": colonies,
        "tech": dict(game.tech),
    }


def restore(game, snap):
    """Install a snapshot produced by snapshot()."""
    game.credits = snap["credits"]
    game.fuel = snap["fuel"]
    game.tick = snap["tick"]
    game.ships = snap["ships"]
    game.colonies = snap["colonies"]
    game.tech = snap["tech"]
