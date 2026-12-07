"""In-memory entity containers, capacity limits and state cloning."""

MAX_CARS = 48
MAX_RACES = 300


class Car:
    __slots__ = ("cid", "hp", "mass", "grip", "mode", "tuned")

    def __init__(self, cid, hp, mass, grip, mode):
        self.cid = cid
        self.hp = hp
        self.mass = mass
        self.grip = grip
        self.mode = mode
        self.tuned = 0

    def clone(self):
        twin = Car(self.cid, self.hp, self.mass, self.grip, self.mode)
        twin.tuned = self.tuned
        return twin


class Race:
    __slots__ = ("rid", "cid", "track", "ticks", "laps", "total")

    def __init__(self, rid, cid, track, ticks, laps, total):
        self.rid = rid
        self.cid = cid
        self.track = track
        self.ticks = ticks
        self.laps = laps
        self.total = total

    def clone(self):
        return Race(self.rid, self.cid, self.track, self.ticks, self.laps, self.total)


class State:
    def __init__(self):
        self.reset("")

    def reset(self, name):
        self.name = name
        self.initialized = False
        self.cars = {}
        self.races = []
        self.weather = 0
        self.overrides = [-1, -1, -1, -1]

    def clone(self):
        twin = State()
        twin.name = self.name
        twin.initialized = self.initialized
        twin.cars = {key: car.clone() for key, car in self.cars.items()}
        twin.races = [race.clone() for race in self.races]
        twin.weather = self.weather
        twin.overrides = list(self.overrides)
        return twin

    def restore(self, other):
        self.name = other.name
        self.initialized = other.initialized
        self.cars = {key: car.clone() for key, car in other.cars.items()}
        self.races = [race.clone() for race in other.races]
        self.weather = other.weather
        self.overrides = list(other.overrides)


def get_car(state, cid):
    return state.cars.get(cid)


def max_rid(state):
    best = 0
    for race in state.races:
        if race.rid > best:
            best = race.rid
    return best


def races_for(state, cid):
    return [race for race in state.races if race.cid == cid]
