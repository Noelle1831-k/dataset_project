"""Photo domain entities, enums, builders, and invariant arithmetic."""
from dataclasses import dataclass

BG_STYLES = ("color", "blur", "gradient")
STATES = ("ready", "edited")
MAX_SIDE = 20000


@dataclass
class Photo:
    """Symbolic matte record for one registered image."""

    photo_id: str
    width: int
    height: int
    subject_px: int
    bg_style: str
    state: str
    score: int
    mask_px: int
    radius: int
    tolerance: int
    version: int

    def clone(self):
        """Return a value snapshot so journal history cannot alias live state."""
        return Photo(self.photo_id, self.width, self.height, self.subject_px,
                     self.bg_style, self.state, self.score, self.mask_px,
                     self.radius, self.tolerance, self.version)

    def total_px(self):
        return self.width * self.height

    def coverage_bp(self):
        total = self.total_px()
        return self.mask_px * 10000 // total if total else 0


def bounded(value, low, high):
    """Clamp an integer into an inclusive deterministic range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def coverage_bp(subject_px, total_px):
    return subject_px * 10000 // total_px if total_px else 0


def make_photo(photo_id, width, height, subject_px, bg_style):
    """Build a ready photo and derive its initial confidence score."""
    total = width * height
    initial = 6000 + coverage_bp(subject_px, total) // 4
    return Photo(photo_id, width, height, subject_px, bg_style, "ready",
                 bounded(initial, 0, 10000), subject_px, 0, 0, 1)


def score_for_mask(mask_px, subject_px):
    """Exact integer matte score: perfect overlap earns 10000 basis points."""
    gap = abs(mask_px - subject_px)
    denominator = subject_px if subject_px > 0 else 1
    return bounded(10000 - gap * 10000 // denominator, 0, 10000)


def score_after_refine(score, radius, tolerance):
    """Apply an integer-weighted refinement pull toward edge quality."""
    quality = bounded(5000 + tolerance * 40 + (20 - radius) * 100, 0, 10000)
    return bounded((score * 2 + quality) // 3, 0, 10000)


def is_identifier(value):
    """Identifiers are printable alphanumeric tokens of practical length."""
    return (value is not None and 1 <= len(value) <= 24
            and all(ch.isalnum() or ch in "_-" for ch in value))
