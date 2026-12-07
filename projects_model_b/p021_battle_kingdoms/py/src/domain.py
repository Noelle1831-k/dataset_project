"""Kingdom entities, policy constants and integer scoring rules."""
from dataclasses import dataclass, replace

STATUS_ACTIVE = "ACTIVE"
STATUS_FALLEN = "FALLEN"
RESOURCE_CAP = 999999
BUILD_CAP = 200
UNIT_CAP = 5000

KINDS = ("FARM", "MINE", "BARRACKS", "WALL")
UNITS = ("SPEAR", "ARCHER", "KNIGHT")
TERRAINS = ("PLAIN", "FOREST", "HILL", "FORTRESS")

# gold / wood / stone price of one building
BUILD_COST = {
    "FARM": (50, 30, 0),
    "MINE": (80, 50, 20),
    "BARRACKS": (120, 80, 40),
    "WALL": (100, 40, 90),
}
# gold / wood / stone price of one trained unit
UNIT_COST = {
    "SPEAR": (20, 10, 0),
    "ARCHER": (35, 25, 0),
    "KNIGHT": (60, 20, 15),
}
BUILD_WEIGHT = {"FARM": 10, "MINE": 15, "BARRACKS": 20, "WALL": 25}
UNIT_POWER = {"SPEAR": 12, "ARCHER": 18, "KNIGHT": 30}
# attacker / defender multiplier in basis points per terrain
TERRAIN_BP = {
    "PLAIN": (11000, 9000),
    "FOREST": (9000, 11000),
    "HILL": (8500, 12000),
    "FORTRESS": (7500, 13000),
}
BUILD_FIELD = {
    "FARM": "farms",
    "MINE": "mines",
    "BARRACKS": "barracks",
    "WALL": "walls",
}
UNIT_FIELD = {"SPEAR": "spear", "ARCHER": "archer", "KNIGHT": "knight"}


@dataclass
class Kingdom:
    """One player kingdom and all of its integer-tracked assets."""

    name: str
    gold: int
    wood: int
    stone: int
    farms: int = 0
    mines: int = 0
    barracks: int = 0
    walls: int = 0
    spear: int = 0
    archer: int = 0
    knight: int = 0
    raids_won: int = 0
    raids_lost: int = 0
    status: str = STATUS_ACTIVE

    def total_troops(self):
        """Return the summed size of the standing army."""
        return self.spear + self.archer + self.knight

    def power(self):
        """Return the integer prestige score used for rankings."""
        buildings = sum(BUILD_WEIGHT[k] * getattr(self, BUILD_FIELD[k]) for k in KINDS)
        army = self.spear * 12 + self.archer * 18 + self.knight * 30
        treasury = self.gold // 100 + self.wood // 100 + self.stone // 100
        return buildings + army + treasury

    def attack_power(self):
        """Return the raw offensive strength before terrain modifiers."""
        return 12 * self.spear + 18 * self.archer + 30 * self.knight + 20 * self.barracks

    def defense_power(self):
        """Return the raw defensive strength before terrain modifiers."""
        return 10 * self.spear + 24 * self.archer + 34 * self.knight + 25 * self.walls + 15 * self.barracks

    def clone(self):
        """Return an independent copy suitable for journal snapshots."""
        return replace(self)

    def apply_losses(self, basis_points):
        """Attrit every unit type by a basis-point rate using floor division."""
        self.spear -= self.spear * basis_points // 10000
        self.archer -= self.archer * basis_points // 10000
        self.knight -= self.knight * basis_points // 10000

    def invariants_hold(self):
        """Verify that no counter escaped its documented range."""
        if self.status not in (STATUS_ACTIVE, STATUS_FALLEN):
            return False
        if min(self.gold, self.wood, self.stone) < 0:
            return False
        if max(self.gold, self.wood, self.stone) > RESOURCE_CAP:
            return False
        for kind in KINDS:
            if getattr(self, BUILD_FIELD[kind]) > BUILD_CAP:
                return False
        for unit in UNITS:
            if getattr(self, UNIT_FIELD[unit]) > UNIT_CAP:
                return False
        return True


def make_kingdom(name, gold, wood, stone):
    """Build a fresh ACTIVE kingdom from validated scalar inputs."""
    return Kingdom(name=name, gold=gold, wood=wood, stone=stone)


def build_price(kind, count):
    """Return the total three-resource bill for a construction order."""
    unit = BUILD_COST[kind]
    return (unit[0] * count, unit[1] * count, unit[2] * count)


def recruit_price(unit, count):
    """Return the total three-resource bill for a training order."""
    price = UNIT_COST[unit]
    return (price[0] * count, price[1] * count, price[2] * count)


def scaled_strength(base, basis_points):
    """Scale a raw strength by a terrain multiplier in basis points."""
    return base * basis_points // 10000
