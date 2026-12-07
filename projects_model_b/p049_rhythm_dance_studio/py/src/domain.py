"""Domain entities, style alphabet, derived score/status and field invariants."""
from lexer import FIELDS, STYLES

LEVEL_MIN, LEVEL_MAX = 1, 5
FEE_MAX, ENROLLED_MAX, RATING_MAX = 1000000, 10000, 10000
HOT_ENROLLED, HOT_RATING, STEADY_RATING = 20, 8000, 6000
FIELD_BOUNDS = {
    "LEVEL": (LEVEL_MIN, LEVEL_MAX),
    "FEE": (0, FEE_MAX),
    "ENROLLED": (0, ENROLLED_MAX),
    "RATING": (0, RATING_MAX),
}


class DanceClass:
    """A single scheduled dance class owned by the studio."""

    def __init__(self, cid, style, level, fee):
        self.cid = cid
        self.style = style
        self.level = level
        self.fee = fee
        self.enrolled = 0
        self.rating = 0

    def score(self):
        """Integer popularity score, all operands non-negative."""
        return ((self.enrolled * 100 + self.rating) * self.level) // 100

    def status(self):
        """Threshold status derived from enrolment and satisfaction."""
        if self.enrolled >= HOT_ENROLLED and self.rating >= HOT_RATING:
            return "HOT"
        if self.rating >= STEADY_RATING:
            return "STEADY"
        return "COLD"

    def clone(self):
        """Detached copy used by journal snapshots."""
        item = DanceClass(self.cid, self.style, self.level, self.fee)
        item.enrolled = self.enrolled
        item.rating = self.rating
        return item


def make_class(cid, style, level, fee):
    """Build a fresh class entity with zero enrolment and rating."""
    return DanceClass(cid, style, level, fee)


def style_ok(style):
    """Check the style token against the studio repertoire."""
    return style in STYLES


def field_ok(field):
    """Check the mutable field token."""
    return field in FIELDS


def bounds_for(field):
    """Return inclusive bounds for a mutable field."""
    return FIELD_BOUNDS[field]
