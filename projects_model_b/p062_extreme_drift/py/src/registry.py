"""Indexed driver repository with insertion-ordered snapshots."""

from domain import DriftDriver, MAX_DRIVERS, Session
from lexer import LexError


class Registry:
    """Holds every registered drifter plus the active session."""

    def __init__(self):
        self._drivers = {}
        self.session = None

    def count(self):
        """Number of registered drivers."""
        return len(self._drivers)

    def has(self, driver_id):
        """Membership test used by duplicate guards."""
        return driver_id in self._drivers

    def get(self, driver_id):
        """Fetch a driver or raise NO_DRIVER."""
        driver = self._drivers.get(driver_id)
        if driver is None:
            raise LexError("NO_DRIVER")
        return driver

    def add(self, driver):
        """Insert a new driver, guarding duplicates and the roster cap."""
        if driver.driver_id in self._drivers:
            raise LexError("DUP")
        if len(self._drivers) >= MAX_DRIVERS:
            raise LexError("LIMIT")
        self._drivers[driver.driver_id] = driver

    def all_drivers(self):
        """Insertion-ordered driver list for deterministic reporting."""
        return list(self._drivers.values())

    def total_runs(self):
        """Aggregate run counter across the roster."""
        total = 0
        for driver in self._drivers.values():
            total += driver.runs
        return total

    def snapshot(self):
        """Capture the full mutable state as plain tuples."""
        rows = []
        for driver in self._drivers.values():
            rows.append((driver.driver_id, driver.car_class, driver.grip, driver.power,
                         driver.runs, driver.total, driver.best, driver.spins, driver.grade))
        session = None
        if self.session is not None:
            session = (self.session.track, self.session.surface_grip)
        return {"drivers": rows, "session": session}

    def restore(self, snapshot):
        """Replace live state with a previously captured snapshot."""
        self._drivers = {}
        for row in snapshot["drivers"]:
            driver = DriftDriver(*row)
            self._drivers[driver.driver_id] = driver
        saved = snapshot["session"]
        if saved is None:
            self.session = None
        else:
            self.session = Session(saved[0], saved[1])
