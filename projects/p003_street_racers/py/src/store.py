"""Race state container, car records and snapshot cloning."""

MAX_CARS = 32


class Car:
    def __init__(self, cid, name, speed, handling, nitro, fuel):
        self.cid = cid
        self.name = name
        self.speed = speed
        self.handling = handling
        self.nitro = nitro
        self.fuel = fuel
        self.pos = 0
        self.heat = 0
        self.busted = False
        self.finished = False
        self.order = 0

    def clone(self):
        copy = Car(self.cid, self.name, self.speed, self.handling, self.nitro, self.fuel)
        copy.pos = self.pos
        copy.heat = self.heat
        copy.busted = self.busted
        copy.finished = self.finished
        copy.order = self.order
        return copy

    def status(self):
        if self.busted:
            return "BUSTED"
        if self.finished:
            return "FINISHED"
        return "RACING"


class Race:
    def __init__(self):
        self.initialized = False
        self.track_len = 0
        self.start_fuel = 0
        self.heat_limit = 0
        self.tick = 0
        self.actions = 0
        self.nitro_used = 0
        self.finish_counter = 0
        self.cars = []
        self.by_id = {}

    def reset(self, track_len, fuel, heat_limit):
        self.initialized = True
        self.track_len = track_len
        self.start_fuel = fuel
        self.heat_limit = heat_limit
        self.tick = 0
        self.actions = 0
        self.nitro_used = 0
        self.finish_counter = 0
        self.cars = []
        self.by_id = {}

    def snapshot(self):
        state = {
            "initialized": self.initialized,
            "track_len": self.track_len,
            "start_fuel": self.start_fuel,
            "heat_limit": self.heat_limit,
            "tick": self.tick,
            "actions": self.actions,
            "nitro_used": self.nitro_used,
            "finish_counter": self.finish_counter,
            "cars": [car.clone() for car in self.cars],
        }
        return state

    def restore(self, state):
        self.initialized = state["initialized"]
        self.track_len = state["track_len"]
        self.start_fuel = state["start_fuel"]
        self.heat_limit = state["heat_limit"]
        self.tick = state["tick"]
        self.actions = state["actions"]
        self.nitro_used = state["nitro_used"]
        self.finish_counter = state["finish_counter"]
        self.cars = [car.clone() for car in state["cars"]]
        self.reindex()

    def reindex(self):
        table = {}
        for car in self.cars:
            table[car.cid] = car
        self.by_id = table

    def find(self, cid):
        return self.by_id.get(cid)

    def add_car(self, car):
        self.cars.append(car)
        self.by_id[car.cid] = car

    def full(self):
        return len(self.cars) >= MAX_CARS
