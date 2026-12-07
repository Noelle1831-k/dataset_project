"""Domain entities, status constants and shared integer helpers."""

MIN_DIM = 1
MAX_DIM = 4096
MAX_BASE = 1000
MAX_SAMPLE = 1000
MAX_SAMPLES = 64
MAX_STRENGTH = 100
DEFAULT_STRENGTH = 60
JOURNAL_LIMIT = 16
SHARP_AT = 700
CLEAR_AT = 400
SOFT_AT = 200
MIN_SCORE = 0
MAX_SCORE = 1000
VERDICTS = ("SHARP", "CLEAR", "SOFT", "BLURRY", "NONE")
FILTER_KEYS = ("score", "mean", "contrast")
ORDERS = ("asc", "desc")


def clamp(value, low, high):
    """Bound an integer into the inclusive range [low, high]."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def idiv(numerator, denominator):
    """Truncate toward zero for a strictly positive denominator."""
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator) // denominator)


def verdict(score):
    """Map a composite focus score onto its canonical band name."""
    if score >= SHARP_AT:
        return "SHARP"
    if score >= CLEAR_AT:
        return "CLEAR"
    if score >= SOFT_AT:
        return "SOFT"
    return "BLURRY"


class Asset:
    """A photo asset with one deterministic focus sample track."""

    def __init__(self, ident, width, height, base, intensity):
        self.ident = ident
        self.width = width
        self.height = height
        self.base = base
        self.intensity = intensity
        self.samples = []

    def has_samples(self):
        """True when the track holds at least one sample."""
        return len(self.samples) > 0


def make_asset(ident, width, height, base, intensity):
    """Entity builder used by the repository."""
    return Asset(ident, width, height, base, intensity)
