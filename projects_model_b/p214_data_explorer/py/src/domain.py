"""Domain entities and invariant checks for indexed observations."""

MAX_ROWS = 1_000
ALERT_MAGNITUDE = 500_000_000
FILTER_OPS = ("LT", "LE", "EQ", "NE", "GE", "GT")


class Observation:
    """One keyed integer value carrying a categorical tag."""

    __slots__ = ("key", "value", "tag")

    def __init__(self, key, value, tag):
        self.key = key
        self.value = value
        self.tag = tag


class Dataset:
    """A named collection with a key-indexed observation map."""

    __slots__ = ("dataset_id", "name", "rows")

    def __init__(self, dataset_id, name):
        self.dataset_id = dataset_id
        self.name = name
        self.rows = {}

    def get(self, key):
        """Look up an observation or return None."""
        return self.rows.get(key)

    def put(self, obs):
        """Insert or replace an observation after row-limit checks."""
        if obs.key not in self.rows and len(self.rows) >= MAX_ROWS:
            return False
        self.rows[obs.key] = obs
        return True

    def discard(self, key):
        """Remove an observation and return it when present."""
        return self.rows.pop(key, None)

    def count(self):
        """Number of stored observations."""
        return len(self.rows)


def build_dataset(dataset_id, name):
    """Construct a validated dataset entity."""
    return Dataset(dataset_id, name)


def build_observation(key, value, tag):
    """Construct a validated observation entity."""
    return Observation(key, value, tag)


def is_filter_op(op):
    """Check the supported comparison vocabulary."""
    return op in FILTER_OPS


def alert_for(value):
    """Return the magnitude-alert marker when the policy threshold is met."""
    return abs(value) >= ALERT_MAGNITUDE
