"""Domain entities and integer anomaly policy constants."""

from dataclasses import dataclass

SCORE_CAP = 10000
MAX_POINTS = 32
MAX_DATASETS = 64
VALUE_MIN = 0
VALUE_MAX = 1000000
STATUS_NORMAL = "NORMAL"
STATUS_ANOMALOUS = "ANOMALOUS"


@dataclass
class Dataset:
    """A named, sensitivity-tagged sequence of observations."""

    ident: str
    name: str
    values: list
    sensitivity: int


def build_dataset(ident, name, values, sensitivity):
    """Build a validated dataset or raise a domain ValueError."""
    if not ident or not name:
        raise ValueError("BAD_ARG")
    if not 1 <= len(values) <= MAX_POINTS:
        raise ValueError("BAD_ARG")
    if any(value < VALUE_MIN or value > VALUE_MAX for value in values):
        raise ValueError("BAD_ARG")
    if not 1 <= sensitivity <= 100:
        raise ValueError("BAD_ARG")
    return Dataset(ident, name, list(values), sensitivity)


def clone_dataset(dataset):
    """Return an independent copy suitable for an undo journal."""
    return Dataset(dataset.ident, dataset.name, list(dataset.values), dataset.sensitivity)


def threshold_for(sensitivity):
    """Higher sensitivity means a lower basis-point threshold."""
    return SCORE_CAP // sensitivity


def classify(score, sensitivity):
    """Classify a point using the inclusive threshold boundary."""
    return STATUS_ANOMALOUS if score >= threshold_for(sensitivity) else STATUS_NORMAL
