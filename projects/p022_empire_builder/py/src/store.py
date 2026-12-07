"""Empire entity container, static type tables, and snapshot capture."""

BUILDING_ORDER = ["FARM", "MINE", "LUMBER", "MARKET", "BARRACK"]
UNIT_ORDER = ["SPEAR", "ARCHER", "CAVALRY"]

BUILDING_COST = {
    "FARM": (10, 20),
    "MINE": (15, 30),
    "LUMBER": (10, 15),
    "MARKET": (20, 25),
    "BARRACK": (25, 40),
}

# gold, food, wood produced per tick
BUILDING_YIELD = {
    "FARM": (0, 6, 0),
    "MINE": (4, 0, 0),
    "LUMBER": (0, 0, 5),
    "MARKET": (2, 2, 0),
    "BARRACK": (0, 0, 0),
}

BUILDING_DEFENSE = {
    "FARM": 0,
    "MINE": 1,
    "LUMBER": 0,
    "MARKET": 1,
    "BARRACK": 2,
}

UNIT_COST = {
    "SPEAR": (5, 4),
    "ARCHER": (8, 3),
    "CAVALRY": (12, 6),
}

UNIT_ATTACK = {"SPEAR": 3, "ARCHER": 5, "CAVALRY": 8}
UNIT_UPKEEP = {"SPEAR": 1, "ARCHER": 1, "CAVALRY": 2}


class Empire:
    __slots__ = ("gold", "food", "wood", "buildings", "units",
                 "turn", "raids", "wins", "deserters")

    def __init__(self):
        self.gold = 0
        self.food = 0
        self.wood = 0
        self.buildings = {key: 0 for key in BUILDING_ORDER}
        self.units = {key: 0 for key in UNIT_ORDER}
        self.turn = 0
        self.raids = 0
        self.wins = 0
        self.deserters = 0


def new_empire(gold, food, wood):
    emp = Empire()
    emp.gold = gold
    emp.food = food
    emp.wood = wood
    return emp


def capture(emp):
    bcounts = [emp.buildings[key] for key in BUILDING_ORDER]
    ucounts = [emp.units[key] for key in UNIT_ORDER]
    return (emp.gold, emp.food, emp.wood, bcounts, ucounts,
            emp.turn, emp.raids, emp.wins, emp.deserters)


def restore(emp, snap):
    emp.gold = snap[0]
    emp.food = snap[1]
    emp.wood = snap[2]
    for i, key in enumerate(BUILDING_ORDER):
        emp.buildings[key] = snap[3][i]
    for i, key in enumerate(UNIT_ORDER):
        emp.units[key] = snap[4][i]
    emp.turn = snap[5]
    emp.raids = snap[6]
    emp.wins = snap[7]
    emp.deserters = snap[8]


def total_buildings(emp):
    total = 0
    for key in BUILDING_ORDER:
        total += emp.buildings[key]
    return total


def total_units(emp):
    total = 0
    for key in UNIT_ORDER:
        total += emp.units[key]
    return total
