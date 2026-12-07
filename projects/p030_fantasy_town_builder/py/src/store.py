"""Town state container, building table and lookup helpers."""

MAX_SLOTS = 12
MAX_LEVEL = 3
MAX_HISTORY = 32
BASE_POPULATION = 10

TYPE_NAMES = ["house", "shop", "tavern", "shrine", "park"]

TYPE_INFO = {
    "house": {"gold": 40, "wood": 20, "mana": 0, "out_gold": 2,
              "out_mana": 0, "happy": 1, "housing": 3, "score": 30},
    "shop": {"gold": 60, "wood": 15, "mana": 10, "out_gold": 6,
             "out_mana": 0, "happy": 0, "housing": 0, "score": 45},
    "tavern": {"gold": 50, "wood": 25, "mana": 5, "out_gold": 4,
               "out_mana": 0, "happy": 2, "housing": 0, "score": 50},
    "shrine": {"gold": 30, "wood": 10, "mana": 30, "out_gold": 0,
               "out_mana": 5, "happy": 3, "housing": 0, "score": 60},
    "park": {"gold": 20, "wood": 30, "mana": 0, "out_gold": 0,
             "out_mana": 0, "happy": 4, "housing": 0, "score": 25},
}


class Town:
    """Mutable town state with primitive-only fields."""

    def __init__(self):
        self.initialized = False
        self.gold = 0
        self.wood = 0
        self.mana = 0
        self.turn = 0
        self.max_turn = 0
        self.population = BASE_POPULATION
        self.happiness = 50
        self.peak_pop = BASE_POPULATION
        self.buildings = []

    def reset(self, gold, wood, mana, max_turn):
        self.initialized = True
        self.gold = gold
        self.wood = wood
        self.mana = mana
        self.turn = 0
        self.max_turn = max_turn
        self.population = BASE_POPULATION
        self.happiness = 50
        self.peak_pop = BASE_POPULATION
        self.buildings = []

    def clone(self):
        copy = Town()
        copy.initialized = self.initialized
        copy.gold = self.gold
        copy.wood = self.wood
        copy.mana = self.mana
        copy.turn = self.turn
        copy.max_turn = self.max_turn
        copy.population = self.population
        copy.happiness = self.happiness
        copy.peak_pop = self.peak_pop
        copy.buildings = [dict(item) for item in self.buildings]
        return copy


def type_index(name):
    """Map a building type name to its stable numeric index."""
    for index in range(len(TYPE_NAMES)):
        if TYPE_NAMES[index] == name:
            return index
    return -1


def type_name(index):
    if 0 <= index < len(TYPE_NAMES):
        return TYPE_NAMES[index]
    return ""


def type_info(key):
    if isinstance(key, str):
        return TYPE_INFO.get(key)
    if 0 <= key < len(TYPE_NAMES):
        return TYPE_INFO[TYPE_NAMES[key]]
    return None


def find_by_id(town, building_id):
    for building in town.buildings:
        if building["id"] == building_id:
            return building
    return None


def find_by_slot(town, slot):
    for building in town.buildings:
        if building["slot"] == slot:
            return building
    return None


def capacity(town):
    total = BASE_POPULATION
    for building in town.buildings:
        info = type_info(building["type"])
        total += info["housing"] * building["level"]
    return total


def total_spent(town, building):
    """Cost paid for a building at its current level."""
    info = type_info(building["type"])
    level = building["level"]
    gold = info["gold"] * (level * (level + 1) // 2)
    wood = info["wood"] * (level * (level + 1) // 2)
    mana = info["mana"] * (level * (level + 1) // 2)
    return gold, wood, mana


def affordability(town, gold, wood, mana):
    return town.gold >= gold and town.wood >= wood and town.mana >= mana


def scale_cost(info, factor):
    return info["gold"] * factor, info["wood"] * factor, info["mana"] * factor
