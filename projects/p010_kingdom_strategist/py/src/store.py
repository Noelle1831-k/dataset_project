"""Kingdom containers, world seeding and shared numeric constants."""

UNIT_NAMES = ("infantry", "archer", "cavalry", "siege")
UNIT_ATK = (3, 4, 6, 9)
UNIT_COST = ((2, 1, 0, 0), (3, 1, 1, 0), (5, 3, 0, 0), (8, 0, 4, 2))
BUILD_NAMES = ("farm", "barracks", "market", "quarry", "wall")
BUILD_COST = ((0, 0, 10, 5), (0, 0, 15, 10), (10, 0, 20, 0), (0, 0, 12, 8), (0, 0, 5, 20))
BUILD_SCORE = (4, 6, 5, 4, 8)
KINGDOM_IDS = ("p", "k1", "k2", "k3", "k4", "k5")


class Kingdom:
    """One kingdom with resources, army, buildings and status flags."""

    __slots__ = ("kid", "gold", "food", "wood", "stone", "army",
                 "buildings", "lands", "terrain", "vassal")

    def __init__(self, kid):
        self.kid = kid
        self.gold = 0
        self.food = 0
        self.wood = 0
        self.stone = 0
        self.army = [0, 0, 0, 0]
        self.buildings = [0, 0, 0, 0, 0]
        self.lands = 1
        self.terrain = 0
        self.vassal = False


class App:
    """Whole simulation world plus an initialization flag."""

    __slots__ = ("kingdoms", "tick", "initialized", "history")

    def __init__(self):
        self.kingdoms = []
        self.tick = 0
        self.initialized = False
        self.history = []


def create_app():
    """Build an empty, uninitialized world."""
    return App()


def reset_world(app, gold, food, wood, stone):
    """Seed the player and five deterministic AI kingdoms."""
    player = Kingdom("p")
    player.gold = gold
    player.food = food
    player.wood = wood
    player.stone = stone
    player.terrain = 0
    kingdoms = [player]
    for index in range(1, 6):
        rival = Kingdom("k%d" % index)
        rival.gold = (gold * index) // 10 + 50
        rival.food = (food * index) // 10 + 40
        rival.wood = (wood * index) // 10 + 30
        rival.stone = (stone * index) // 10 + 20
        rival.army = [20 + 10 * index, 10 + 5 * index, 5 + 2 * index, index]
        rival.buildings = [index, index, index, index, index]
        rival.terrain = index % 3
        kingdoms.append(rival)
    app.kingdoms = kingdoms
    app.tick = 0
    app.initialized = True


def kingdom_by_id(app, kid):
    """Linear lookup by string id, or None."""
    for kingdom in app.kingdoms:
        if kingdom.kid == kid:
            return kingdom
    return None


def army_total(kingdom):
    """Sum of all four unit counts."""
    total = 0
    for count in kingdom.army:
        total += count
    return total


def building_total(kingdom):
    """Sum of all five building counts."""
    total = 0
    for count in kingdom.buildings:
        total += count
    return total


def resource_total(kingdom):
    """Combined treasury used by score and stat aggregation."""
    return kingdom.gold + kingdom.food + kingdom.wood + kingdom.stone


def army_points(kingdom):
    """Weighted military strength before terrain modifiers."""
    total = 0
    for index in range(4):
        total += kingdom.army[index] * UNIT_ATK[index]
    return total
