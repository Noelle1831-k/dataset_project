"""Indexed repository for registered cars plus session aggregates."""

from domain import Session


class Registry:
    """Holds the active session and every car keyed by its identifier."""

    def __init__(self):
        self.session = None
        self.cars = {}
        self.order = []

    def reset(self, track, laps, limit):
        self.session = Session(track, laps, limit)
        self.cars = {}
        self.order = []

    def has_session(self):
        return self.session is not None

    def add(self, car):
        self.cars[car.cid] = car
        self.order.append(car.cid)

    def find(self, cid):
        return self.cars.get(cid)

    def count(self):
        return len(self.order)

    def sorted_cars(self):
        return [self.cars[cid] for cid in sorted(self.order)]

    def moved_cars(self):
        result = []
        for car in self.sorted_cars():
            if car.moves > 0:
                result.append(car)
        return result

    def total_moves(self):
        total = 0
        for car in self.cars.values():
            total += car.moves
        return total

    def count_status(self, status):
        total = 0
        for car in self.cars.values():
            if car.status == status:
                total += 1
        return total
