"""Domain entities and invariants for laboratory samples."""
from dataclasses import dataclass, replace

VALUE_MIN = -1000000
VALUE_MAX = 1000000
WEIGHT_MIN = 1
WEIGHT_MAX = 100
LIMIT_MAX = 1000
TOP_MAX = 1000

ORDER_CHOICES = ("value_asc", "value_desc", "score_asc", "score_desc", "id_asc")
METRIC_CHOICES = ("score", "value", "weight")


@dataclass(frozen=True)
class Sample:
    """Immutable registered laboratory observation."""

    sample_id: str
    group: str
    value: int
    weight: int

    @property
    def score(self):
        return self.value * self.weight


def make_sample(sample_id, group, value, weight=1):
    """Build a sample after domain-bound validation."""
    if not (VALUE_MIN <= value <= VALUE_MAX):
        raise ValueError("value range")
    if not (WEIGHT_MIN <= weight <= WEIGHT_MAX):
        raise ValueError("weight range")
    sample = Sample(sample_id, group, value, weight)
    if not valid_sample(sample):
        raise ValueError("invariant")
    return sample


def valid_sample(sample):
    """Check the complete entity invariant set."""
    return (
        isinstance(sample, Sample)
        and 0 < len(sample.sample_id) <= 32
        and 0 < len(sample.group) <= 24
        and VALUE_MIN <= sample.value <= VALUE_MAX
        and WEIGHT_MIN <= sample.weight <= WEIGHT_MAX
    )


def changed_sample(sample, value, weight):
    """Return a replacement sample while preserving identity and group."""
    return make_sample(sample.sample_id, sample.group, value, weight)


def metric_value(sample, metric):
    """Read the selected ranking metric."""
    if metric == "score":
        return sample.score
    if metric == "value":
        return sample.value
    if metric == "weight":
        return sample.weight
    raise ValueError("metric")


def is_newer(sample, other):
    """Deterministic identity helper used by repository diagnostics."""
    return replace(sample) == replace(other)
