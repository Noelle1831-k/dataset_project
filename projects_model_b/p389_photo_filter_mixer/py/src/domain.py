"""Domain entities and the exact integer color-composition model."""

from dataclasses import dataclass, field

CATEGORIES = ("WARM", "COOL", "MONO", "VIVID")
SCALE = 10000
MAX_LAYERS = 16


@dataclass
class Filter:
    """A reusable channel-shift preset."""

    filter_id: str
    category: str
    strength_bp: int
    r_shift: int
    g_shift: int
    b_shift: int

    def clone(self):
        return Filter(self.filter_id, self.category, self.strength_bp,
                      self.r_shift, self.g_shift, self.b_shift)


@dataclass
class Layer:
    """One filter occurrence attached to an image."""

    filter_id: str
    mix_bp: int

    def clone(self):
        return Layer(self.filter_id, self.mix_bp)


@dataclass
class Image:
    """Mutable image state with an ordered layer stack."""

    image_id: str
    width: int
    height: int
    r: int
    g: int
    b: int
    revision: int = 0
    layers: list = field(default_factory=list)

    def clone(self):
        copy = Image(self.image_id, self.width, self.height, self.r, self.g,
                     self.b, self.revision)
        copy.layers = [layer.clone() for layer in self.layers]
        return copy


def clamp_channel(value):
    """Clamp an integer into the 8-bit channel interval."""
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def scale_signed(value, basis_points):
    """Mathematical floor of value*bp/10000, including negative values."""
    product = value * basis_points
    if product >= 0:
        return product // SCALE
    return -((-product + SCALE - 1) // SCALE)


def layer_effect(preset, mix_bp):
    """Return the three signed contributions for one active layer."""
    factor = preset.strength_bp * mix_bp // SCALE
    return (scale_signed(preset.r_shift, factor),
            scale_signed(preset.g_shift, factor),
            scale_signed(preset.b_shift, factor))


def compose_color(image, presets):
    """Sum layer effects, apply the base color, and clamp each channel."""
    red = image.r
    green = image.g
    blue = image.b
    for layer in image.layers:
        preset = presets.get(layer.filter_id)
        if preset is None:
            continue
        dr, dg, db = layer_effect(preset, layer.mix_bp)
        red += dr
        green += dg
        blue += db
    return (clamp_channel(red), clamp_channel(green), clamp_channel(blue))


def luma_of(red, green, blue):
    """Integer Rec.601-style luminance, kept non-negative."""
    return (299 * red + 587 * green + 114 * blue) // 1000


def layer_effects(image, presets):
    """Expose per-layer effects for INSPECT rendering."""
    return [layer_effect(presets[layer.filter_id], layer.mix_bp)
            for layer in image.layers if layer.filter_id in presets]
