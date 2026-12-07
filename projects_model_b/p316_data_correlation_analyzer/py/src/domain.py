"""Domain entities, vocabulary constants and invariant checks."""
from dataclasses import dataclass, field

from lexer import LexError, parse_id, parse_var, parse_int, MIN_INT, MAX_INT

MAX_OBS = 400
MAX_VARS = 6
MAX_K = 10
JOURNAL_LIMIT = 100

RANGE_BP = 10000
STRONG_BP = 8000
MODERATE_BP = 5000
WEAK_BP = 2000

DIR_POS = "POS"
DIR_NEG = "NEG"
DIR_ZERO = "ZERO"

CLASS_STRONG = "STRONG"
CLASS_MODERATE = "MODERATE"
CLASS_WEAK = "WEAK"
CLASS_NONE = "NONE"


@dataclass
class Observation:
    """A single indexed row of scaled integer measurements."""

    oid: str
    values: dict = field(default_factory=dict)

    def has(self, var):
        """True when the row carries a measurement for the given variable."""
        return var in self.values

    def value(self, var):
        """Return the stored measurement for the given variable."""
        return self.values[var]


def build_observation(oid_raw, pairs):
    """Validate raw key/value pairs into a normalized Observation."""
    oid = parse_id(oid_raw)
    if not pairs:
        raise LexError("EMPTY", "fields")
    if len(pairs) > MAX_VARS:
        raise LexError("CAP", "vars")
    values = {}
    for name, raw in pairs.items():
        var = parse_var(name)
        values[var] = parse_int(raw, MIN_INT, MAX_INT)
    return Observation(oid=oid, values=values)


def validate_patch(pairs):
    """Validate an update patch that must contain at least one column."""
    if not pairs:
        raise LexError("EMPTY", "fields")
    if len(pairs) > MAX_VARS:
        raise LexError("CAP", "vars")
    patch = {}
    for name, raw in pairs.items():
        var = parse_var(name)
        patch[var] = parse_int(raw, MIN_INT, MAX_INT)
    return patch


def magnitude(r_bp):
    """Absolute correlation magnitude in basis points."""
    return r_bp if r_bp >= 0 else -r_bp


def direction(r_bp):
    """Map a signed coefficient to its direction token."""
    if r_bp > 0:
        return DIR_POS
    if r_bp < 0:
        return DIR_NEG
    return DIR_ZERO


def classify(r_bp):
    """Bucket a coefficient magnitude into a strength class."""
    mag = magnitude(r_bp)
    if mag >= STRONG_BP:
        return CLASS_STRONG
    if mag >= MODERATE_BP:
        return CLASS_MODERATE
    if mag >= WEAK_BP:
        return CLASS_WEAK
    return CLASS_NONE
