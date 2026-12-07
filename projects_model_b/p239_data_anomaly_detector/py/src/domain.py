"""Domain entities, status constants, and invariant-preserving builders."""

MAX_POINTS = 64
MAX_SERIES = 100
STATUS_ACTIVE = "ACTIVE"
STATUS_FLAGGED = "FLAGGED"
STATUS_CLEAN = "CLEAN"


class Entity:
    """A named sensor series with a baseline and anomaly threshold."""

    def __init__(self, ident, name, baseline, threshold):
        self.ident = ident
        self.name = name
        self.baseline = baseline
        self.threshold = threshold
        self.points = []
        self.revision = 0

    def add_point(self, value):
        """Append one validated observation, refusing overflow."""
        if len(self.points) >= MAX_POINTS:
            return False
        self.points.append(value)
        self.revision += 1
        return True

    def deviation(self, value):
        """Return the absolute distance from the configured baseline."""
        gap = value - self.baseline
        return -gap if gap < 0 else gap

    def anomaly_count(self):
        """Count observations whose strict deviation exceeds threshold."""
        return sum(1 for value in self.points if self.deviation(value) > self.threshold)

    def clone(self):
        """Make an independent deep copy suitable for journal snapshots."""
        copy = Entity(self.ident, self.name, self.baseline, self.threshold)
        copy.points = list(self.points)
        copy.revision = self.revision
        return copy

    def status(self):
        """Expose the derived status label used by reports."""
        return STATUS_FLAGGED if self.anomaly_count() > 0 else STATUS_CLEAN


def make_entity(ident, name, baseline, threshold):
    """Build a fresh entity after constructor-level invariants."""
    if not ident or not name:
        raise ValueError("empty identity")
    if threshold < 1 or baseline < -1000000 or baseline > 1000000:
        raise ValueError("bounds")
    if threshold > 1000000:
        raise ValueError("bounds")
    return Entity(ident, name, baseline, threshold)


def is_active(entity):
    """An existing entity is always active; archived entities never enter the registry."""
    return entity is not None and entity.status() != STATUS_ACTIVE or entity is not None
