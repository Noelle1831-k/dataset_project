"""Domain entities and pure geometric helpers."""

from dataclasses import dataclass


@dataclass(frozen=True, slots=True)
class Sample:
    """One immutable labeled training point."""

    ident: str
    label: str
    x: int
    y: int


def make_sample(ident, label, x, y):
    """Build a validated domain sample."""
    return Sample(ident, label, int(x), int(y))


def trunc_div(total, count):
    """Divide integers toward zero without float conversion."""
    quotient = abs(int(total)) // int(count)
    return quotient if total >= 0 else -quotient


def centroid_of(samples):
    """Return the truncated integer centroid of a non-empty sample list."""
    sx = 0
    sy = 0
    for item in samples:
        sx += item.x
        sy += item.y
    size = len(samples)
    return trunc_div(sx, size), trunc_div(sy, size)


def squared_distance(x1, y1, x2, y2):
    """Return exact non-negative squared Euclidean distance."""
    dx = int(x1) - int(x2)
    dy = int(y1) - int(y2)
    return dx * dx + dy * dy


def class_names(samples):
    """Return sorted distinct class labels."""
    return sorted({item.label for item in samples})
