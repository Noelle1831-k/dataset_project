"""Physical body entities, limits, builders and invariant checks."""
from dataclasses import dataclass, replace

ST_OK = 0
ST_BAD_ARG = 1
ST_NOT_FOUND = 2
ST_EMPTY = 3
ST_DUP_ID = 4
ST_CAPACITY = 5
ST_RANGE = 6
ST_UNKNOWN = 7
MAX_BODIES = 256
HISTORY_LIMIT = 64
FIELDS = ("mass", "x", "v", "q")
LIMITS = {
    "mass": (1, 10000),
    "x": (-1000000, 1000000),
    "v": (-100000, 100000),
    "q": (-1000, 1000),
}
SAFE_V = 1000000
SAFE_X = 1000000000000
STATUS_NAMES = {
    ST_BAD_ARG: "ARG",
    ST_NOT_FOUND: "NOT_FOUND",
    ST_EMPTY: "JOURNAL_EMPTY",
    ST_DUP_ID: "DUP_ID",
    ST_CAPACITY: "CAPACITY",
    ST_RANGE: "RANGE",
    ST_UNKNOWN: "UNKNOWN_CMD",
}


class DomainError(Exception):
    """A domain rule failure expressed as a public status code."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code
        self.detail = detail


@dataclass(frozen=True)
class Body:
    """One simulated point body with an immutable value snapshot."""

    ident: str
    mass: int
    x: int
    v: int
    q: int

    def energy(self):
        """Return integer kinetic energy in microjoule-like units."""
        return self.mass * self.v * self.v // 1000

    def as_pairs(self):
        """Expose body values in protocol order."""
        return {
            "id": self.ident,
            "mass": self.mass,
            "x": self.x,
            "v": self.v,
            "q": self.q,
        }


def check_field(name, value):
    """Validate a single physical value against its documented range."""
    if name not in LIMITS:
        raise DomainError(ST_BAD_ARG, "unknown field")
    low, high = LIMITS[name]
    if not isinstance(value, int) or value < low or value > high:
        raise DomainError(ST_BAD_ARG, "field out of range")
    return value


def make_body(ident, mass, x, v, q):
    """Build a body only after all four numeric invariants hold."""
    if not ident:
        raise DomainError(ST_BAD_ARG, "empty identifier")
    return Body(ident, check_field("mass", mass), check_field("x", x),
                check_field("v", v), check_field("q", q))


def update_body(body, changes):
    """Apply a non-empty field patch and return a fresh body."""
    if not changes:
        raise DomainError(ST_BAD_ARG, "no update fields")
    for name, value in changes.items():
        check_field(name, value)
    return replace(body, **changes)


def check_evolved(x, v):
    """Reject arithmetic that would leave the cross-language safe envelope."""
    if abs(v) > SAFE_V or abs(x) > SAFE_X:
        raise DomainError(ST_RANGE, "step state range")
    return x, v
