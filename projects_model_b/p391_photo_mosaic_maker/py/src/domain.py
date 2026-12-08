"""Domain entities, mosaic modes and deterministic fit scoring."""
from dataclasses import dataclass, field

MODE_LUMA = 0
MODE_RGB = 1
MODE_MIX = 2

MODE_CODES = {"LUMA": MODE_LUMA, "RGB": MODE_RGB, "MIX": MODE_MIX}
MODE_NAMES = {MODE_LUMA: "LUMA", MODE_RGB: "RGB", MODE_MIX: "MIX"}

MAX_SIDE = 64
MAX_CELLS = 4096
MAX_STOCK = 900000
MAX_DELTA = 765


@dataclass
class Tile:
    """A small source image represented by its average colour."""

    tid: str
    r: int
    g: int
    b: int
    stock: int

    def rgb(self):
        return (self.r, self.g, self.b)


@dataclass
class Mosaic:
    """A rectangular canvas of tile slots."""

    mid: str
    cols: int
    rows: int
    mode: int
    cells: list = field(default_factory=list)

    def count(self):
        return self.cols * self.rows


def cell_target(cols, rows, index):
    """Deterministic main-image target colour for one cell."""
    r = (index * 37 + cols * 11) % 256
    g = (index * 59 + rows * 7) % 256
    b = (index * 97 + (cols + rows) * 13) % 256
    return (r, g, b)


def luma(rgb):
    """Integer luminance in 0..255 (BT.601 weights)."""
    return (299 * rgb[0] + 587 * rgb[1] + 114 * rgb[2]) // 1000


def delta_rgb(target, colour):
    """Channel-sum absolute difference, 0..765."""
    return (abs(target[0] - colour[0])
            + abs(target[1] - colour[1])
            + abs(target[2] - colour[2]))


def channel_fit(target, colour):
    """Fit in basis points derived from the channel-sum delta."""
    return max(0, 10000 - delta_rgb(target, colour) * 10000 // MAX_DELTA)


def luma_fit(target, colour):
    d = abs(luma(target) - luma(colour))
    return max(0, 10000 - d * 10000 // 255)


def fit_bp(mode, target, colour):
    """Mode-dependent match quality in basis points."""
    if mode == MODE_LUMA:
        return luma_fit(target, colour)
    if mode == MODE_MIX:
        return (luma_fit(target, colour) + channel_fit(target, colour)) // 2
    return channel_fit(target, colour)


def valid_grid(cols, rows):
    return (1 <= cols <= MAX_SIDE and 1 <= rows <= MAX_SIDE
            and cols * rows <= MAX_CELLS)
