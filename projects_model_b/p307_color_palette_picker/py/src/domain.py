"""Color entities, invariant constants, and derived palette attributes."""

MAX_PROJECTS = 32
MAX_COLORS = 64
MIN_WEIGHT = 1
MAX_WEIGHT = 1000
MAX_PALETTE = 8


class Color:
    """One registered swatch with precomputed luminance and hue bucket."""

    __slots__ = ("hex", "weight", "r", "g", "b", "lum", "bucket", "complement")

    def __init__(self, hex_value, weight):
        self.hex = hex_value
        self.weight = weight
        self.r = int(hex_value[0:2], 16)
        self.g = int(hex_value[2:4], 16)
        self.b = int(hex_value[4:6], 16)
        self.lum = (self.r * 299 + self.g * 587 + self.b * 114) // 1000
        self.bucket = (self.r * 3 + self.g * 5 + self.b * 7) % 16
        cr = 255 - self.r
        cg = 255 - self.g
        cb = 255 - self.b
        self.complement = "%02X%02X%02X" % (cr, cg, cb)

    def label(self):
        """Compact output token used by FILTER and PALETTE."""
        return "%s:%d" % (self.hex, self.weight)

    def triplet(self):
        """Token including the generated complementary color."""
        return "%s:%d:%s" % (self.hex, self.weight, self.complement)


def build_color(hex_value, weight):
    """Construct a validated swatch; callers supply normalized inputs."""
    if hex_value is None or weight is None:
        return None
    if weight < MIN_WEIGHT or weight > MAX_WEIGHT:
        return None
    return Color(hex_value, weight)


def rebuild(hex_value, weight):
    """Restore a swatch from a journal snapshot tuple."""
    return Color(hex_value, weight)


def weight_in_range(value):
    """Return whether a decoded integer is a legal swatch weight."""
    return value is not None and MIN_WEIGHT <= value <= MAX_WEIGHT
