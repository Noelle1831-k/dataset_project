"""Doodle domain records, limits and deterministic geometry."""

from dataclasses import dataclass, replace

MAX_DIM = 256
MAX_BRUSH = 31
MAX_Z = 9999
MAX_LAYERS = 64
STATUS_ACTIVE = "active"


@dataclass
class Layer:
    """A single editable doodle layer with monotone scalar counters."""

    layer_id: str
    width: int
    height: int
    z: int
    strokes: int = 0
    erases: int = 0
    coverage: int = 0
    status: str = STATUS_ACTIVE


def valid_id(value):
    """Accept short portable identifiers without punctuation."""
    if not value or len(value) > 12:
        return False
    return all(ch.isalnum() or ch == "_" for ch in value)


def make_layer(layer_id, width, height, z):
    """Construct a fresh active layer."""
    return Layer(layer_id=layer_id, width=width, height=height, z=z)


def clone_layer(layer):
    """Return a value copy suitable for an undo journal entry."""
    return replace(layer)


def clip_area(x, y, width, height, size):
    """Count pixels in a square brush clipped to the canvas."""
    half = size // 2
    left = x - half
    top = y - half
    right = left + size
    bottom = top + size
    x0 = max(0, left)
    x1 = min(width, right)
    y0 = max(0, top)
    y1 = min(height, bottom)
    if x1 <= x0 or y1 <= y0:
        return 0
    return (x1 - x0) * (y1 - y0)


def ink_from_area(area, opacity):
    """Apply opacity with exact non-negative integer floor division."""
    return (area * opacity) // 100
