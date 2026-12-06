"""World state containers and car lookup helpers."""

from parser import DashError

STATUS_RUNNING = "RUNNING"
STATUS_FINISHED = "FINISHED"
STATUS_CRASHED = "CRASHED"
LANES = 3


class Car:
    def __init__(self, car_id, speed, boost, nos, lane):
        self.id = car_id
        self.speed = speed
        self.boost = boost
        self.nos = nos
        self.lane = lane
        self.pos = 0
        self.status = STATUS_RUNNING
        self.traffic_hits = 0
        self.ticks = 0

    def is_running(self):
        return self.status == STATUS_RUNNING

    def is_finished(self):
        return self.status == STATUS_FINISHED

    def is_crashed(self):
        return self.status == STATUS_CRASHED

    def tick_delta(self):
        extra = self.boost if self.nos > 0 else 0
        return self.speed + extra


class Race:
    def __init__(self, length):
        self.length = length
        self.tick = 0
        self.cars = {}
        self.order = []

    def add(self, car):
        self.cars[car.id] = car
        self.order.append(car.id)

    def has(self, car_id):
        return car_id in self.cars

    def get(self, car_id):
        return self.cars.get(car_id)

    def find(self, car_id):
        car = self.cars.get(car_id)
        if car is None:
            raise DashError("ERR NO_CAR")
        return car

    def count(self):
        return len(self.order)

    def all_cars(self):
        return [self.cars[car_id] for car_id in self.order]

    def lane_cars(self, lane):
        picked = []
        for car in self.all_cars():
            if car.lane == lane and car.is_running():
                picked.append(car)
        return picked


class World:
    def __init__(self):
        self.race = None
        self.undo = []

    def started(self):
        return self.race is not None

    def require(self):
        if self.race is None:
            raise DashError("ERR NO_RACE")
        return self.race
