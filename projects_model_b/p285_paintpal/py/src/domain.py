"""PaintPal domain constants, stroke entities, and invariant checks."""

from dataclasses import dataclass

BRUSHES = ("AIRBRUSH", "CHALK", "INK", "MARKER", "PENCIL")
BLENDS = ("MULTIPLY", "NORMAL", "OVERLAY", "SCREEN")
SORTS = ("id_asc", "opacity_desc", "recent", "size_asc")
LOW_OPACITY = 2500
HIGH_OPACITY = 7500
OVERSIZE_LIMIT = 256
MAX_SIZE = 512
MAX_OPACITY = 10000
MAX_ROLLBACK = 100000


@dataclass
class Stroke:
    """One immutable-by-convention brush mark in the symbolic canvas."""

    ident: str
    brush: str
    size: int
    opacity: int
    blend: str
    sequence: int


def valid_identifier(text):
    """Validate the public identifier alphabet and length bound."""
    if not text or len(text) > 16:
        return False
    return all(ch.isascii() and (ch.isalnum() or ch in "_-") for ch in text)


def build_stroke(ident, brush, size, opacity, blend, sequence):
    """Build a stroke or return a semantic error code."""
    if not valid_identifier(ident):
        return None, "ERR BAD_VALUE"
    if brush not in BRUSHES or blend not in BLENDS:
        return None, "ERR BAD_VALUE"
    if size < 1 or size > MAX_SIZE or opacity < 0 or opacity > MAX_OPACITY:
        return None, "ERR BAD_VALUE"
    return Stroke(ident, brush, size, opacity, blend, sequence), None


def clone_stroke(stroke, sequence=None):
    """Copy a stroke so journal snapshots cannot alias live records."""
    if stroke is None:
        return None
    seq = stroke.sequence if sequence is None else sequence
    return Stroke(stroke.ident, stroke.brush, stroke.size,
                  stroke.opacity, stroke.blend, seq)


def make_validator():
    """Return a small field validator used by update operations."""
    def validate(field, value):
        if field == "size":
            return value if 1 <= value <= MAX_SIZE else None
        if field == "opacity":
            return value if 0 <= value <= MAX_OPACITY else None
        if field == "blend":
            return value if value in BLENDS else None
        return None
    return validate


def is_low(opacity):
    """Policy boundary: strictly below the low-opacity threshold."""
    return opacity < LOW_OPACITY


def is_high(opacity):
    """Policy boundary: inclusive high-opacity threshold."""
    return opacity >= HIGH_OPACITY


def is_oversize(size):
    """Policy boundary: strictly larger than the practical brush cap."""
    return size > OVERSIZE_LIMIT
