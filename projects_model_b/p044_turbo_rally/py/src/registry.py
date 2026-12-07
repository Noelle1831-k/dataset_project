"""Indexed vehicle repository and aggregate counters."""


class Registry:
    """Maintains vehicles by id and the append-only result log."""

    def __init__(self):
        self.vehicles = {}
        self.results = []
        self.rejects = 0

    def add(self, vehicle):
        """Insert a validated, unique vehicle."""
        self.vehicles[vehicle.id] = vehicle

    def get(self, ident):
        """Look up a vehicle; None means the id is unknown."""
        return self.vehicles.get(ident)

    def append_result(self, attempt):
        """Append an attempt and update result-side counters."""
        self.results.append(attempt)

    def count(self):
        return len(self.vehicles)

    def attempt_count(self, ident=None):
        """Count all attempts or only attempts for one vehicle."""
        if ident is None:
            return len(self.results)
        return sum(1 for row in self.results if row.id == ident)

    def status_count(self, ident, status):
        """Count attempts of a vehicle in a particular terminal state."""
        total = 0
        for row in self.results:
            if row.id == ident and row.status == status:
                total += 1
        return total

    def snapshot(self):
        """Capture vehicles, results and counters for journal rollback."""
        cars = {}
        for ident, car in self.vehicles.items():
            cars[ident] = car.cloned()
        rows = []
        for row in self.results:
            rows.append(row)
        return {"vehicles": cars, "results": rows, "rejects": self.rejects}

    def restore(self, state):
        """Replace current state with a previously captured snapshot."""
        self.vehicles = state["vehicles"]
        self.results = state["results"]
        self.rejects = state["rejects"]

    def class_count(self, klass):
        """Aggregate vehicles by class for report headers."""
        total = 0
        for car in self.vehicles.values():
            if car.klass == klass:
                total += 1
        return total
