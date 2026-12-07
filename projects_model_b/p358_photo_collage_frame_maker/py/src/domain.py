"""Collage entities, frame constants and exact integer geometry."""
from dataclasses import dataclass
from lexer import FRAMES

BORDER = {"NONE": 0, "OAK": 8, "GOLD": 12, "FILM": 16, "LINEN": 20}
CANVAS = 12000
MAX_ITEMS = 128


@dataclass
class Photo:
    id: str
    native_w: int
    native_h: int
    frame: str
    x: int = 0
    y: int = 0
    scale_bp: int = 10000
    layer: int = 0
    rotation: int = 0
    placed: bool = False


def frame_border(frame):
    """Return the fixed decorative border thickness."""
    return BORDER[frame]


def outer_dims(photo):
    """Return rotated outer width, height and unclipped area."""
    width = (photo.native_w * photo.scale_bp + 9999) // 10000
    height = (photo.native_h * photo.scale_bp + 9999) // 10000
    border = frame_border(photo.frame)
    width += 2 * border
    height += 2 * border
    if photo.rotation in (90, 270):
        width, height = height, width
    return width, height, width * height


def visible_area(photo):
    """Compute the canvas-clipped area for a placed frame."""
    if not photo.placed:
        return 0
    width, height, _ = outer_dims(photo)
    left = max(0, photo.x)
    top = max(0, photo.y)
    right = min(CANVAS, photo.x + width)
    bottom = min(CANVAS, photo.y + height)
    if right <= left or bottom <= top:
        return 0
    return (right - left) * (bottom - top)
