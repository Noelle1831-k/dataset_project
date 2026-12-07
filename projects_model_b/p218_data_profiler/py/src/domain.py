"""Dataset entities, status vocabulary and invariant helpers."""

from dataclasses import dataclass, field

DEFAULT_GROUP = "default"
MAX_SAMPLES = 20000
METRICS = ("mean", "median", "missing", "range", "outliers")


@dataclass
class Dataset:
    """One named collection of integer observations."""

    ident: str
    name: str
    group: str
    values: list = field(default_factory=list)

    def clone(self):
        """Return a detached copy suitable for a journal snapshot."""
        return Dataset(self.ident, self.name, self.group, list(self.values))


def build_dataset(ident, name, group=None):
    """Create a dataset with a normalized group label."""
    return Dataset(ident, name, group or DEFAULT_GROUP, [])


def apply_append(dataset, value):
    """Append an observation or report a capacity failure."""
    if len(dataset.values) >= MAX_SAMPLES:
        return "LIMIT"
    dataset.values.append(value)
    return None


def apply_replace(dataset, index, value):
    """Replace a one-based observation, preserving its position."""
    if index < 1 or index > len(dataset.values):
        return "NOT_FOUND"
    dataset.values[index - 1] = value
    return None


def present_values(dataset):
    """Return only non-missing observations."""
    return [value for value in dataset.values if value is not None]


def dataset_signature(dataset):
    """Return the compact identity tuple used by ordering rules."""
    return (dataset.ident, dataset.name, dataset.group)


def metric_is_valid(name):
    """Check a requested ranking metric."""
    return name in METRICS
