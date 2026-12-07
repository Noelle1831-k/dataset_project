MAX_CARS = 64


class Car:
    __slots__ = ("cid", "speed", "eff", "pos", "fuel", "elapsed", "points", "finished")

    def __init__(self, cid, speed, eff, fuel):
        self.cid = cid
        self.speed = speed
        self.eff = eff
        self.pos = 0
        self.fuel = fuel
        self.elapsed = 0
        self.points = 0
        self.finished = 0


class State:
    __slots__ = (
        "initialized", "track_len", "time_limit", "fuel_cap",
        "cars", "retired", "history",
    )

    def __init__(self):
        self.initialized = False
        self.track_len = 0
        self.time_limit = 0
        self.fuel_cap = 0
        self.cars = []
        self.retired = 0
        self.history = []


def fresh_state():
    return State()


def reset_state(state, track_len, time_limit, fuel_cap):
    state.initialized = True
    state.track_len = track_len
    state.time_limit = time_limit
    state.fuel_cap = fuel_cap
    state.cars = []
    state.retired = 0
    state.history = []


def find_index(state, cid):
    for index, car in enumerate(state.cars):
        if car.cid == cid:
            return index
    return -1


def find_car(state, cid):
    index = find_index(state, cid)
    return None if index < 0 else state.cars[index]


def add_car(state, cid, speed, eff):
    if len(state.cars) >= MAX_CARS:
        return False
    state.cars.append(Car(cid, speed, eff, state.fuel_cap))
    return True


def remove_car(state, index):
    del state.cars[index]
