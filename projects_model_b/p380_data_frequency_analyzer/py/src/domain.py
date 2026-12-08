"""Domain constants, dataset entities and shared exact-integer helpers."""

MAX_DATASETS = 32
MAX_OBSERVATIONS = 1000
MODE_LIMIT = 64

ST_OK = "OK"

ERR_SYNTAX = "ERR SYNTAX"
ERR_UNKNOWN = "ERR UNKNOWN"
ERR_BAD_ARG = "ERR BAD_ARG"
ERR_RANGE = "ERR RANGE"
ERR_DUP_ID = "ERR DUP_ID"
ERR_NO_ID = "ERR NO_ID"
ERR_EMPTY = "ERR EMPTY"
ERR_LIMIT = "ERR LIMIT"


class Dataset:
    """A labeled multiset of integer observations."""

    __slots__ = ("ds_id", "label", "values", "created")

    def __init__(self, ds_id, label, created):
        self.ds_id = ds_id
        self.label = label
        self.values = []
        self.created = created

    def count(self):
        """Observation count for this dataset."""
        return len(self.values)

    def add(self, value):
        """Append one observation, refusing when capacity is exhausted."""
        if len(self.values) >= MAX_OBSERVATIONS:
            return False
        self.values.append(value)
        return True

    def distinct(self):
        """Number of distinct observed values."""
        return len(set(self.values))

    def clone(self):
        """Detached copy used by journal snapshots."""
        copy = Dataset(self.ds_id, self.label, self.created)
        copy.values = list(self.values)
        return copy


def trunc_div(num, den):
    """Divide toward zero; caller guarantees a positive denominator."""
    if num >= 0:
        return num // den
    return -((-num) // den)
