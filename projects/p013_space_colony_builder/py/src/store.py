"""Colony state containers, planet tables and structure indexes."""

TYPE_NAMES = ("HAB", "MINE", "SOLAR", "FARM", "LAB")
TYPE_ORDER = (0, 1, 2, 3, 4)
MAX_STRUCTURES = 128
MAX_RESOURCE = 999999
MAX_LEVEL = 5

PLANETS = {
    "TERRA": {"capacity_bonus": 2, "mine_bonus": 0, "solar_bonus": 0,
              "farm_bonus": 1, "metal": 90, "energy": 80, "food": 50,
              "science": 0, "pop": 4},
    "MARS": {"capacity_bonus": 1, "mine_bonus": 1, "solar_bonus": 0,
             "farm_bonus": 0, "metal": 100, "energy": 70, "food": 40,
             "science": 0, "pop": 3},
    "EUROPA": {"capacity_bonus": 0, "mine_bonus": 0, "solar_bonus": 1,
               "farm_bonus": 0, "metal": 80, "energy": 100, "food": 45,
               "science": 0, "pop": 3},
}

COSTS = {
    0: (20, 10, 5, 0),
    1: (10, 15, 0, 0),
    2: (15, 5, 0, 0),
    3: (5, 10, 0, 0),
    4: (25, 20, 5, 0),
}


class State:
    """Mutable colony state with a manually cloneable snapshot shape."""

    def __init__(self, planet):
        config = PLANETS[planet]
        self.initialized = True
        self.planet = planet
        self.tick = 0
        self.pop = config["pop"]
        self.metal = config["metal"]
        self.energy = config["energy"]
        self.food = config["food"]
        self.science = config["science"]
        self.alerts = 0
        self.next_id = 2
        self.structures = [{"id": 1, "type": 0, "level": 2}]

    def clone(self):
        copy = State.__new__(State)
        copy.initialized = self.initialized
        copy.planet = self.planet
        copy.tick = self.tick
        copy.pop = self.pop
        copy.metal = self.metal
        copy.energy = self.energy
        copy.food = self.food
        copy.science = self.science
        copy.alerts = self.alerts
        copy.next_id = self.next_id
        copy.structures = [dict(item) for item in self.structures]
        return copy


def planet_config(name):
    return PLANETS[name]


def base_cost(type_id):
    return COSTS[type_id]


def type_name(type_id):
    return TYPE_NAMES[type_id]


def find_structure(state, structure_id):
    for item in state.structures:
        if item["id"] == structure_id:
            return item
    return None


def total_capacity(state):
    capacity = planet_config(state.planet)["capacity_bonus"]
    for item in state.structures:
        if item["type"] == 0:
            capacity += 4 * item["level"]
    return capacity


def clamp(value):
    if value > MAX_RESOURCE:
        return MAX_RESOURCE
    if value < 0:
        return 0
    return value
