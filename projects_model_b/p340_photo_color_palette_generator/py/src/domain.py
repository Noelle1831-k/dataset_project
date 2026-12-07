"""Photo and color entities with exact integer color mathematics."""
from lexer import hex_rgb

MAX_COLORS = 128
MAX_PHOTOS = 128
MAX_SAMPLES = 100000
MAX_TOTAL = 1000000000
MODE_DOMINANT = "dominant"
MODE_COMPLEMENTARY = "complementary"


class Photo:
    """A mutable indexed photo whose color map is keyed by canonical hex."""

    def __init__(self, photo_id, name):
        self.photo_id = photo_id
        self.name = name
        self.colors = {}
        self.total = 0

    def clone(self):
        """Return an independent snapshot for the transaction journal."""
        copy = Photo(self.photo_id, self.name)
        copy.colors = dict(self.colors)
        copy.total = self.total
        return copy

    def add_samples(self, code, amount):
        """Accumulate one color sample count and update the weighted total."""
        self.colors[code] = self.colors.get(code, 0) + amount
        self.total += amount


def luminance(code):
    """BT.601-ish integer luminance in 0..255."""
    r, g, b = hex_rgb(code)
    return (299 * r + 587 * g + 114 * b) // 1000


def hue(code):
    """Integer hue degree 0..359 with explicit non-negative division."""
    r, g, b = hex_rgb(code)
    high = max(r, g, b)
    low = min(r, g, b)
    delta = high - low
    if delta == 0:
        return 0
    if high == r:
        num = g - b
        if num < 0:
            num += 6 * delta
        result = (num * 60) // delta
    elif high == g:
        result = ((b - r + 2 * delta) * 60) // delta
    else:
        result = ((r - g + 4 * delta) * 60) // delta
    return 0 if result >= 360 else result


def complement(code):
    """Return the exact RGB complement as canonical uppercase hex."""
    r, g, b = hex_rgb(code)
    return "%02X%02X%02X" % (255 - r, 255 - g, 255 - b)


def valid_mode(mode):
    """Mode guard shared by generate parsing and rendering."""
    return mode in (MODE_DOMINANT, MODE_COMPLEMENTARY)
