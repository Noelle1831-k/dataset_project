"""Indexed racer repository and aggregate counters."""


class Registry:
    """Thin repository over RaceState.cars with deterministic lookup."""

    def __init__(self, state):
        self.state = state

    def find(self, cid):
        """Return the racer with this id, or None."""
        for car in self.state.cars:
            if car.cid == cid:
                return car
        return None

    def has(self, cid):
        """Report whether a racer id is already registered."""
        return self.find(cid) is not None

    def add(self, car):
        """Append a car after duplicate and capacity checks."""
        if self.has(car.cid) or len(self.state.cars) >= 128:
            return "DUPLICATE" if self.has(car.cid) else "RANGE"
        self.state.cars.append(car)
        return None

    def count(self):
        """Return the number of registered racers."""
        return len(self.state.cars)

    def active_count(self):
        """Count racers that have not crossed the finish line."""
        total = 0
        for car in self.state.cars:
            if car.status == "ACTIVE":
                total += 1
        return total

    def finished_count(self):
        """Count racers recorded in the finish ledger."""
        return len(self.state.finish_order)

    def total_score(self):
        """Aggregate all racer scores as an exact integer."""
        total = 0
        for car in self.state.cars:
            total += car.score
        return total

    def team_count(self, team):
        """Count registered racers belonging to one team."""
        total = 0
        for car in self.state.cars:
            if car.team == team:
                total += 1
        return total
