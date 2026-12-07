"""Layout and frame entities with the shared invariant helpers."""

from dataclasses import dataclass, field

CANVAS_MIN = 1
CANVAS_MAX = 8192
COORD_MIN = 0
COORD_MAX = 8191
FRAME_MIN = 1
FRAME_MAX = 8192
BORDER_MIN = 0
BORDER_MAX = 64
ZORDER_MIN = 0
ZORDER_MAX = 99


@dataclass
class Frame:
    photo: str
    x: int
    y: int
    w: int
    h: int
    border: int = 0
    zorder: int = 0

    def area(self):
        """Return the integer pixel area of the frame body."""
        return self.w * self.h

    def ring_px(self):
        """Return the border ring area implied by the stroke width."""
        return self.border * 2 * (self.w + self.h)

    def center(self):
        """Return the floored integer centre point of the frame."""
        return (self.x + self.w // 2, self.y + self.h // 2)

    def clone(self):
        """Copy the frame so journal snapshots stay immutable."""
        return Frame(self.photo, self.x, self.y, self.w, self.h, self.border, self.zorder)


@dataclass
class Layout:
    ident: str
    width: int
    height: int
    frames: dict = field(default_factory=dict)

    def area(self):
        """Return the canvas area in whole pixels."""
        return self.width * self.height

    def snapshot(self):
        """Return a detached copy of the current frame table."""
        return {key: frame.clone() for key, frame in self.frames.items()}


def frame_fits(layout, x, y, w, h):
    """Check that a rectangle starting at x,y stays inside the canvas."""
    if x < COORD_MIN or y < COORD_MIN:
        return False
    return x + w <= layout.width and y + h <= layout.height


def zorder_conflict(layout, zorder, skip=None):
    """Return the photo id already owning the depth slot, or None."""
    for frame in layout.frames.values():
        if skip is not None and frame.photo == skip:
            continue
        if frame.zorder == zorder:
            return frame.photo
    return None


def first_free_zorder(layout):
    """Return the smallest unused depth slot, or None when saturated."""
    used = {frame.zorder for frame in layout.frames.values()}
    for slot in range(ZORDER_MIN, ZORDER_MAX + 1):
        if slot not in used:
            return slot
    return None


def build_layout(ident, width, height):
    """Construct a validated empty layout."""
    return Layout(ident, width, height, {})


def build_frame(photo, x, y, w, h, border, zorder):
    """Construct a validated frame record."""
    return Frame(photo, x, y, w, h, border, zorder)
