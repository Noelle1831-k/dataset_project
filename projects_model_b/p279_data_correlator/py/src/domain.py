"""Serializable domain entities and coefficient classification."""

from dataclasses import dataclass, field

GROUPS = ("X", "Y", "Z")
METHODS = ("pearson", "spearman")
MAX_SAMPLES = 64
VALUE_LOW = -1000
VALUE_HIGH = 1000


@dataclass
class Series:
    """One ordered integer sample vector."""

    ident: str
    name: str
    group: str = "X"
    samples: list = field(default_factory=list)

    def append(self, value):
        """Append one bounded sample."""
        self.samples.append(value)

    def replace(self, index, value):
        """Replace an existing position."""
        self.samples[index] = value

    def copy(self):
        """Return a detached snapshot copy."""
        return Series(self.ident, self.name, self.group, list(self.samples))


def build_series(ident, name, group):
    """Create a validated series after lexical id checks."""
    if group not in GROUPS:
        raise ValueError("group")
    return Series(ident=ident, name=name, group=group)


def classify_strength(basis_points):
    """Map a signed coefficient to the public strength label."""
    magnitude = abs(basis_points)
    if magnitude == 0:
        return "none"
    if magnitude < 3000:
        return "weak"
    if magnitude < 7000:
        return "moderate"
    return "strong"


def coefficient_direction(basis_points):
    """Return the sign label used by correlation output."""
    if basis_points > 0:
        return "positive"
    if basis_points < 0:
        return "negative"
    return "none"


def is_eligible_pair(left, right):
    """Check the shared observation requirement."""
    return min(len(left.samples), len(right.samples)) >= 3


def snapshot_payload(series_list):
    """Collect detached series copies into a journal-friendly payload."""
    return [item.copy() for item in series_list]
