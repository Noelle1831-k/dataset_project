"""Color and palette entities with exact integer color science."""
from dataclasses import dataclass, field

CATEGORIES = ("warm", "cool", "pastel", "neutral", "vivid")
LAYOUTS = ("grid", "row", "mosaic")
ROLES = ("base", "accent", "neutral")


@dataclass(frozen=True)
class Color:
    """Immutable swatch with derived HSV and luminance components."""
    hex: str
    role: str
    note: str
    hue: int
    sat: int
    val: int
    lum: int


@dataclass
class Palette:
    """A named notebook page containing an ordered list of swatches."""
    pid: str
    name: str
    category: str
    layout: str
    colors: list = field(default_factory=list)


def hex_to_rgb(token):
    """Convert canonical RRGGBB to three integer channels."""
    return (int(token[0:2], 16), int(token[2:4], 16), int(token[4:6], 16))


def rgb_to_hsv(r, g, b):
    """Derive hue degrees, saturation basis points and value basis points."""
    mx, mn = max(r, g, b), min(r, g, b)
    delta = mx - mn
    if delta == 0:
        hue = 0
    elif mx == r:
        numerator = g - b
        if numerator < 0:
            numerator += 6 * delta
        hue = (60 * numerator) // delta
    elif mx == g:
        hue = (60 * (2 * delta + b - r)) // delta
    else:
        hue = (60 * (4 * delta + r - g)) // delta
    hue %= 360
    sat = 0 if mx == 0 else (delta * 10000) // mx
    val = (mx * 10000) // 255
    return hue, sat, val


def luminance(r, g, b):
    """Weighted 0..255 perceptual lightness, using integer arithmetic."""
    return (299 * r + 587 * g + 114 * b) // 1000


def make_color(token, role, note):
    """Build a fully decoded swatch from validated fields."""
    r, g, b = hex_to_rgb(token)
    hue, sat, val = rgb_to_hsv(r, g, b)
    return Color(token, role, note, hue, sat, val, luminance(r, g, b))


def new_palette(pid, name, category, layout):
    """Construct an empty palette notebook."""
    return Palette(pid, name, category, layout, [])


def copy_colors(colors):
    """Return independent Color references (values are immutable)."""
    return list(colors)
