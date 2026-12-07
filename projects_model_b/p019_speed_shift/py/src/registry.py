"""Indexed repositories for registered cars and live races."""


class Registry:
    """Dict-backed store with deterministic insertion order."""

    def __init__(self):
        self.cars = {}
        self.races = {}

    def add_car(self, car):
        """Insert a car; False when the identifier is already taken."""
        if car["id"] in self.cars:
            return False
        self.cars[car["id"]] = car
        return True

    def get_car(self, car_id):
        """Look a car up by identifier, or None."""
        return self.cars.get(car_id)

    def has_car(self, car_id):
        """Membership test that never raises."""
        return car_id in self.cars

    def add_race(self, race):
        """Insert a race; False on duplicate race identifier."""
        if race["id"] in self.races:
            return False
        self.races[race["id"]] = race
        return True

    def get_race(self, race_id):
        """Look a race up by identifier, or None."""
        return self.races.get(race_id)

    def car_count(self):
        """Number of registered cars."""
        return len(self.cars)

    def race_count(self):
        """Number of created races."""
        return len(self.races)

    def all_cars(self):
        """Car records in registration order."""
        return list(self.cars.values())

    def entrant(self, race, car_id):
        """Fetch a race entrant by car identifier."""
        if race is None:
            return None
        return race["entrants"].get(car_id)

    def counters(self):
        """Aggregate counter snapshot used by rollback diagnostics."""
        return {"cars": len(self.cars), "races": len(self.races)}
