"""Indexed car repository with deterministic aggregate counters."""

from domain import Car, MAX_CARS

class Registry:
    """Dictionary-backed garage with snapshot helpers."""

    def __init__(self):
        self._cars = {}
        self._runs = 0

    def add(self, car):
        """Insert a car and return it, or None when full."""
        if len(self._cars) >= MAX_CARS:
            return None
        self._cars[car.car_id] = car
        return car

    def get(self, car_id):
        """Look up a car by identifier."""
        return self._cars.get(car_id)

    def has(self, car_id):
        """Report whether an identifier is present."""
        return car_id in self._cars

    def count(self):
        """Return the number of registered cars."""
        return len(self._cars)

    def note_run(self):
        """Advance the lifetime run counter."""
        self._runs += 1

    def run_count(self):
        """Return the lifetime accepted run count."""
        return self._runs

    def all_cars(self):
        """Return cars sorted by stable identifier."""
        return [self._cars[key] for key in sorted(self._cars)]

    def snapshot(self):
        """Capture cloned car records without shared references."""
        return {key: car.clone() for key, car in self._cars.items()}

    def restore(self, snapshot):
        """Replace all current cars with a cloned snapshot."""
        self._cars = {key: car.clone() for key, car in snapshot.items()}
        self._runs = sum(car.runs for car in self._cars.values())
