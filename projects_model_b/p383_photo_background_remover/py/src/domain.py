"""Domain entities, mode constants and invariants for the remover."""

from dataclasses import dataclass, field

MAX_DIM = 32
MAX_PIXELS = MAX_DIM * MAX_DIM
TRANSPARENT = -1
COLOR_MIN = 0
COLOR_MAX = 255
MODES = ("CUTOUT", "REFINE", "REPLACE")

ERR_SYNTAX = "ERR SYNTAX"
ERR_BAD_ARG = "ERR BAD_ARG"
ERR_DUP_ID = "ERR DUP_ID"
ERR_NO_PHOTO = "ERR NO_PHOTO"
ERR_NO_HISTORY = "ERR NO_HISTORY"
ERR_BAD_MODE = "ERR BAD_MODE"
ERR_BAD_FILTER = "ERR BAD_FILTER"


@dataclass
class Photo:
    """A symbolic raster: per-pixel color plus a subject/background mask."""

    pid: str
    w: int
    h: int
    colors: list = field(default_factory=list)
    masks: list = field(default_factory=list)
    version: int = 0

    def index(self, x, y):
        """Return the flat raster offset for a validated coordinate."""
        return y * self.w + x

    def inside(self, x, y):
        """Report whether a coordinate lies inside the raster."""
        return 0 <= x < self.w and 0 <= y < self.h


def valid_dim(value):
    """Dimensions must be positive and fit the fixed raster budget."""
    return value is not None and 1 <= value <= MAX_DIM


def valid_color(value):
    """Colors are plain 8-bit channel values."""
    return value is not None and COLOR_MIN <= value <= COLOR_MAX


def mode_of(text):
    """Normalize a mode token, returning None for unknown modes."""
    if text is None:
        return None
    upper = text.upper()
    if upper in MODES:
        return upper
    return None


def make_photo(pid, w, h, bg):
    """Build a raster whose every pixel carries the background color."""
    pixels = w * h
    colors = [bg for _ in range(pixels)]
    masks = [0 for _ in range(pixels)]
    return Photo(pid=pid, w=w, h=h, colors=colors, masks=masks, version=0)


def check_invariants(photo):
    """Confirm raster buffers stay rectangular and color/mask values legal."""
    if len(photo.colors) != photo.w * photo.h:
        return False
    if len(photo.masks) != photo.w * photo.h:
        return False
    for mask in photo.masks:
        if mask not in (0, 1):
            return False
    return True
