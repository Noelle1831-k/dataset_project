"""Indexed car repository and aggregate counters."""

from lexer import Fault
from domain import Car

MAX_CARS = 64
MAX_RESULTS = 256


class CarRepository:
    """Dictionary-backed entity index with bounded race history."""

    def __init__(self):
        self._cars = {}
        self._results = []

    def get(self, car_id):
        car = self._cars.get(car_id)
        if car is None:
            raise Fault("NOT_FOUND")
        return car

    def find(self, car_id):
        return self._cars.get(car_id)

    def register(self, car):
        if len(self._cars) >= MAX_CARS:
            raise Fault("LIMIT")
        if car.car_id in self._cars:
            raise Fault("DUP")
        self._cars[car.car_id] = car

    def remove(self, car_id):
        if car_id in self._cars:
            del self._cars[car_id]

    def restore(self, car):
        self._cars[car.car_id] = car

    def cars(self):
        return [self._cars[key] for key in sorted(self._cars)]

    def size(self):
        return len(self._cars)

    def results(self):
        return list(self._results)

    def result_count(self):
        return len(self._results)

    def append_result(self, result):
        if len(self._results) >= MAX_RESULTS:
            raise Fault("LIMIT")
        self._results.append(result)

    def truncate_results(self, count):
        if count < 0:
            count = 0
        del self._results[count:]

    def total_points(self):
        total = 0
        for car in self._cars.values():
            total += car.points
        return total

    def total_races(self):
        total = 0
        for car in self._cars.values():
            total += car.races
        return total
