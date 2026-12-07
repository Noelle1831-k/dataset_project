"""Entity containers and complete race state snapshots."""

MAX_VEHICLES = 64


class Vehicle:
    __slots__ = (
        "vid", "speed", "fuel", "grip", "progress", "damage",
        "ticks", "finished", "finish_time",
    )

    def __init__(self, vid, speed, fuel, grip):
        self.vid = vid
        self.speed = speed
        self.fuel = fuel
        self.grip = grip
        self.progress = 0
        self.damage = 0
        self.ticks = 0
        self.finished = False
        self.finish_time = 0

    def clone(self):
        copy = Vehicle(self.vid, self.speed, self.fuel, self.grip)
        copy.progress = self.progress
        copy.damage = self.damage
        copy.ticks = self.ticks
        copy.finished = self.finished
        copy.finish_time = self.finish_time
        return copy


class Race:
    __slots__ = ("initialized", "track_len", "clock", "vehicles", "order")

    def __init__(self):
        self.initialized = False
        self.track_len = 0
        self.clock = 0
        self.vehicles = {}
        self.order = []

    def initialize(self, track_len):
        self.initialized = True
        self.track_len = track_len
        self.clock = 0
        self.vehicles = {}
        self.order = []

    def add(self, vehicle):
        if len(self.vehicles) >= MAX_VEHICLES:
            return False
        self.vehicles[vehicle.vid] = vehicle
        self.order.append(vehicle.vid)
        return True

    def get(self, vid):
        return self.vehicles.get(vid)

    def all_vehicles(self):
        result = []
        for vid in self.order:
            vehicle = self.vehicles.get(vid)
            if vehicle is not None:
                result.append(vehicle)
        return result

    def clone(self):
        copy = Race()
        copy.initialized = self.initialized
        copy.track_len = self.track_len
        copy.clock = self.clock
        copy.order = list(self.order)
        for vid in self.order:
            copy.vehicles[vid] = self.vehicles[vid].clone()
        return copy
