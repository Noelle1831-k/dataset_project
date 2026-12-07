"""Fleet entity containers, class table and armada resource state."""

SECTOR_MIN = 0
SECTOR_MAX = 9
POWER_CAP = 400
MAX_CREDITS = 1000000
MAX_FUEL = 1000000

CLASS_TABLE = {
    "SCOUT": (100, 12, 20, 1),
    "CRUISER": (250, 30, 45, 2),
    "DREAD": (600, 70, 90, 4),
}
CLASS_ORDER = ["SCOUT", "CRUISER", "DREAD"]


def class_spec(cls):
    """Return (cost, power, hull, fuel_rate) for a class, or None."""
    if cls not in CLASS_TABLE:
        return None
    return CLASS_TABLE[cls]


class Ship:
    """A single vessel with mutable combat statistics."""

    def __init__(self, sid, cls, power, hull, sector):
        self.sid = sid
        self.cls = cls
        self.power = power
        self.hull = hull
        self.sector = sector
        self.upgrades = 0

    def score(self):
        return self.power * 10 + self.hull * 3 + self.upgrades * 7

    def as_tuple(self):
        return (self.sid, self.cls, self.power, self.hull, self.sector, self.upgrades)


class Armada:
    """Whole-game state, including resource pools and the fleet index."""

    def __init__(self):
        self.ready = False
        self.credits = 0
        self.fuel = 0
        self.destroyed = 0
        self.ships = {}

    def reset(self, credits, fuel):
        self.ready = True
        self.credits = credits
        self.fuel = fuel
        self.destroyed = 0
        self.ships = {}

    def find(self, sid):
        if sid not in self.ships:
            return None
        return self.ships[sid]

    def add(self, ship):
        self.ships[ship.sid] = ship

    def remove(self, sid):
        if sid in self.ships:
            del self.ships[sid]
            return True
        return False

    def ordered_ids(self):
        return sorted(self.ships.keys())

    def count(self):
        return len(self.ships)

    def snapshot(self):
        body = []
        for sid in self.ordered_ids():
            body.append(self.ships[sid].as_tuple())
        return (self.credits, self.fuel, self.destroyed, body)

    def restore(self, snap):
        self.credits = snap[0]
        self.fuel = snap[1]
        self.destroyed = snap[2]
        self.ships = {}
        self.ready = True
        for row in snap[3]:
            ship = Ship(row[0], row[1], row[2], row[3], row[4])
            ship.upgrades = row[5]
            self.ships[ship.sid] = ship
