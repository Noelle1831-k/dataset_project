"""Indexed driver repository and aggregate access helpers."""

from domain import Driver


class Repository:
    """Primary key index for drift drivers; all reads are deterministic."""

    def __init__(self):
        self._drivers = {}

    def add(self, driver):
        """Insert a previously validated driver and return it."""
        self._drivers[driver.ident] = driver
        return driver

    def get(self, ident):
        """Look up one driver by lowercase identifier."""
        return self._drivers.get(ident)

    def has(self, ident):
        """Report whether an identifier is currently registered."""
        return ident in self._drivers

    def remove(self, ident):
        """Delete a driver if present and return the removed entity."""
        return self._drivers.pop(ident, None)

    def restore(self, driver):
        """Reinsert a journal snapshot without touching other drivers."""
        self._drivers[driver.ident] = driver

    def all_drivers(self):
        """Return every driver ordered by identifier for stable output."""
        return [self._drivers[key] for key in sorted(self._drivers)]

    def count(self):
        """Number of currently registered competitors."""
        return len(self._drivers)

    def total_runs(self):
        """Sum completed judged runs across the registry."""
        return sum(driver.runs for driver in self._drivers.values())

    def snapshot_state(self, driver):
        """Capture mutable fields as an immutable tuple for the journal."""
        if driver is None:
            return None
        return (driver.car, driver.grip, driver.power, driver.style,
                driver.runs, driver.total, driver.best)

    def materialize(self, snap):
        """Rebuild a Driver from a journal snapshot dictionary."""
        state = snap["state"]
        return Driver(snap["id"], state[0], state[1], state[2], state[3],
                      state[4], state[5], state[6])
