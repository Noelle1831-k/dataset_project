"""Indexed car repository and aggregate counters."""

from domain import car_to_record, car_from_record


class Registry:
    """Dictionary-backed entity store keyed by canonical car id."""

    def __init__(self):
        self.cars = {}

    def reset(self):
        """Remove every car while retaining the repository object."""
        self.cars = {}

    def add(self, car):
        """Insert a pre-validated car."""
        self.cars[car.car_id] = car

    def get(self, car_id):
        """Look up a car or return None."""
        return self.cars.get(car_id)

    def contains(self, car_id):
        """Return whether an identifier is registered."""
        return car_id in self.cars

    def count(self):
        """Return the number of registered cars."""
        return len(self.cars)

    def sorted_ids(self):
        """Expose identifiers in stable ascending order."""
        return sorted(self.cars.keys())

    def all_cars(self):
        """Return cars in stable id order for simulation."""
        return [self.cars[key] for key in self.sorted_ids()]

    def gridded_count(self):
        """Count cars that have received a lane assignment."""
        total = 0
        for car in self.cars.values():
            if car.gridded:
                total += 1
        return total

    def status_count(self, status):
        """Count cars in one lifecycle state."""
        total = 0
        for car in self.cars.values():
            if car.status == status:
                total += 1
        return total

    def finished_count(self):
        """Count cars that have crossed the finish line."""
        return self.status_count("FINISHED")

    def snapshot(self):
        """Serialize cars in id order for journal replay."""
        return [car_to_record(self.cars[key]) for key in self.sorted_ids()]

    def restore(self, records):
        """Replace contents from a journal snapshot."""
        self.cars = {}
        for record in records:
            car = car_from_record(dict(record))
            self.cars[car.car_id] = car
