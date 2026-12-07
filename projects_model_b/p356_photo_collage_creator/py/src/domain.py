"""Collage entities, constants, invariants, and domain fault type."""
from dataclasses import dataclass, field

MAX_SIDE = 10000
MAX_BORDER = 64
MAX_COLOR = 16777215
ROTATIONS = (0, 90, 180, 270)


class EngineError(Exception):
    """Carries a stable protocol error code to the CLI boundary."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Placement:
    """A symbolic photo rectangle with presentation metadata."""

    image_id: str
    x: int
    y: int
    w: int
    h: int
    rotation: int = 0
    border: int = 0

    def area(self):
        """Return the integer rectangular area."""
        return self.w * self.h

    def clone(self):
        """Create a detached copy suitable for a journal snapshot."""
        return Placement(self.image_id, self.x, self.y, self.w, self.h,
                         self.rotation, self.border)

    def sort_key(self):
        """Return the canonical identity/location tie-break tuple."""
        return (self.x, self.y, self.image_id)


@dataclass
class Canvas:
    """One collage workspace holding placements and undo snapshots."""

    canvas_id: str
    width: int
    height: int
    background: int
    placements: dict = field(default_factory=dict)
    history: list = field(default_factory=list)

    def capacity(self):
        """Return the integer pixel capacity used by basis-point metrics."""
        return self.width * self.height


def make_canvas(canvas_id, width, height, background):
    """Build a canvas after validating dimensional and color invariants."""
    if width < 1 or height < 1 or width > MAX_SIDE or height > MAX_SIDE:
        raise EngineError("RANGE")
    if background < 0 or background > MAX_COLOR:
        raise EngineError("RANGE")
    return Canvas(canvas_id, width, height, background)


def fits_canvas(canvas, x, y, w, h):
    """Return true when an unrotated rectangle lies fully inside the canvas."""
    return x >= 0 and y >= 0 and w >= 1 and h >= 1 and x + w <= canvas.width and y + h <= canvas.height


def make_placement(canvas, image_id, x, y, w, h):
    """Build a default placement and enforce canvas containment."""
    if not fits_canvas(canvas, x, y, w, h):
        raise EngineError("RANGE")
    return Placement(image_id, x, y, w, h)


def validate_rotation(value):
    """Validate right-angle rotation metadata."""
    if value not in ROTATIONS:
        raise EngineError("ARG")
    return value
