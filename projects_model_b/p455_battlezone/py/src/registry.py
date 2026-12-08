"""Indexed tank repository and arena-level counters."""


class Repository:
    """Owns arena dimensions, the tank index and the turn counter."""

    def __init__(self):
        self.size = None
        self.turn = 0
        self.tanks = {}

    def reset(self, size):
        """Reset to a clean arena of the given square size."""
        self.size = size
        self.turn = 0
        self.tanks = {}

    def ready(self):
        """Tell whether INIT has established an arena."""
        return self.size is not None

    def add(self, tank):
        """Insert a tank under its unique identifier."""
        self.tanks[tank.ident] = tank

    def get(self, ident):
        """Look up a tank by identifier, or None."""
        return self.tanks.get(ident)

    def all(self):
        """Return every registered tank in id order."""
        return [self.tanks[key] for key in sorted(self.tanks)]

    def alive(self):
        """Return all living tanks in id order."""
        return [tank for tank in self.all() if tank.alive]

    def count(self):
        """Count registered tanks."""
        return len(self.tanks)

    def snapshot(self):
        """Capture a detached full-state frame for rollback."""
        tanks = {}
        for key, tank in self.tanks.items():
            tanks[key] = tank.snapshot()
        return (self.size, self.turn, tanks)

    def restore(self, state):
        """Restore a frame produced by snapshot()."""
        self.size, self.turn, source = state
        self.tanks = {}
        for key, tank in source.items():
            self.tanks[key] = tank.snapshot()
